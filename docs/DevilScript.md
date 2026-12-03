# DevilScript 语言与运行时参考

DevilScript 是 CMScript 的自研脚本后端。经过包化 / 两段式编译 / 纯字节码 / 编译器与
VM 分离的现代化改造后，当前形态如下：

- **类 C 语法**，强制 `package` 头 + `import` 导入，`public` 可见性门禁。
- **两段式编译**：`Compiler.AddSource`（逐源解析）→ `Compiler.BuildProgram`（整程序链接 + 发射）。
- **纯字节码执行**：AST 解释引擎已删除，字节码 VM 是唯一执行路径。
- **编译器与运行 VM 构建分离**：`devil_compiler`（前端 + 构建器）与 `devil_vm`（运行时 + 格式 + native ABI）独立成库；`devilc` 命令行把 `.ds` 编译为 `.dbc`。服务器可只链接 `devil_vm` 加载运行 `.dbc`。
- **VM 状态保存/恢复**：`SaveState`/`LoadState`（DBCS v3），支持暂停/续跑、跨进程存档。
- **struct 类型**：脚本 managed 与宿主 native 结构体统一登记，实例一律经 C++ 分配器/实例堆管理（引用计数即时回收，为 tracing GC 打地基）。
- **原生容器**：`array<T>` / `map<K,V>` / `set<T>` 由 VM 原生实现（类型擦除的单套存储），与 struct 共用同一实例堆 + 引用计数 + 分配器契约（见 §1.11、§4.6）。
- **容器批量字面量与范围 for**：`map<int,int> m = {{1,10},{2,20}};` 声明处直接填充；`for(k,v:m)` / `for(e:s)` / `for(i,x:a)` 原生迭代（游标在 VM 内，无脚本层迭代器对象），map/set 按**插入序**遍历（见 §1.11、§2）。

> 本文档描述已落地的实现。早期目标基线见 `DevilScript_Goals_Constraints.md`（已被本设计取代）。

---

## 1. 语言参考

### 1.1 包与导入

每个源文件**必须**以包声明开头，包名用点分段：

```c
package game.ai;

import game.math;      // 导入其它包（仅整包，不支持 .*）
import game.util;
```

- `import` 是跨包引用的门禁：未导入的包，其符号不可见。
- **自导入**（import 本包）视为错误。
- 重复符号在 `BuildProgram` 阶段报错，并给出两处 `SourceLocation`。

### 1.2 可见性

顶层声明默认**包内私有**（package-private），加 `public` 才可被外部包使用：

```c
public int add(int a, int b) { return a + b; }   // 外部可用
int helper(int x) { return x * 2; }              // 仅本包可用
```

- 宿主 `Context.Call` / `Context.Start` 只能调用 `public` 函数（非 public → 受控错误，不执行）。
- 跨包引用（函数 / 全局 / 枚举）仅当目标为 `public` 且已 `import` 时合法。
- 顶层不接受 `private` 关键字（默认即私有）。

### 1.3 作用域运算符

- `::` —— 包作用域限定：`game.math::add(1, 2)`。
- `.` —— 成员访问：枚举成员 `Color.Red`。

### 1.4 类型

| 类别 | 类型 |
|------|------|
| 布尔 | `bool` |
| 字符串 | `string` |
| 有符号整数 | `int`(32) `int8` `int16` `int64` |
| 无符号整数 | `uint`(32) `uint8` `uint16` `uint64` |
| 浮点 | `float`(32) `double`(64) |
| 枚举 | `enum class` 定义的类型 |
| 结构体 | `struct` 定义的类型（引用语义，见 §1.10） |
| 容器 | `array<T>` / `map<K,V>` / `set<T>`（引用语义，见 §1.11） |

> 刻意**不支持** `long`（避免与 `int`/`int64` 语义混淆）。

**严格标量类型检查**：声明初始化、赋值、实参、return、全局初始化器在构建期做类型相容
检查，不相容的标量组合 → 构建期错误（不做隐式收窄）；`bool` ↔ 数值族保留隐式互转。
容器写入路径（`push`/`insert`/`set`/下标赋值/批量字面量/`get` 默认值）数值元素类型不符时
由编译器**自动发射 Cast 收窄**；map **键侧不做转换**（保持哈希一致性）。

### 1.5 字面量

- **无后缀十进制 / 十六进制整数 → `int`(32)**，溢出**直接拒绝**（如 `99999999999999999999`、`0x1FFFFFFFF` 报错）。
- `L` / `l` 后缀 → `int64`；`UL` / `ul` / `LU` 后缀 → `uint64`（十进制与十六进制均可）。
- 浮点带 `f` / `F` 后缀 → `float`；裸小数（如 `3.14`）→ `double`。

```c
int a = 42;            // int32
int64 b = 42L;         // int64
uint64 c = 0xFFUL;     // uint64
float f = 1.5f;        // float
double d = 1.5;        // double
```

### 1.6 字符串与 `+`

`string` 为原生类型。`+` 采用**严格类型**规则：

- `string + string` → 拼接。
- 数值 + 数值 → 算术加法（按类型提升）。
- **string 与数值混用 → 受控错误**（不做隐式转换）。

数值转字符串须用**内建函数**（每个包免 import 可用，用户同名定义优先）：

| 内建 | 作用 |
|------|------|
| `itos(x)` | 有符号整数 → string |
| `utos(x)` | 无符号整数 → string |
| `ftos(x)` | float → string |
| `dtos(x)` | double → string |

```c
string s = "value=" + itos(5);   // 正确
// string bad = "x" + 5;         // 错误：类型不匹配
```

### 1.7 枚举

支持 `enum class`，成员用点号访问：

```c
public enum class Color { Red, Green, Blue }
int pick() { return Color.Green; }
```

- **同包跨文件**：枚举成员可在包内其它源文件裸名引用（如 `Green`），解析期先占位、
  `BuildProgram` 链接期统一解析；找不到 → 链接错误。
- 跨包引用仍须 `public` + `import` + 点号限定 `Color.Green`。

