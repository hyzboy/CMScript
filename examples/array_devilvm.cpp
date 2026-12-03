// Devil array<T> 范例：演示动态数组的三种构造（默认空 / 定长零初始化 / 聚合）、
// push/pop/insert/remove/resize/clear/length 方法、索引读写、引用传参、
// struct 元素与嵌套 array<array<int>>，以及宿主侧 DevilArrayRef 按句柄读取。
// 所有实例一律经 C++ 分配器/统一实例堆管理（引用计数即时回收，为 tracing GC 打地基）。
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
    const std::string script = deviltest::LoadDsFile("samples/array.ds");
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