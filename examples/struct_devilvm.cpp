// Devil struct 范例：演示结构体的声明/构造、引用语义、身份比较、嵌套句柄、
// 引用传参，以及宿主侧自动转换调用与 DevilStructRef 字段读取。
// 所有实例一律经 C++ 分配器/实例堆管理（引用计数即时回收，为 tracing GC 打地基）。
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
public struct Body { Vec3 pos; int id; }

public int  sum(Vec3 v)              { return v.x + v.y + v.z; }
public void shift(Vec3 v, int dx)    { v.x = v.x + dx; }          // 引用语义：修改反映到调用方
public Vec3 make(int x, int y, int z){ return Vec3(x, y, z); }    // 返回 struct（句柄）
public int  inner_id(Body b)         { return b.id; }
public int  add(int a, int b)        { return a + b; }

public void main()
{
    // 1) 三种构造形式 + 引用语义：句柄拷贝共享同一实例
    Vec3 a = Vec3(1, 2, 3);      // 位置构造
    Vec3 b = a;                  // 引用拷贝（别名）
    Vec3 c = Vec3(1, 2, 3);      // 同值的不同实例
    b.x = 9;                     // 经别名修改，反映到 a
    print("reference   : a.x = " + itos(a.x));

    // 2) 句柄身份比较（非逐字段值比较）
    if (a == b) { print("identity    : a == b  (alias)"); }
    if (a != c) { print("identity    : a != c  (equal values, distinct instance)"); }

    // 3) 零初始化
    Vec3 z;
    print("zero-init   : z.y = " + itos(z.y));

    // 4) 聚合构造 + 部分初始化补零
    Vec3 p = Vec3{4, 5};
    print("aggregate   : p.z = " + itos(p.z) + ", sum(p) = " + itos(sum(p)));

    // 5) 引用传参：函数内修改反映到调用方
    shift(a, 1);
    print("by-ref arg  : a.x = " + itos(a.x));

    // 6) 嵌套 struct：字段为句柄；经函数传参读取内层（嵌套成员赋值 o.inner.a 不支持）
    Body body = Body(make(1, 2, 3), 7);
    print("nested      : sum(body.pos) = " + itos(sum(body.pos))
          + ", id = " + itos(inner_id(body)));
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

    // 宿主可设槽位上限（沙箱地基）；不注入分配器时用内置 CRT。
    ctx->SetStructCapSlots(1024);

    if(!ctx->Start("demo::main"))
    {
        std::cerr << "Script execution failed." << std::endl;
        return 1;
    }

    // 局部实例在帧弹出时即时回收，main 返回后存活计数归零。
    std::cout << "live after main = " << ctx->GetStructLiveCount() << std::endl;

    // 7) 自动转换调用：实参 {1, 2} 自动转为 AstValue，无需手写 MakeInt。
    const hgl::devil::AstValue sum_r = ctx->Call("demo::add", {1, 2});
    std::cout << "host call   : add(1, 2) = " << sum_r.ToInt() << std::endl;

    // 8) 返回 struct + 宿主 DevilStructRef 按句柄读字段（managed 无宿主内存布局，不能按指针编组）。
    const hgl::devil::AstValue v = ctx->Call("demo::make", {1, 2, 3});
    const hgl::devil::DevilStructRef ref(v.ToStructHandle(), &ctx->GetStructHeap());
    if(ref.IsValid())
    {
        const hgl::devil::AstValue *fields = ref.Fields();
        std::cout << "host struct : make(1, 2, 3).y = " << fields[1].ToInt() << std::endl;
    }

    return 0;
}