### 1.8 全局变量

顶层可声明包级全局变量，仅支持**常量初始化**（解析期折叠并按声明类型强转；无初始化则为类型零值）：

```c
public int counter = 0;
int limit = 100;          // 包内私有
```

- 全局变量经 `LoadGlobal` / `StoreGlobal` 字节码读写，跨函数持久。
- 跨包访问仅 `public` 全局合法。
- 宿主可用 `VM.MapProperty` 把全局绑定到真实变量地址（见 §4.4）。

### 1.9 native 函数

`native` 关键字声明宿主真实函数（仅签名 + 可见性，运行时由宿主绑定）：

```c
public native void log(string msg);
```

- 惰性绑定：加载后可任意时刻 `BindNative`。
- 运行到**未绑定**的 native 调用 → 受控 Devil 错误（安全，不会崩溃）。
- 调用时校验**实参个数**与声明一致，不符 → 受控错误（不会以错误编组调用宿主）。

### 1.10 struct（结构体）

`struct` 定义聚合类型，**引用语义**：变量/字段/实参持有的是实例**句柄**，拷贝句柄共享同一实例。

```c
package game;

public struct Vec3 { float x; float y; float z; }

public float sum() {
    Vec3 a = Vec3(1, 2, 3);   // 位置构造
    Vec3 b = a;               // 引用拷贝：b 与 a 共享实例
    b.x = 9;                  // 反映到 a.x
    return a.x;               // 9
}
```

**三种声明/构造形式**（均发射 `NewStruct` + 若干 `SetField`）：

```c
Vec3 v;            // 零初始化（字段全 0）
Vec3 v = Vec3(1, 2, 3);   // 位置构造
Vec3 v = Vec3{1, 2, 3};   // 聚合构造（缺省字段补零）
```

- **字段访问**：`v.x` 读 / `v.x = e` 写（`GetField` / `SetField`，按字段下标）。
- **嵌套 struct**：字段可为另一 struct 类型（句柄）。构造期写入内层实例；
  读取 `o.inner` 得到内层句柄，可传参 `geta(o.inner)`。
  **嵌套成员赋值 `o.inner.a = 1` 不支持**（编译期拒绝）；请经函数传参修改内层。
- **身份比较**：`a == b` / `a != b` 比较句柄身份（同实例 / 异实例），非逐字段值比较。
- **全局 struct**：`Vec3 g;` 仅允许 null 句柄（**不可带初始化器**）；运行期赋值持有实例。
- **null 句柄**：未初始化全局为 null（句柄 0）；读 null 字段 → 受控错误（不崩溃）。

**编译期限制**（均受控拒绝）：

- 递归 struct 字段（`struct Node{ Node next; }`）不支持。
- 空 struct、重复 struct 名、重复字段、void 字段、未知字段、初始化器过多 → 拒绝。
- cast 到 struct（`(Vec3)v`）拒绝；非 struct 基址成员访问（`a.x`，a 为 int）拒绝。
- struct 类型 prescan 限**本文件**：跨文件/跨包裸用 struct 类型名在语法层拒绝。

**内存管理**：所有实例经实例堆 + 引用计数管理，帧弹出/覆盖/丢弃时即时回收（见 §4.5）。
**循环引用（A↔B）无法被引用计数回收**系固有局限；当前语言因递归字段与嵌套赋值均被拒绝而
不可构造循环，未来 tracing mark-sweep（钩子已预留）解决。

### 1.11 容器（array / map / set）

三种原生容器，**引用语义**（与 struct 一致）：变量/字段/实参持有实例**句柄**，拷贝句柄共享同一实例。
容器由 VM 原生实现（类型擦除的单套存储），元素/键/值类型在编译期登记并校验。

```c
package game;

public int demo() {
    array<int> a;                 // 默认空构造
    a.push(10); a.push(20);       // 尾部追加
    int x = a[0];                 // 索引读
    a[1] = 99;                    // 索引写
    int n = a.length();           // 长度

    map<string,int> m = {{"alice",90},{"bob",70}};  // 批量字面量（插入序，见下）
    m.set("carol", 60);           // 插入/覆盖
    int s = m.get("alice");       // 取值（缺键 → 受控错误）
    int d = m.get("nobody", -1);  // 取值带默认（缺键返回默认）
    bool h = m.has("alice");      // 存在性
    m.remove("alice");            // 删除

    set<int> st = {7, 3, 11};     // 批量字面量（插入序）
    st.add(7);                    // 插入（重复 → 拒绝，返回 false）
    bool p = st.has(7);           // 存在性
    st.remove(7);                 // 删除

    for(int i = 0; i < a.length(); i = i + 1) { n = n + a[i]; }  // 经典三段式 for
    for(x : st) { n = n + x; }    // 范围 for / foreach
    for(k, v : m) { n = n + v; }  // 双变量：键 + 值
    return n;
}
```

**构造形式**：

```c
array<int> a;                     // 空
array<int> b = array<int>{1,2,3}; // 类型化花括号字面量（表达式，v5 起）
array<int> c = array<int>(5);     // 定长零初始化（length=5，仅 array 有）
array<int> e = {1,2,3};           // 裸花括号批量初始化（声明位，v6 新增）
```

> 注意：裸花括号 `{...}` 只在**局部声明的初始化位**生效（v6 新增，见下）；类型化形式 `array<T>{...}`
> 仍是普通表达式。map/set 的批量字面量同样是 v6 新增（v5 及以前只能空构造后经方法填充）。

**方法一览**（JS 风格，经构建器脱糖为容器操作码）：

| 容器 | 方法 |
|------|------|
| `array<T>` | `push(v)` `pop()` `insert(i,v)` `remove(i)` `resize(n)` `clear()` `length()`；索引 `a[i]` 读/写 |
| `map<K,V>` | `set(k,v)` `get(k)` `get(k,default)` `has(k)` `remove(k)` `clear()` `length()` `keys()` |
| `set<T>` | `add(v)` `has(v)` `remove(v)` `clear()` `length()` `keys()` |

