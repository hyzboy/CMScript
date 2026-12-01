# DevilScript 语言与运行时参考

DevilScript 是 CMScript 的自研脚本后端。经过包化 / 两段式编译 / 纯字节码 / 编译器与
VM 分离的现代化改造后，当前形态如下：

- **类 C 语法**，强制 `package` 头 + `import` 导入，`public` 可见性门禁。
- **两段式编译**：`Compiler.AddSource`（逐源解析）→ `Compiler.BuildProgram`（整程序链接 + 发射）。
- **纯字节码执行**：AST 解释引擎已删除，字节码 VM 是唯一执行路径。
- **编译器与运行 VM 构建分离**：`devil_compiler`（前端 + 构建器）与 `devil_vm`（运行时 + 格式 + native ABI）独立成库；`devilc` 命令行把 `.ds` 编译为 `.dbc`。服务器可只链接 `devil_vm` 加载运行 `.dbc`。
- **VM 状态保存/恢复**：`SaveState`/`LoadState`（DBCS v1），支持暂停/续跑、跨进程存档。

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

> 刻意**不支持** `long`（避免与 `int`/`int64` 语义混淆）。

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

---

## 2. 字节码格式 DBCM v3

编译产物 `Program` 可序列化为版本化二进制制品（magic `DBCM` = `0x4D434244`，version **3**）。

段布局：

1. 包表（package）
2. 符号表（symbol：Func / Native / Global / Enum，附包归属、可见性、类型签名、索引）
3. native 导入表（native_imports）
4. 全局表（global：限定名 + 类型 + 常量初值）
5. 枚举表（enum）
6. 函数表（function：指令序列）

加载校验（`Deserialize` 自动 `Verify`）：

- 拒绝 version ≠ 3、尾随字节、重复符号、空程序。
- `LoadGlobal` / `StoreGlobal` 索引越界检查。
- 重算 fast-path 标志（`fast_int` / `fast_float`）。

指令为 `{OpCode op; int32_t a, b, c;}`。算术语义要点：

- `%` `&` `|` `^` `<<` `>>` 对 32 位操作数恒按 `int` 处理。
- `int / int` → `float`（非截断）；除零 → 0。
- 64 位 / double 提升：`int64 op int64 → int64`，`int op int64 → int64`，double 主导。
- **移位与回绕为定义行为**：移位量按位宽掩码（32 位 `&31`、64 位 `&63`），
  有符号溢出按二进制补码回绕——不产生未定义行为。
- **窄 cast**（`(int8)x` / `(uint16)x` 等）截断**值**，但常量标签保持 `Int`/`UInt`
  不细分（序列化往返无损；见 `WriteValue` 不变量注释）。
- **比较**：string ↔ 数值 → 运行时受控错误（不做隐式转换）；
  混合符号整数比较按 C 通常算术转换（如 `(int64)5 < UINT64_MAX` 为真）。
- **常量折叠与运行时一致**：折叠与执行共用 `DevilSemantics.h` 同一套语义。
  有意分歧：全局初始化器中的除零在**构建期**报错（编译期折叠），运行时除零 → 0。
- **已知限制（L5）**：fast-int 路径的 `Ret` 返回值标签折叠为 `Int`
  （格式无 return_type 字段，细分需 DBCM v4）；数值正确，仅标签精度受限。

---

## 3. VM 状态格式 DBCS v1

`SaveState` 产物为独立于模块格式的状态制品（magic `DBCS` = `0x53434244`，version **1**）：

头部：magic + version + **程序指纹**（u64）→ 段：

1. `value_stack`（值栈）
2. `callstack`（每帧：函数**全限定名** + pc + base）
3. `global_values`（脚本全局当前值）
4. `last_result`
5. `VMState`
6. `error`

关键不变量：

- **程序指纹**：`BytecodeModule.ComputeFingerprint()` = hgl FNV1a64 作用于确定性序列化字节。`LoadState` 校验指纹，不匹配 / 截断 / 坏 magic / 尾随字节 → 拒绝。状态只对**同一份字节码**有效。
- **指针 → 符号间接化**：调用栈帧存全限定名而非地址，恢复时 `GetFunction` 重解析；查不到 → 受控错误。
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
program.Serialize(bytes);                        // DBCM v3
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

- `LoadState` 只恢复**执行状态**（值栈 / 调用栈 / 脚本全局 / 结果）。
- **native 实现**与**宿主 `MapProperty` 全局**由宿主在恢复后另行重绑（进程地址不可移植）。
- 脚本侧全局值随状态快照恢复；宿主全局值归宿主负责。
- 未绑 native 调用 → 受控错误（安全）；建议 resume 前先重绑 / `VerifyBindings`。
- 恢复流程：`LoadState`（重建栈/帧/pc）→ `Start`/续跑（从 Pause 继续）。

---

## 8. 验证基线

双配置（Debug + Release）门禁：

- `DevilCompilerTests`：577 通过 / 0 失败。
- `DevilParserTests`：86 通过 / 0 失败。
- 四个逐行基线一致：`DevilVM_Hello` / `DevilVM_Goto` / `DevilSyntaxTests` / `DevilBytecodeTests`。
- 分离证明：`devilc` 编译样例 → `.dbc`；`DevilVMOnlyLoad`（仅链 `devil_vm`）加载运行返回正确结果。