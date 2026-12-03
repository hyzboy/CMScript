#include <iostream>
#include <memory>
#include <string>
#include <hgl/devil/DevilVM.h>
#include "DevilTestKit.h"

namespace
{
    void PrintU16(const char *text)
    {
        if(!text)
        {
            std::cout << "(null)" << std::endl;
            return;
        }

        std::cout << text << std::endl;
    }
}

int main()
{
    const std::string script = deviltest::LoadDsFile("samples/hello.ds");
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

    if(!vm.BindNative("demo::print", &PrintU16))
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

    return 0;
}
