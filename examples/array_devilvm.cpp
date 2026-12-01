// Devil array<T> 范例：演示动态数组的三种构造（默认空 / 定长零初始化 / 聚合）、
// push/pop/insert/remove/resize/clear/length 方法、索引读写、引用传参、
// struct 元素与嵌套 array<array<int>>，以及宿主侧 DevilArrayRef 按句柄读取。
// 所有实例一律经 C++ 分配器/统一实例堆管理（引用计数即时回收，为 tracing GC 打地基）。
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

public struct Vec3 { int x; int y; int z; }

public int vx(Vec3 v)                 { return v.x; }
public int sum(array<int> a)          // 引用传参：遍历求和
{
    int s = 0;
    for (int i = 0; i < a.length(); i = i + 1) { s = s + a[i]; }
    return s;
}
public array<int> make3(int a, int b, int c) { return array<int>{a, b, c}; }   // 返回容器（句柄）

public void main()
{
    // 1) 默认空构造 + push / length / 索引读写
    array<int> a;
    a.push(10);
    a.push(20);
    a.push(30);
    print("push/length : len = " + itos(a.length()));
    a[1] = 99;
    print("index rw    : a[1] = " + itos(a[1]));

    // 2) pop（转移末尾元素所有权）
    int last = a.pop();
    print("pop         : last = " + itos(last) + ", len = " + itos(a.length()));

    // 3) insert / remove
    a.insert(0, 5);
    a.remove(1);
    print("insert/rem  : a[0] = " + itos(a[0]) + ", len = " + itos(a.length()));

    // 4) resize（扩容补零）
    a.resize(5);
    print("resize      : len = " + itos(a.length()) + ", a[4] = " + itos(a[4]));

    // 5) 聚合构造
    array<int> agg = array<int>{1, 2, 3};
    print("aggregate   : sum = " + itos(sum(agg)));

    // 6) 定长零初始化构造
    array<int> sized = array<int>(3);
    print("sized zero  : len = " + itos(sized.length()) + ", sized[0] = " + itos(sized[0]));

    // 7) struct 元素（经函数读取内层字段）
    array<Vec3> vs;
    vs.push(Vec3(1, 2, 3));
    print("struct elem : vx(vs[0]) = " + itos(vx(vs[0])));

    // 8) 嵌套容器 array<array<int>>
    array<array<int>> nested;
    nested.push(array<int>{7, 8});
    print("nested      : nested[0][1] = " + itos(nested[0][1]));

    // 9) clear
    a.clear();
    print("clear       : len = " + itos(a.length()));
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

    // 局部容器在帧弹出时即时回收，main 返回后存活计数归零。
    std::cout << "live after main = " << ctx->GetStructLiveCount() << std::endl;

    // 宿主返回 array + DevilArrayRef 按句柄读取（managed 无宿主内存布局，不能按指针编组）。
    const hgl::devil::AstValue arr = ctx->Call("demo::make3", {4, 5, 6});
    const hgl::devil::DevilArrayRef ref(arr.ToContainerHandle(), &ctx->GetStructHeap());
    if(ref.IsValid())
    {
        const hgl::devil::ArrayData *data = ref.Data();
        std::cout << "host array  : make3(4,5,6).len = " << ref.Length()
                  << ", [1] = " << data->Get(1)->ToInt() << std::endl;
    }

    return 0;
}