**批量字面量（v6 新增）**：声明处可用裸花括号一次性填充容器，免去逐项 `push/set/add`。

```c
array<int>   a = {4, 5, 6};                  // 元素表
set<int>     s = {7, 3, 7, 11};              // 元素表（重复项去重 → 长度 3）
map<int,int> m = {{1,10},{2,20},{3,30}};     // 每项恰为 {键,值}
for(map<int,int> q = {{4,40}}; q.length() > 0; ) { q.clear(); }  // for 的 init 声明位同样支持
```

- 项按**书写顺序**插入，故迭代顺序可预期；`map` 重复键**覆盖值但不移动插入位置**，`set` 重复元素只保留首次。
- 定类型形式（`array<T>{...}` / `map<K,V>{{...}}` / `set<T>{...}`）仍是普通表达式，可用于赋值、实参、返回值：
  `m = map<string,int>{{"a",1},{"b",2}};`、`cnt(map<int,int>{{1,2}})`、`return set<int>{7};`。
- 裸 `{...}` **不能**用于全局声明、也不能用于非容器类型 → 构建期受控错误
  （`brace initializer is only supported for ...` / `... not supported for global`）。
- 项的类型须与登记的元素/键/值类型一致，否则构建期错误（`map key type mismatch`、
  `map value type mismatch`、`set element type mismatch`）；元数也校验：`map` 写单项、
  `array`/`set` 写 `{k,v}` 形项均报错（`map<K,V> initializer requires ...`、
  `takes single values, not {key,value} pairs`）。
- **不支持裸花括号嵌套**：`array<array<int>> g = {{1,2}};` 报错，内层请用定类型字面量或已声明变量。
- 不支持尾逗号；`map`/`set` 没有 `(n)` 定长构造形式（语法层即拒绝）。

**范围 for / foreach（v6 新增）**：直接遍历容器，无需手写索引或 `keys()` 快照。

```c
for(x : a) { }         // array：元素
for(i, x : a) { }      // array：下标 + 元素（首元须为 Int）
for(e : s) { }         // set：元素（只能一元）
for(k, v : m) { }      // map：键 + 值（必须二元）
for(x : mk()) { }      // 可遍历对象是表达式（只求值一次）
```

- **复用 `for` 关键字**，按形状区分：`for(ID : expr)` 与 `for(ID, ID : expr)` 为范围 for；
  `for(init; cond; post)`（含 `for(;;)`）仍是经典三段式 for。不引入新关键字，向后兼容既有脚本。
- **顺序**：array 按下标升序；map/set 按**插入序**（与 `keys()`、宿主 `First()/Next()` 完全一致）。
- **循环变量是函数作用域的局部**（与 `VarDecl` 同级，非块作用域），编译器为其登记槽位：
  兄弟循环同名复用同一槽位；类型不一致 → `foreach variable type conflict: X`；
  遮蔽形参 → `foreach variable shadows parameter: X`。
  循环体内对循环变量的写入**不会写回容器**。
- **元数约束**：map 必须二元（否则 `map foreach needs two variables: for(k,v:m)`）；
  set 必须一元（否则 `set foreach needs one variable: for(v:s)`）；array 一元或二元皆可。
  容器类型信息缺失（如仅由宿主登记的容器）时按未知类型宽松处理，二元形式默认取键。
- **遍历源必须是容器**：对 `int` / `string` / struct 等使用 → 构建期错误
  `foreach iterable is not a container: X`（不会静默产生零次迭代）。
- **迭代期改写容器**：array 游标即下标，中途 `push` 会访问到新元素；map/set 删除当前条目属未定义行为，
  但保证安全收尾（序链断开即结束迭代，不崩溃、不死循环、不泄漏）。
  哈希容器游标带**代际号**：槽位复用或表重建使旧代际失效 → 游标判废、迭代安全终止（不会误访复用槽）。
- **`break` / `continue` / `return` 均可用**：`continue` 跳回游标推进点（故游标不会漏步）；
  从循环体内 `return` 由帧弹出规则释放隐藏局部与容器引用。
- 实现：脱糖为两个隐藏局部（`$forit_N` 容器句柄、`$forcur_N` 的 `Int64` 游标，初值 `-1`；
  array 游标=下标，map/set 游标=`(generation<<32)|槽位` 打包值）
  + `IterNext` / `IterKey` 指令（见 §2）。反例：`for(x : 1)`、`for(k,v : s)`（set 二元）均构建期拒绝。

**语义要点**：

- **引用共享**：`array<int> b = a;` 后 `b.push(...)` 反映到 `a`；身份比较 `a == b` 比句柄。
- **map 缺键**：`m[k]` / `m.get(k)` 缺键 → 受控运行时错误（不崩溃）；用 `has(k)` 预判或 `get(k,default)` 兜底。
- **set 去重**：`add` 已存在元素返回 `false`（不重复插入）。
- **键类型**：map/set 键为标量或 string（按值哈希/相等）；**不支持 struct/容器句柄作键**。
- **`keys()` 快照**：返回 `array<K>`（map）或 `array<T>`（set）的新数组快照，**按插入序**排列，
  与范围 for / `First()`/`Next()` 遍历次序一致；也可直接用 `for(k,v:m)` / `for(e:s)` 免拷贝遍历。
- **嵌套容器**：`array<array<int>>`、`map<int,V>`（V 为 struct）等合法；元素/值持句柄，引用图随实例堆管理。
- **全局容器**：`array<int> g;` 运行期首次访问惰性分配空实例（全局声明处不支持裸花括号批量字面量，
  须在函数内 `push/set/add` 填充）；与 struct 全局（null-until-assigned）不同，容器全局自动就绪。

**编译期/运行期限制**：

- 索引/长度/resize 参数须为整数；键/元素/值类型须与登记类型一致（否则受控拒绝）。
- **对索引结果再取成员不支持**：`vs[0].x`（元素为 struct）请经函数传参 `vx(vs[0])`；
  **struct 字段持有的容器再索引** `p.arr[i]` 暂不支持（后续扩展）。
