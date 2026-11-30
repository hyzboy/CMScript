// DevilVMOnlyLoad —— 阶段11 拆库证明：本目标只链接 devil_vm（不链接 CMScript/devil_compiler），
// 加载 devilc 产出的 .dbc（BytecodeModule::Deserialize + BytecodeVM）并运行 demo::main。
// 样例脚本: package demo; public int main(){ return 7; }  → 期望输出 main returned 7。
#include <hgl/devil/DevilBytecode.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

int main(int argc,char **argv)
{
    if(argc<2)
    {
        std::printf("usage: DevilVMOnlyLoad <file.dbc>\n");
        return 1;
    }

    std::ifstream file(argv[1],std::ios::binary);
    if(!file)
    {
        std::printf("DevilVMOnlyLoad: cannot open '%s'\n",argv[1]);
        return 1;
    }
    const std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());

    hgl::devil::BytecodeModule module;
    if(!module.Deserialize(bytes))
    {
        std::printf("DevilVMOnlyLoad: deserialize failed\n");
        return 1;
    }

    std::string error;
    if(!module.Verify(error))
    {
        std::printf("DevilVMOnlyLoad: verify failed: %s\n",error.c_str());
        return 1;
    }

    hgl::devil::BytecodeVM vm(&module);
    if(!vm.Execute("demo::main",{}))
    {
        std::printf("DevilVMOnlyLoad: execute failed: %s\n",vm.GetError().c_str());
        return 1;
    }

    const int result=vm.GetLastResult().ToInt();
    std::printf("DevilVMOnlyLoad: main returned %d\n",result);
    return result==7?0:1;
}