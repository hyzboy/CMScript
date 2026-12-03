#include <iostream>
#include <memory>
#include <hgl/devil/DevilVM.h>
#include "DevilTestKit.h"

namespace
{
    int g_value = 0;

    void SetValue(int v)
    {
        g_value = v;

        std::cout<<"SetValue called with "<<v<<"."<<std::endl;
    }
}

int main()
{
    const std::string script = deviltest::LoadDsFile("samples/goto.ds");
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

    if(!vm.BindNative("demo::set", &SetValue))
    {
        std::cerr << "BindNative failed." << std::endl;
        return 1;
    }

    const std::unique_ptr<hgl::devil::Context> context(vm.CreateContext());

    if(!context->Start("demo::main"))
    {
        std::cerr << "Script execution failed." << std::endl;
        return 1;
    }

    if(g_value != 1)
    {
        std::cerr << "Goto test failed. Expected 1, got " << g_value << "." << std::endl;
        return 1;
    }

    std::cout << "Goto test passed." << std::endl;
    return 0;
}
