// Devil map<K,V> 范例：演示空构造 + set/get/has/remove/clear/length 方法、
// 下标读写 m[k]/m[k]=v、get(k,default) 缺省回退、keys() 快照（array<K>，按插入序 F2）、
// 批量字面量 map<K,V> m={{k,v},…}、struct 值，以及宿主侧 DevilMapRef 按句柄读取与插入序枚举。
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
    const std::string script = deviltest::LoadDsFile("samples/map.ds");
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

    // 宿主返回 map + DevilMapRef 按句柄读取（managed 无宿主内存布局，不能按指针编组）。
    const hgl::devil::AstValue mp = ctx->Call("demo::makeScores", {});
    const hgl::devil::DevilMapRef ref(mp.ToContainerHandle(), &ctx->GetStructHeap());
    if(ref.IsValid())
    {
        hgl::devil::AstValue out;
        const bool found = ref.Data()->Get(hgl::devil::DevilKey::FromValue(hgl::devil::AstValue::MakeString("b")), out);
        std::cout << "host map    : makeScores.len = " << ref.Length()
                  << ", [b] = " << (found ? out.ToInt() : -1) << std::endl;
    }
    // F2：宿主侧按插入序枚举（First/Next 游标；遍历期间不得改写容器，游标即条目下标）。
    if(ref.IsValid())
    {
        std::cout << "host order  :";
        for(const hgl::devil::HashData::Entry *e = ref.First(); e != nullptr; e = ref.Next(e))
            std::cout << " " << e->key.s << "=" << e->value.ToInt();
        std::cout << std::endl;
    }

    return 0;
}