- 容器↔struct 循环引用无法被引用计数回收（与 struct 现状一致），tracing GC 后续统一解决。

**内存管理**：容器实例与 struct 共用实例堆 + 引用计数 + 宿主分配器（见 §4.5/§4.6）；
插入转移入参引用、失败释放，删除/清空释放元素句柄，帧弹出即时回收。

### 1.12 逻辑运算符与控制流补充

- **`&&` / `||` 短路值语义**：表达式取值是**最后一个被求值操作数的原值**（非强制 bool）——
  如 `2 && 3` → `3`、`0 || 5` → `5`；前端常量折叠与运行时求值共用同一套语义，
  全局初始化器与函数体内的结果保证一致。作 `if`/`while`/`for` 条件时按真值判断使用。
- **`switch`**：`case` 常量标签 + `default`；`break` 跳出 switch。
  switch 体内的 `continue` 作用于**最近的外层循环**；无外层循环时写 `continue` → 编译错误
  （不会误跳进 switch 尾部）。
- **`break` / `continue` 在范围 for 中**：语义与普通循环一致；`continue` 跳回游标推进点，不漏步。

---

## 2. 字节码格式 DBCM v6

编译产物 `Program` 可序列化为版本化二进制制品（magic `DBCM` = `0x4D434244`，version **6**）。
v6 不新增段，只在函数指令流中引入两条迭代操作码（`IterNext` / `IterKey`，供范围 for 使用）。

段布局：

1. 包表（package）
2. 符号表（symbol：Func / Native / Global / Enum / Struct，附包归属、可见性、类型签名、索引）
3. native 导入表（native_imports）
4. 全局表（global：限定名 + 类型 + 常量初值）
5. 枚举表（enum）
6. 函数表（function：指令序列）
7. **结构体表（struct_table，v4 新增）**：`StructDef` 注册表，`struct_id` = 本表下标
   （限定名 / 包归属 / 可见性 / Kind(Managed·Native) / 字段表 / size / align）。
8. **容器类型表（container_table，v5 新增）**：`ContainerTypeDef` 注册表，`container_id` = 本表下标
   （Kind(Array·Map·Set) / 元素类型 elem / 键类型 key / 值类型 value）。

**类型引用编码（v5）**：`TypeRef` = `kind(i32) + struct_id(i32) + container_id(i32)`。
标量两者皆 -1；`Struct` 用 `struct_id`（`container_id=-1`）；`Array/Map/Set` 用 `container_id`（`struct_id=-1`）。
v4 为 `kind+struct_id`（无 container_id）；v3 仅 `kind`。

加载校验（`Deserialize` 自动 `Verify`）：

- 接受 version **3 / 4 / 5 / 6**（v3 标量、v4 结构体、v5 容器制品仍可加载），拒绝其它版本、尾随字节、重复符号、空程序。
- `LoadGlobal` / `StoreGlobal` 索引越界检查；struct 字段下标 / `struct_id` / `container_id` 越界检查。
- 类型引用互斥校验：Struct 不带 container_id，容器不带 struct_id，标量两者皆 -1。
- 重算 fast-path 标志（`fast_int` / `fast_float`）；**含 struct/容器签名（参数/返回）的函数禁走 fast 路径**。

指令为 `{OpCode op; int32_t a, b, c;}`。struct 操作码：

|  opcode | 操作数 | 语义 |
|------|------|------|
| `NewStruct` | a=struct_id | 分配零初始化 managed 槽，压入句柄（refcount=1） |
| `GetField` | a=field_idx, b=struct_id | 弹句柄、压字段值 |
| `SetField` | a=field_idx, b=struct_id | 弹值、弹句柄、写字段（净 -2） |

容器操作码（v5，a 多为 `container_id`）：

|  opcode | 语义 |
|------|------|
| `NewArray` / `NewMap` / `NewSet` | 分配空容器槽，压入句柄（refcount=1） |
| `ArrayLen` / `ArrayPush` / `ArrayPop` / `ArrayGet` / `ArraySet` / `ArrayInsert` / `ArrayRemove` / `ArrayResize` / `ArrayClear` | array 长度/增删/索引读写/定长/清空 |
| `MapLen` / `MapGet` / `MapGetDefault` / `MapSet` / `MapHas` / `MapRemove` / `MapClear` / `MapKeys` | map 长度/取值(带默认)/插入/存在/删除/清空/键快照 |
| `SetLen` / `SetAdd` / `SetHas` / `SetRemove` / `SetClear` / `SetKeys` | set 长度/去重插入/存在/删除/清空/键快照 |

迭代操作码（v6 新增，范围 for 专用；操作数一律是**局部变量下标**，`b` 为隐藏 `Int64` 游标，初值 `-1`）：

|  opcode | 操作数 | 语义 |
|------|------|------|
| `IterNext` | a=容器局部, b=游标局部, c=值局部 | 游标前进一位；命中则把该条目**值**写入局部 `c`（array=`arr[i]`、map=value、set=key）并压入 `true`，否则压入 `false` 且游标不动（净 +1） |
| `IterKey` | a=容器局部, b=游标局部 | 把游标当前条目的**键**压栈（array=下标、map=key、set=元素），供双变量 foreach（净 +1） |

- array 的游标就是下标（`next = cur + 1`）；map/set 经 `HashData::FirstCursor()` / `NextCursor(cur)`
  沿**插入序**链推进（游标低 32 位为序链槽位、高 32 位为槽代际号，槽复用/重建即判旧游标失效），
  故迭代次序 = 插入次序，与 `keys()`、宿主 `First()/Next()` 一致。
- 容错：局部 `a` 不是容器 / 句柄为空 / 条目已失效 → 一律压 `false`（值压 `Void`），**不报运行时错误**，
  因此迭代期内删除当前条目也能安全收尾。仅局部下标越界才置 `error`。

算术语义要点：

