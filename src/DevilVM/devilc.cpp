// devilc —— DevilScript 命令行编译器（阶段11）：.ds 源文件 → .dbc（DBCM v6）字节码。
// 仅链接 devil_compiler（PUBLIC 依赖 devil_vm），不依赖示例框架。
// 用法: devilc [-o output.dbc] [-d] [-r] input.ds [input2.ds ...]
// 多个输入文件链接为同一程序（跨包 import）；缺省输出为首个输入改扩展名 .dbc。
// -d 反汇编：把每个函数体打印到 stdout（诊断跳转/补丁类问题）。
// -r 往返自检：Serialize → Verify → Deserialize → Verify，失败时打印 Verify 诊断。
#include <hgl/devil/DevilCompiler.h>
#include "DevilNumber.h"
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace
{
    void PrintUsage()
    {
        std::printf("usage: devilc [-o output.dbc] [-d] [-r] input.ds [input2.ds ...]\n");
    }

    std::string DefaultOutputPath(const std::string &input)
    {
        const size_t dot=input.find_last_of('.');
        const size_t sep=input.find_last_of("/\\");
        if(dot!=std::string::npos && (sep==std::string::npos || dot>sep))
            return input.substr(0,dot)+".dbc";
        return input+".dbc";
    }

    void PrintDiagnostics(const hgl::devil::Compiler &compiler)
    {
        for(const auto &d:compiler.GetDiagnostics())
        {
            const bool is_error=d.severity==hgl::devil::Diagnostic::Severity::Error;
            std::string line=is_error?"error: ":"warning: ";
            line+=d.message;
            if(!d.symbol.empty())
                line+=" ["+(d.package.empty()?d.symbol:d.package+"::"+d.symbol)+"]";
            if(d.loc.line>0)
                line+=" (line "+hgl::devil::NumberToString(d.loc.line)
                     +", col "+hgl::devil::NumberToString(d.loc.column)+")";
            std::fprintf(stderr,"%s\n",line.c_str());
            if(!d.loc.line_text.empty())
            {
                std::fprintf(stderr,"%s\n",d.loc.line_text.c_str());
                if(!d.loc.caret_line.empty())
                    std::fprintf(stderr,"%s\n",d.loc.caret_line.c_str());
            }
        }
    }
}//namespace

int main(int argc,char **argv)
{
    std::string output;
    std::vector<std::string> inputs;
    bool disasm=false;
    bool roundtrip=false;

    for(int i=1;i<argc;++i)
    {
        const std::string arg=argv[i];
        if(arg=="-o" && i+1<argc)
            output=argv[++i];
        else if(arg=="-d")
            disasm=true;
        else if(arg=="-r")
            roundtrip=true;
        else if(arg=="-h" || arg=="--help")
        {
            PrintUsage();
            return 0;
        }
        else if(!arg.empty() && arg[0]=='-')
        {
            std::fprintf(stderr,"devilc: unknown option '%s'\n",arg.c_str());
            PrintUsage();
            return 1;
        }
        else
            inputs.push_back(arg);
    }

    if(inputs.empty())
    {
        PrintUsage();
        return 1;
    }
    if(output.empty())
        output=DefaultOutputPath(inputs[0]);

    hgl::devil::Compiler compiler;
    for(const auto &path:inputs)
    {
        std::ifstream file(path,std::ios::binary);
        if(!file)
        {
            std::fprintf(stderr,"devilc: cannot open input '%s'\n",path.c_str());
            return 1;
        }
        const std::string src((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());
        if(!compiler.AddSource(src.data(),static_cast<int>(src.size()),path.c_str()))
        {
            std::fprintf(stderr,"devilc: parse failed: %s\n",path.c_str());
            PrintDiagnostics(compiler);
            return 1;
        }
    }

    hgl::devil::Program program;
    if(!compiler.BuildProgram(program))
    {
        std::fprintf(stderr,"devilc: build failed\n");
        PrintDiagnostics(compiler);
        return 1;
    }
    PrintDiagnostics(compiler);   // 成功时仅可能剩 warning

    if(disasm)
        std::printf("%s",hgl::devil::DisassembleModule(program.bytecode).c_str());

    if(roundtrip)
    {
        std::vector<uint8_t> rt;
        std::string rerr;
        if(!program.Serialize(rt))
            rerr="serialize failed";
        else
        {
            hgl::devil::Program p2;
            if(!p2.Deserialize(rt))
                rerr=p2.bytecode.GetLastError();
            else if(!p2.bytecode.Verify(rerr))
                rerr="re-verify failed: "+rerr;
        }
        if(!rerr.empty())
        {
            std::fprintf(stderr,"devilc: roundtrip failed: %s\n",rerr.c_str());
            return 2;
        }
        std::printf("devilc: roundtrip ok\n");
    }

    std::vector<uint8_t> bytes;
    if(!program.Serialize(bytes))
    {
        std::fprintf(stderr,"devilc: serialize failed\n");
        return 1;
    }

    std::ofstream out(output,std::ios::binary|std::ios::trunc);
    if(!out)
    {
        std::fprintf(stderr,"devilc: cannot open output '%s'\n",output.c_str());
        return 1;
    }
    out.write(reinterpret_cast<const char *>(bytes.data()),static_cast<std::streamsize>(bytes.size()));
    out.close();
    if(!out)
    {
        std::fprintf(stderr,"devilc: write failed: %s\n",output.c_str());
        return 1;
    }

    std::printf("devilc: wrote %s (%s bytes, %s functions)\n",
                output.c_str(),
                hgl::devil::NumberToString(bytes.size()).c_str(),
                hgl::devil::NumberToString(program.bytecode.GetFunctions().size()).c_str());
    return 0;
}