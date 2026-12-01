#include <iostream>
#include <memory>
#include <hgl/devil/DevilVM.h>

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
    const char *script =
        "package demo;"
        "public native void set(int v);"
        "public void main(){"
        " goto L2;"
        " L1: set(1); goto END;"
        " L2: set(2); goto L1;"
        " END:;"
        " }";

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