- `%` `&` `|` `^` `<<` `>>` 对 32 位操作数恒按 `int` 处理。
- `int / int` → `float`（非截断）；除零 → 0。
- 64 位 / double 提升：`int64 op int64 → int64`，`int op int64 → int64`，double 主导。
- **移位与回绕为定义行为**：移位量按位宽掩码（32 位 `&31`、64 位 `&63`），
  有符号溢出按二进制补码回绕——不产生未定义行为。
- **窄 cast**（`(int8)x` / `(uint16)x` 等）截断**值**，但常量标签保持 `Int`/`UInt`
  不细分（序列化往返无损；见 `WriteValue` 不变量注释）。
- **比较**：string ↔ 数值 → 运行时受控错误（不做隐式转换）；同为无符号的整数比较
  （`uint` ↔ `uint64`）恒按**无符号**语义（与融合执行路径一致）；
  混合符号整数比较按 C 通常算术转换（如 `(int64)5 < UINT64_MAX` 为真）。
- **常量折叠与运行时一致**：折叠与执行共用 `DevilSemantics.h` 同一套语义。
  有意分歧：全局初始化器中的除零在**构建期**报错（编译期折叠），运行时除零 → 0。
- **已知限制（L5）**：fast-int 路径的 `Ret` 返回值标签折叠为 `Int`
  （格式无 return_type 字段，细分需后续 DBCM 扩展）；数值正确，仅标签精度受限。

---

## 3. VM 状态格式 DBCS v3

`SaveState` 产物为独立于模块格式的状态制品（magic `DBCS` = `0x53434244`，version **3**）：

头部：magic + version + **程序指纹**（u64）→ 段（**严格按此顺序**）：

1. `value_stack`（值栈）
2. `callstack`（每帧：函数**全限定名** + pc + base）
3. `global_values`（脚本全局当前值）
4. `last_result`
5. `VMState`
6. `error`
7. **instance heap（v2 引入 managed，v3 扩展容器）**：live 槽表，每槽公共头
   `{index, generation, type_id, refcount, kind}`（kind ∈ Managed·Array·Map·Set；native 不入档），
   再按 kind 分支载荷：
   - **Managed**：`field_count(i32) + 字段值×field_count`；
   - **Array**：`count(u32) + 元素值×count`；
   - **Map**：`count(u32) + {键, 值}×count`；
   - **Set**：`count(u32) + 键×count`。
   键编码：`tag(u32)` + 字符串 / 标量原始 8 字节（非浮点按 u64 原始位，与哈希/相等一致，往返位精确）。
   map/set 沿**插入序链**写出，载入按同序重插，故插入次序跨存档保持（计数与序链不一致视为内部损坏 → 拒绝）。

关键不变量：

- **程序指纹**：`BytecodeModule.ComputeFingerprint()` = hgl FNV1a64 作用于确定性序列化字节。`LoadState` 校验指纹，不匹配 / 截断 / 坏 magic / 尾随字节 → 拒绝。状态只对**同一份字节码**有效。
- **指针 → 符号间接化**：调用栈帧存全限定名而非地址，恢复时 `GetFunction` 重解析；查不到 → 受控错误。
- **句柄无需重映射**：heap 段按**原 index/generation** 精确重建槽（`RestoreManaged` / `RestoreArray` / `RestoreMap` / `RestoreSet`），
  故值栈/全局/结果/嵌套字段/容器元素与值中的 u64 句柄恢复后依然有效；各槽 refcount 以记录为准（恢复不 Retain）。
- **版本兼容**：`LoadState` 接受 version **2 或 3**（v2 堆段恒按 Managed 解析，无 kind 字段）；v3 读 kind 分支。
- **native 槽不可序列化**：存在 live native（宿主指针）槽时 `SaveState` 返回 **false**；
  native 绑定与宿主内存由宿主在恢复后另行重建（见 §7）。
- **完整性校验**：`LoadState` 拒绝重复 index、generation==0、非法/native kind、field_count<0、悬空句柄
  （值栈/全局/结果/嵌套字段/容器元素/map 值引用了不存在的槽）。
- **保存点**：仅 `Pause` / `Stop`（指令边界）可保存；`arg_buffer` / `string_list` 非空时拒绝保存。
- 失败加载先解析到临时量，**不破坏**现有状态。

---

## 4. C++ 公共 API

头文件位于 `inc/hgl/devil/`。命名空间 `hgl::devil`。

### 4.1 编译（`DevilCompiler.h`）

```cpp
#include <hgl/devil/DevilCompiler.h>

hgl::devil::Compiler compiler;
compiler.AddSource(src_text, len, "file.ds");   // 阶段一：解析 + 收集符号
// ... 可多次 AddSource（多文件合成一个程序）

hgl::devil::Program program;
if (!compiler.BuildProgram(program)) {           // 阶段二：链接 + 发射
    for (auto &d : compiler.GetDiagnostics()) { /* d.message / d.loc */ }
}

std::vector<uint8_t> bytes;
program.Serialize(bytes);                        // DBCM v6
// program.Deserialize(bytes);                   // 反向加载
```

- 零源 `BuildProgram` 失败。
- `Diagnostic` 携带 severity / message / package / symbol / `SourceLocation`。

### 4.2 运行（`DevilRuntime.h`）

```cpp
#include <hgl/devil/DevilRuntime.h>

hgl::devil::VM vm;
vm.Load(program);            // 或 vm.Load(bytes) 加载 DBCM 制品
vm.BindNative("game.ai::log", &HostLog);   // 惰性绑定宿主 native
vm.MapProperty("game.ai::counter", &host_counter);  // 宿主全局映射

std::string err;
vm.VerifyBindings(err);      // 可选：检查 native 绑定完整性

hgl::devil::Context *ctx = vm.CreateContext();   // 调用方接管所有权
hgl::devil::AstValue r = ctx->Call("game.ai::add", {1, 2});  // 原生字面量自动转 AstValue
delete ctx;
```

