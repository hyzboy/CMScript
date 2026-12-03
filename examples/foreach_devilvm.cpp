// Devil 范围 for（foreach）范例：演示 for(v:c) 与 for(k,v:c) 两种形态在
// array<T> / set<T> / map<K,V> 上的行为、插入序遍历（F2）、break/continue、
// 容器套容器、以及宿主侧用同一插入序链（First/Next）与脚本 foreach 对齐输出。
// 迭代期对容器的增删属未定义行为（引擎保证安全终止、不崩溃、不泄漏）。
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
    const std::string script = deviltest::LoadDsFile("samples/foreach.ds");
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
