// Devil struct 范例：演示结构体的声明/构造、引用语义、身份比较、嵌套句柄、
// 引用传参，以及宿主侧自动转换调用与 DevilStructRef 字段读取。
// 所有实例一律经 C++ 分配器/实例堆管理（引用计数即时回收，为 tracing GC 打地基）。
#include <iostream>
#include <memory>
#include <string>
#include <hgl/devil/DevilVM.h>
#include "DevilTestKit.h"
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
    const std::string script = deviltest::LoadDsFile("samples/struct.ds");
    if(script.empty())
    {
        std::cerr << "Load script failed." << std::endl;
        return 1;
    }

    hgl::devil::Compiler compiler;
    if(!compiler.AddSource(script.c_str()))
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