- `VM` 持有独立的 `BytecodeModule` 副本；不可拷贝。
- **生命周期顺序**：`Context` 持有 VM 内部模块的裸指针——必须先 `delete` 所有
  `Context`，再销毁 `VM`；VM 析构后残留 Context 调用为未定义行为。
- 函数名一律用**限定名** `pkg::name`。
- `Call` / `Start` 校验实参个数与函数签名一致，不符 → 受控错误。
- **传参自动转换**：`Call` 的 `{...}` 可直接写原生字面量/变量——`AstValue` 提供 `bool`/`int`/`uint`/`int64`/`uint64`/`float`/`double`/`const char*`/`std::string` 隐式转换构造，故 `{1, 2}`、`{1, 2.5, "x"}` 均可，混合类型列表也支持；`Make*` 工厂等价可用。
- **返回值所有权**：`Call`/`Start` 的结果为**移交语义**（内部 `StealLastResult` 摘走 `last_result`，
  不再被后续执行覆盖/释放）；返回值若持有 struct/容器句柄，宿主用毕须调 `ctx->ReleaseValue(r)`
  归还引用，否则实例堆泄漏。对称地，宿主放入的句柄按既有契约 retain/转移（`RetainVal`/`ReleaseVal` 公开）。

### 4.3 执行控制与状态（`DevilContext.h`）

```cpp
ctx->Start("game.ai::main");   // 同步执行至返回；返回真实成败
ctx->Pause();                  // Run → Pause（提供保存点）
ctx->Stop();                   // 任意 → Stop
VMState s = ctx->GetState();   // dvsRun / dvsPause / dvsStop

std::vector<uint8_t> state;
ctx->SaveState(state);         // 仅 Pause/Stop 可保存
ctx->LoadState(state);         // 恢复执行状态 → 可续跑
```

- **Start 续跑语义**：若存在未完成调用帧（`LoadState` 恢复点）→ 从恢复点**续跑**
  （入口名仅用于 public 校验）；否则从入口无参执行。失败 → 返回 `false`、
  置 `dvsStop` 并记录错误（真实结果传播，不吞错）。
- **Pause 边界语义**：`Call`/`Start` 为同步执行，`Pause()` 是协作式边界标记
  （执行循环不中途轮询）；保存点由调用栈推导——有帧 = Pause、无帧 = Stop。
  `LoadState` 恢复出未完成帧时自动置 Pause，随后 `Start` 即续跑。

`AstValue`（`DevilValue.h`）：`MakeVoid/Bool/Int/UInt/Int64/UInt64/Float/Double/String`，
`IsNumeric/ToBool/ToInt/ToUInt/ToInt64/ToUInt64/ToFloat/ToDouble/ToString`。

### 4.4 宿主绑定（`DevilModule.h`）

类型安全的 `MapFunc`（自由函数 / 成员函数）与 `MapProperty`：

```cpp
hgl::devil::Module module;
module.MapFunc("print", &PrintFunction);          // 自由函数
module.MapFunc("obj", &obj, &Class::Method);      // 成员函数
module.MapProperty("int counter", &counter);      // "<type> <name>" 介绍串
```

支持绑定类型：`bool int int8 int16 int64 uint uint8 uint16 uint64 float double string(char*)`。

自由函数 `BindNative(BytecodeModule&, qualified_name, fn)` 把真实函数绑到纯字节码模块的惰性 native 表。

> `Module.AddScript` / `BuildBytecode` 为底层单模块路径（`DevilBytecodeTests` 仍用其裸名诊断）；
> 新的多包编译请用 `Compiler` / `Program` / `VM`。

### 4.5 struct 实例堆 / 分配器 / native 结构体（`DevilStruct.h`）

所有 struct 实例（脚本 managed / 宿主 native）一律经 `StructHeap` 分配/管理，为将来 tracing GC 打地基。

**句柄编码**：`index(低32) | generation(高32)`，存于 `AstValue.data.u64`；`0` 为 null。
generation 恒 ≥1，槽复用时递增，使旧句柄失效（stale）而非误指新实例。

**引用计数所有权模型**：push **retain** / pop **转移**（不 release）/ 消费方丢弃或覆盖持有槽时 release。
持有槽：值栈、全局值、实参缓冲、`last_result`、managed 字段数组。refcount→0 即时回收（managed 递归释放嵌套句柄）。

```cpp
// 宿主可注入引擎分配器（不注入用内置 CRT）；可设槽位上限（沙箱地基）。
ctx->SetStructAllocator(&my_allocator);   // IStructAllocator{ Alloc(bytes); Free(ptr); }
ctx->SetStructCapSlots(4096);             // 超上限 NewStruct → 受控 "allocation failed" 错误
size_t live = ctx->GetStructLiveCount();
hgl::devil::StructHeap &heap = ctx->GetStructHeap();
```

**宿主 native 结构体绑定**：脚本先声明 managed 布局的 struct，宿主再以真实 `offsetof` 布局
**原地改写为 Native**（`struct_id` 不变，已编译字段下标仍有效）：

```cpp
struct HostVec { int x; int y; };
hgl::devil::NativeStructInfo info;
info.size  = sizeof(HostVec);
info.align = alignof(HostVec);
info.fields.push_back(hgl::devil::FieldDef{"x", hgl::devil::TokenType::Int,
    (int32_t)offsetof(HostVec,x), (int32_t)sizeof(int)});
info.fields.push_back(hgl::devil::FieldDef{"y", hgl::devil::TokenType::Int,
    (int32_t)offsetof(HostVec,y), (int32_t)sizeof(int)});
info.deleter = &HostFreeVec;              // null 表示宿主自管内存，堆不释放
// mod 为已加载的 BytecodeModule（脚本须先声明同名 managed struct）
int32_t sid = mod.BindNativeStruct("game::HostVec", info);   // 未知名字 → -1
```

