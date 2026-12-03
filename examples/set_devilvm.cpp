// Devil set<T> 范例：演示空构造 + add/has/remove/clear/length 方法、
// add 去重（返回是否新插入）、keys() 快照（array<T>，按插入序 F2），
// 以及宿主侧 DevilSetRef 按句柄读取与插入序枚举。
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
    const std::string script = deviltest::LoadDsFile("samples/set.ds");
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

    // 宿主返回 set + DevilSetRef 按句柄读取（managed 无宿主内存布局，不能按指针编组）。
    const hgl::devil::AstValue st = ctx->Call("demo::makeSet", {});
    const hgl::devil::DevilSetRef ref(st.ToContainerHandle(), &ctx->GetStructHeap());
    if(ref.IsValid())
    {
        const bool has20 = ref.Data()->Has(hgl::devil::DevilKey::FromValue(hgl::devil::AstValue::MakeInt(20)));
        std::cout << "host set    : makeSet.len = " << ref.Length()
                  << ", has20 = " << (has20 ? 1 : 0) << std::endl;
    }
    // F2：宿主侧按插入序枚举（游标为稳定条目下标，脚本 foreach 亦复用同一链）。
    if(ref.IsValid())
    {
        std::cout << "host order  :";
        for(const hgl::devil::HashData::Entry *e = ref.First(); e != nullptr; e = ref.Next(e))
            std::cout << " " << e->key.scalar.i64;
        std::cout << std::endl;
    }

    return 0;
}