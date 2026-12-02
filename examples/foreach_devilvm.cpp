// Devil 范围 for（foreach）范例：演示 for(v:c) 与 for(k,v:c) 两种形态在
// array<T> / set<T> / map<K,V> 上的行为、插入序遍历（F2）、break/continue、
// 容器套容器、以及宿主侧用同一插入序链（First/Next）与脚本 foreach 对齐输出。
// 迭代期对容器的增删属未定义行为（引擎保证安全终止、不崩溃、不泄漏）。
#include <iostream>
#include <memory>
#include <string>
#include <hgl/devil/DevilVM.h>
#include <hgl/devil/DevilStruct.h>

namespace
{
    void PrintStr(const char *text)
    {
        std::cout << (text ? text : "(null)") << std::endl;
    }
}

int main()
{
    const char *script = R"SCRIPT(
package demo;

public native void print(string s);

public int sumValues(map<int,int> m)   // 双变量：键值成对
{
    int s = 0;
    for (k, v: m) { s = s + v; }
    return s;
}
public string keyOrder(map<int,int> m) // 键序 = 插入序（非哈希桶序）
{
    string r = "";
    for (k, v: m) { r = r + itos(k) + " "; }
    return r;
}
public map<int,int> makeMap()          // 返回容器句柄，供宿主按插入序枚举
{
    map<int,int> m = {{5,10},{2,20},{9,30}};
    return m;
}

public void main()
{
    // 1) map 双变量：写入顺序决定遍历顺序（{{7,1},{3,2},{11,3},{1,4}} 免逐项 set）
    map<int,int> m = {{7,1},{3,2},{11,3},{1,4}};
    print("map order : " + keyOrder(m));
    print("map sum   : " + itos(sumValues(m)));

    // 2) array 单变量（元素）/ 双变量（下标 + 元素）
    array<string> names = {"a","b","c"};
    string cat = "";
    for (x: names) { cat = cat + x; }
    print("array els : " + cat);

    string indexed = "";
    for (i, e: names) { indexed = indexed + itos(i) + "=" + e + " "; }
    print("array idx : " + indexed);

    // 3) set 单变量（元素本身），去重后仍按首次插入序
    set<int> s = {7, 3, 7, 11};
    string elems = "";
    for (v: s) { elems = elems + itos(v) + " "; }
    print("set order : " + elems);

    // 4) break / continue 与经典 for 语义一致
    array<int> nums = {1,2,3,4,5,6};
    int total = 0;
    for (n: nums)
    {
        if (n % 2 == 0) { continue; }     // 跳过偶数
        if (n > 5)      { break; }        // 提前结束
        total = total + n;
    }
    print("odd<=5    : " + itos(total));

    // 5) 容器套容器：外层元素是内层容器
    array<array<int>> grid;
    array<int> r1 = {1,2};
    array<int> r2 = {3,4};
    grid.push(r1);
    grid.push(r2);
    int cells = 0;
    for (row: grid) { for (cell: row) { cells = cells + cell; } }
    print("grid sum  : " + itos(cells));

    // 6) string 键的 map：IterKey 产出 string
    map<string,int> ports;
    ports.set("http", 80);
    ports.set("tls", 443);
    for (name, port: ports) { print("svc       : " + name + " -> " + itos(port)); }

    // 7) 空容器不进入循环体
    map<int,int> empty;
    int hits = 0;
    for (k, v: empty) { hits = hits + 1; }
    print("empty     : hits = " + itos(hits));

    // 8) 兄弟循环可复用同名循环变量（局部为函数作用域，类型一致即复用槽位）
    array<int> xs = {1};
    array<int> ys = {2};
    int acc = 0;
    for (v: xs) { acc = acc + v; }
    for (v: ys) { acc = acc + v; }
    print("reuse var : acc = " + itos(acc));
}
)SCRIPT";

    hgl::devil::Compiler compiler;
    if(!compiler.AddSource(script))
    {
        std::cerr << "AddSource failed." << std::endl;
        return 1;
    }

    hgl::devil::Program program;
    if(!compiler.BuildProgram(program))
    {
        std::cerr << "BuildProgram failed." << std::endl;
        for(const auto &d:compiler.GetDiagnostics())
            std::cerr << "  " << d.message << std::endl;
        return 1;
    }

    hgl::devil::VM vm;
    if(!vm.Load(program))
    {
        std::cerr << "VM.Load failed." << std::endl;
        return 1;
    }
    if(!vm.BindNative("demo::print", &PrintStr))
    {
        std::cerr << "BindNative failed." << std::endl;
        return 1;
    }

    const std::unique_ptr<hgl::devil::Context> ctx(vm.CreateContext());
    ctx->SetStructCapSlots(1024);

    if(!ctx->Start("demo::main"))
    {
        std::cerr << "Script execution failed." << std::endl;
        return 1;
    }

    // foreach 的隐藏迭代器/游标局部随帧弹出释放；main 返回后存活计数应归零。
    std::cout << "live after main = " << ctx->GetStructLiveCount() << std::endl;

    // 宿主侧：脚本返回的 map 句柄用 DevilMapRef + First/Next 按插入序枚举，
    // 与脚本 foreach 得到完全相同的顺序（同一 order_next 链）。
    const hgl::devil::AstValue mv = ctx->Call("demo::makeMap", {});
    const hgl::devil::DevilMapRef ref(mv.ToContainerHandle(), &ctx->GetStructHeap());
    if(ref.IsValid())
    {
        std::cout << "host map    : len = " << ref.Length() << " pairs =";
        for(const hgl::devil::HashData::Entry *e = ref.First(); e != nullptr; e = ref.Next(e))
            std::cout << " " << e->key.scalar.i64 << "->" << e->value.ToInt();
        std::cout << std::endl;
        // 宿主借用完毕需归还，否则存活计数不归零。
        ctx->GetStructHeap().Release(ref.handle);
    }
    std::cout << "live after release = " << ctx->GetStructLiveCount() << std::endl;

    return 0;
}