- **字段顺序必须与脚本 struct 声明顺序一致**（VM 以字段下标访问）。
- native 函数返回/接收 `NativeT*` 编组为 Struct 句柄（`WrapNative`，refcount=1）；帧弹出触发 deleter。
- **Native 类型不可 `NewStruct`**（脚本不能构造宿主布局实例）；managed 实例不可按指针传 native。
- native 字段仅标量（宿主内存布局），不支持嵌套 struct 句柄字段。

**宿主访问 managed 实例**：managed 无宿主内存布局，不能按 `NativeT*` 编组；改用 `DevilStructRef`
按句柄读写字段数组（写 struct 值字段须自行 Retain 新值 / Release 旧值，与 VM `SetField` 一致）：

```cpp
hgl::devil::DevilStructRef ref(handle, &heap);
if (ref.IsValid()) {
    hgl::devil::AstValue *fields = ref.Fields();   // field_count 个 AstValue
    fields[0] = hgl::devil::AstValue::MakeInt(7);  // 标量字段直接赋值
}
```

### 4.6 容器实例 / 宿主访问（`DevilStruct.h`）

容器与 struct **共用同一 `StructHeap`**：句柄编码、generation、引用计数所有权模型、宿主分配器
（`SetStructAllocator`）与槽位上限（`SetStructCapSlots`）完全一致（见 §4.5）。槽 `kind` 区分
Managed / Native / Array / Map / Set；容器存储为类型擦除的 `ArrayData`（连续元素）与 `HashData`
（开放寻址哈希桶，map/set 共用，`has_value` 区分）。
`HashData` 的条目存放在**分页数组**里（`Entry**pages`，页大小 16），条目一经分配永不搬移：
桶链用 `hash_next`，另有一条**插入序链** `order_prev/order_next` 供 `FirstIndex()/NextIndex()`、
`FirstEntry()/NextEntry()` 顺序遍历；重复键覆盖值**不移动**插入位置，删除后重插落到尾部。

**宿主按句柄访问容器**（与 `DevilStructRef` 并列）：

```cpp
hgl::devil::DevilArrayRef ar(handle, &heap);   // array
if (ar.IsValid()) {
    size_t n = ar.Length();
    hgl::devil::AstValue *elems = ar.Data();   // n 个元素（借用，写句柄须自行 Retain/Release）
}
hgl::devil::DevilMapRef mr(handle, &heap);     // map（HashData，has_value=true）
hgl::devil::DevilSetRef sr(handle, &heap);     // set（HashData，has_value=false）

// 宿主按插入序遍历 map/set（与脚本 keys() / 范围 for 同序）
for (const hgl::devil::HashData::Entry *e = mr.First(); e; e = mr.Next(e)) {
    // e->key（DevilKey）、e->value（借用）；分页存储保证 e 指针在容器未改动期间稳定
}
```

- 容器元素/值若为 struct/容器句柄，插入**转移**引用、删除/清空**释放**；宿主直接改写须遵循同一所有权契约。
- 键为标量/string（`DevilKey::FromValue`），按值哈希/相等；不支持句柄键。
- `keys()` 快照与宿主 `First()/Next()` 均为**插入序**（v6 起；v5 及以前为哈希桶序）。
  `First()/Next()` 返回的条目指针仅在被遍历容器未被改动期间稳定（插入/删除可致重排链）。
- 容器实例随 DBCS v3 heap 段保存/恢复（见 §3、§7），map/set 沿插入序链存档 → 插入次序跨存档保持；native 槽不入档。

---

## 5. devilc 命令行工具

```bash
devilc [-o out.dbc] input.ds [more.ds ...]
```

- 多个输入文件合成**一个程序**。
- 默认输出：首个输入名改后缀为 `.dbc`。
- 编译错误 → stderr 诊断 + 退出码 1。

示例：

```bash
devilc -o demo.dbc demo.ds
# demo.ds: package demo; public int main(){ return 7; }
```

产物 `.dbc` 可由仅链接 `devil_vm` 的程序加载运行（见 `examples/DevilVMOnlyLoad.cpp`）。

---

## 6. 构建目标

| 目标 | 内容 | 依赖 |
|------|------|------|
| `devil_vm` | 运行时 + 字节码格式 + native ABI + 值类型（**无** flex/bison/前端/编译器/构建器） | — |
| `devil_compiler` | 前端 + AST + 构建器 + 编译器 | PUBLIC `devil_vm` |
| `devilc` | `.ds` → `.dbc` CLI | `devil_compiler` |
| `CMScript` | 聚合库（兼容既有示例与 ULRE 集成） | 全部 |

构建选项：

- `CMSCRIPT_ENABLE_DEVIL`（默认 ON）—— DevilScript 后端。
- `DEVIL_REGEN_PARSER`（默认 OFF）—— 从 `.y`/`.l` 重新生成前端（需 bison ≥ 3.8 / flex；Windows 用 winflexbison 子模块工具）。预生成产物已提交于 `src/DevilVM/generated/`，普通构建无需 flex/bison。

### 原生调用 ABI 平台边界（重要）

native 调用 thunk 按平台**二选一**，两套 ABI 不可混用：

| 平台 | 文件 | ABI | 寄存器分配 |
|------|------|-----|-----------|
| Windows x64（MSVC） | `MicrosoftCallX64.asm`（ml64 自动汇编） | MS x64 | **按位置**：rcx/rdx/r8/r9 + xmm0–3 按参数序号 |
| Linux/Unix x64（GCC/Clang） | `GccCallX64.cpp`（内联汇编） | SysV | **按种类独立**：整数 rdi/rsi/rdx/rcx/r8/r9、浮点 xmm0–7 各自计数，超出走栈 |

- 上层 `DevilBytecodeNative.cpp` 按平台打包实参：Windows 顺序传 `SystemFuncParam`；
  SysV 重排为 `[6 整数槽][8 浮点槽][溢出按声明序]`（零扩展、声明序溢出）。
- `GccCallX64.cpp` **仅** Linux/Unix x64 编译（Windows/非 x64/非 GCC·Clang → `#error`）。
  **严禁把它改成 Windows 传参方式**——Windows 路径永远只走 `MicrosoftCallX64.asm`。
