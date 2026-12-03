// DevilBytecodeTests —— BytecodeBuilder 手工构码 + 反汇编冒烟。
// 脚本已迁出至 tests/ds/port/bytecode_module.ds（t02）。

#include <hgl/devil/DevilModule.h>
#include <hgl/devil/DevilBytecode.h>
#include "DevilTestKit.h"
#include "DevilBytecodeBuilder.h"
#include "DevilFunc.h"
#include <iostream>
#include <string>

#ifndef DEVIL_DS_DIR
#define DEVIL_DS_DIR "../tests/ds"
#endif

using namespace hgl::devil;

int main(int,char **)
{
    std::string script;
    if(!deviltest::ReadFileToString(deviltest::fs::path(DEVIL_DS_DIR)/"port"/"bytecode_module.ds",script))
    {
        std::cout<<"bytecode test: cannot load port/bytecode_module.ds"<<std::endl;
        return -1;
    }

    Module module;
    BytecodeModule bc_module;
    BytecodeBuilder builder(&module,&bc_module);

    if(!module.AddScript(script.c_str(),-1))
    {
        std::cout<<"bytecode test: AddScript failed"<<std::endl;
        return -1;
    }

    bc_module.SetHostModule(&module);

    const char *funcs[]={"main","looptest","add"};
    for(const char *name:funcs)
    {
        Func *func=module.GetScriptFunc(name);
        if(!func)
        {
            std::cout<<"bytecode test: missing func "<<name<<std::endl;
            return -1;
        }

        if(!builder.BuildAndAdd(func))
        {
            std::cout<<"bytecode test: build failed "<<builder.GetError()<<std::endl;
            return -1;
        }
    }

    const std::string disasm=DisassembleModule(bc_module);
    if(disasm.empty())
    {
        std::cout<<"bytecode test: empty disassembly"<<std::endl;
        return -1;
    }

    std::cout<<disasm;

    BytecodeVM vm(&bc_module);
    if(!vm.Execute("main",{}))
    {
        std::cout<<"bytecode test: execute failed "<<vm.GetError()<<std::endl;
        return -1;
    }

    std::cout<<"bytecode test: main returned "<<vm.GetLastResult().ToString()<<std::endl;

    return 0;
}
