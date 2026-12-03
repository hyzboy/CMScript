// DevilSyntaxTests —— AST 求值器（VM/Context）路径的整篇脚本冒烟。
// 脚本已迁出至 tests/ds/port/syntax_full.ds（t02）。

#include <hgl/devil/DevilVM.h>
#include "DevilTestKit.h"
#include <iostream>
#include <memory>
#include <string>

#ifndef DEVIL_DS_DIR
#define DEVIL_DS_DIR "../tests/ds"
#endif

using namespace hgl::devil;

namespace
{
    void PrintInt(int v)
    {
        std::cout<<"[script] int="<<v<<std::endl;
    }
}

int main(int,char **)
{
    std::string script;
    if(!deviltest::ReadFileToString(deviltest::fs::path(DEVIL_DS_DIR)/"port"/"syntax_full.ds",script))
    {
        std::cout<<"syntax test: cannot load port/syntax_full.ds"<<std::endl;
        return -1;
    }

    Compiler compiler;
    if(!compiler.AddSource(script.c_str(),-1))
    {
        std::cout<<"syntax test: AddSource failed"<<std::endl;
        return -1;
    }

    Program program;
    if(!compiler.BuildProgram(program))
    {
        std::cout<<"syntax test: BuildProgram failed"<<std::endl;
        return -1;
    }

    VM vm;
    if(!vm.Load(program))
    {
        std::cout<<"syntax test: VM.Load failed"<<std::endl;
        return -1;
    }

    if(!vm.BindNative("demo::print_int",&PrintInt))
    {
        std::cout<<"syntax test: BindNative failed"<<std::endl;
        return -1;
    }

    const std::unique_ptr<Context> ctx(vm.CreateContext());
    const AstValue result=ctx->Call("demo::main");
    std::cout<<"syntax test: main returned "<<result.ToString()<<std::endl;
    return 0;
}