- Linux 侧执行验证待 CI（本机仅 MSVC 门禁）。

---

## 7. 保存/恢复契约

- `LoadState` 只恢复**执行状态**（值栈 / 调用栈 / 脚本全局 / 结果 / **instance heap：managed struct + 容器**）。
- **native 实现**与**宿主 `MapProperty` 全局**由宿主在恢复后另行重绑（进程地址不可移植）。
- **instance heap**：live managed struct 与 array/map/set 容器随 DBCS v3 heap 段保存/恢复（句柄不变，refcount 精确还原）；**live native（宿主指针）槽不可序列化**——存在时 `SaveState` 返回 false。恢复后 native 结构体布局需宿主重新 `BindNativeStruct`。
- 脚本侧全局值随状态快照恢复；宿主全局值归宿主负责。
- 未绑 native 调用 → 受控错误（安全）；建议 resume 前先重绑 / `VerifyBindings`。
- 恢复流程：`LoadState`（重建栈/帧/pc）→ `Start`/续跑（从 Pause 继续）。

---

## 8. 验证基线

双配置（Debug + Release）门禁：

- `DevilCompilerTests`：1144 通过 / 0 失败（含恶意制品负例探针：序列化 `Verify` 补全、
  DBCS 计数上限、null-VM `SaveState` 原子性、foreach 迭代期改写、重复 label 等）。
- `DevilParserTests`：86 通过 / 0 失败。
- `DevilBlobTests`：81 通过 / 0 失败（DBCS/DBCM 恶意制品：计数/索引上限、帧重叠、事务式回滚）。
- `DevilDSTests`：37 用例（§9），review 回归项修复入册后全 PASS（无 XFAIL/XPASS 残留）。
- `DevilBytecodeTests` / 四个逐行基线一致：`DevilVM_Hello` / `DevilVM_Goto` / `DevilSyntaxTests` / `DevilBytecodeTests`。
- `DevilVM_Struct` 末尾断言 `live after main = 0`（实例堆无泄漏）。
- 分离证明：`devilc` 编译样例 → `.dbc`；`DevilVMOnlyLoad`（仅链 `devil_vm`）加载运行返回正确结果。
- 结构体可运行范例：`DevilVM_Struct`（`examples/struct_devilvm.cpp`）——演示构造/引用语义/身份比较/嵌套句柄/引用传参，以及宿主自动转换 `Call` 与 `DevilStructRef` 字段读取。
- 容器可运行范例：
  - `DevilVM_Array`（`examples/array_devilvm.cpp`）——空/字面量/定长构造、push/pop/insert/remove/resize、索引读写、引用共享、嵌套 `array<array<int>>`、宿主 `Call` 与 `DevilArrayRef`。
  - `DevilVM_Map`（`examples/map_devilvm.cpp`）——set/get/get(默认)/has/remove/clear/length、缺键受控错误、`keys()` 插入序快照、struct 值、批量字面量、宿主 `DevilMapRef` 与 `First()/Next()` 顺序枚举。
  - `DevilVM_Set`（`examples/set_devilvm.cpp`）——add 去重、has/remove/clear/length、`keys()` 插入序快照、批量字面量、宿主 `DevilSetRef`。
- 迭代可运行范例：`DevilVM_Foreach`（`examples/foreach_devilvm.cpp`）——map/set/array 范围 for（单/双变量）、插入序、迭代期内改写、`break`/`continue`、循环变量复用与遮蔽规则、struct 字段容器、宿主 `DevilMapRef` 枚举，并断言结束时实例堆 `live = 0`（无泄漏）。
- 迭代格式往返：`devilc` 编译含 foreach / 批量字面量的 `.ds` → `.dbc`（DBCM v6），仅链 `devil_vm` 的 `DevilVMOnlyLoad` 加载执行，结果与内联编译一致（阶段11 样例 `main` = 7；foreach 综合样例 = 178；批量字面量 + 四形态 foreach 样例 = 126）。

---

## 9. 测试套件（`tests/`）

脚本层用例统一放 `tests/ds/`（纯 `.ds` 文件，**不在 C++ 内硬编码脚本**），由 `DevilDSTests`
驱动（源文件 `tests/DevilDSTests.cpp`，公共断言/指令设施在 `tests/DevilTestKit.h`）。
宿主 API / 恶意制品 / 只有 C++ 可达的路径仍留在 `DevilCompilerTests`、`DevilBlobTests` 内。

**指令格式**：写在文件首部注释行（`// @xxx`），harness 据此选择验证流水线：

| 指令 | 含义 |
|------|------|
| `// @expect-parse` | 只需语法层通过（解析测试） |
| `// @expect-reject "子串"` | 语法层必须拒绝，诊断含该子串 |
| `// @expect-build-error "子串"` | 编译/构建期报错，诊断文本匹配子串 |
| `// @expect-runtime-error "子串"` | 构建成功，但运行触发受控运行时错误 |
| `// @expect-return N` | `main` 必须返回 N |
| `// @known-fail ID` | 已知缺陷挂起：不通过记 XFAIL（套件仍绿）；修复合入后翻转为 PASS 并**删除该标记**（残留 XPASS 会被报告） |

**目录职责**：

- `tests/ds/features/` —— 特性覆盖：types / literals / containers / struct / foreach / string / native / control。
- `tests/ds/edge/` —— 易错写法固化：合法程序的边界行为（溢出、移位掩码、除零、遮蔽、重名等）钉死为断言。
- `tests/ds/regress/` —— review 问题清单回归用例（X1/B1/C1-C10/D 系复现）；对应修复提交时翻转 `@known-fail`。
- `tests/ds/samples/` —— 与 examples 共用的样例脚本。

> 注意：带指令的 `.ds` 必须存为 **UTF-8 无 BOM**——BOM 会挡住首行 `//` 指令解析，导致指令被静默跳过。
> 无指令的文件按“编译成功 + `main` 可运行”处理。