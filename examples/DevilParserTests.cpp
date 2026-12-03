// DevilParserTests —— flex/bison 严格类C前端的语法验收测试。
// 用例脚本已迁出至 tests/ds/port/parser/*.ds（t02），每个文件头部用 // @ 指令声明期望：
//   @expect-return N   AddScript 必须接受，且字节码执行 main 返回 N；
//   @expect-parse      仅要求 AddScript 接受（不执行）；
//   @expect-reject     AddScript 必须拒绝（严格模式，无容忍）。
// MapProperty 引导串解析仍为 C++ 内联用例。失败时进程返回非零。

#include <hgl/devil/DevilModule.h>
#include <hgl/devil/DevilBytecode.h>
#include "DevilTestKit.h"
#include <iostream>
#include <string>

#ifndef DEVIL_DS_DIR
#define DEVIL_DS_DIR "../tests/ds"
#endif

using namespace hgl::devil;

namespace
{
    int g_pass=0;
    int g_fail=0;

    void PrintInt(int v)
    {
        std::cout<<"[script] int="<<v<<std::endl;
    }

    void Report(bool ok,const char *kind,const std::string &name,const std::string &detail="")
    {
        if(ok)
        {
            ++g_pass;
            std::cout<<"[PASS] "<<kind<<": "<<name<<std::endl;
        }
        else
        {
            ++g_fail;
            std::cout<<"[FAIL] "<<kind<<": "<<name;
            if(!detail.empty())
                std::cout<<" ("<<detail<<")";
            std::cout<<std::endl;
        }
    }

    // 运行单个 .ds 用例：指令 -> Module 管线（AddScript / BuildBytecode / Execute）
    void RunCaseFile(const deviltest::fs::path &file)
    {
        const std::string name=file.stem().string();

        std::string text;
        if(!deviltest::ReadFileToString(file,text))
        {
            Report(false,"case",name,"cannot read "+file.string());
            return;
        }

        deviltest::Directive d;
        std::string derr;
        if(!deviltest::ParseDirectives(text,d,derr))
        {
            Report(false,"case",name,"directive: "+derr);
            return;
        }

        Module module;
        module.MapFunc("print_int",&PrintInt);

        const bool parsed=module.AddScript(text.c_str(),-1);

        if(d.reject)
        {
            Report(!parsed,"reject",name,parsed?"AddScript accepted":"");
            return;
        }

        if(!parsed)
        {
            Report(false,"accept",name,"AddScript rejected");
            return;
        }

        if(d.parse_only||!d.wants_return)
        {
            Report(true,"accept",name);
            return;
        }

        if(!module.BuildBytecode())
        {
            Report(false,"accept",name,"BuildBytecode failed");
            return;
        }

        BytecodeVM vm(module.GetBytecodeModule());
        const std::vector<AstValue> args;
        if(!vm.Execute("main",args))
        {
            Report(false,"accept",name,"execute failed: "+vm.GetError());
            return;
        }

        const AstValue result=vm.GetLastResult();
        if(result.ToInt()!=static_cast<int>(d.expected))
        {
            Report(false,"accept",name,"main returned "+result.ToString()+
                ", expected "+std::to_string(d.expected));
            return;
        }

        Report(true,"accept",name);
    }
}

int main(int,char **)
{
    const deviltest::fs::path dir=deviltest::fs::path(DEVIL_DS_DIR)/"port"/"parser";
    const auto files=deviltest::CollectDs(dir,false);
    if(files.empty())
    {
        std::cout<<"parser tests: no .ds cases found under "<<dir.string()<<std::endl;
        return 1;
    }

    for(const auto &f:files)
        RunCaseFile(f);

    // ── MapProperty 引导串解析 ────────────────────────────────────────
    {
        Module module;
        int v=0;
        Report(module.MapProperty("int32 v",&v),  "accept","map_property_int32");
        Report(!module.MapProperty("long v",&v),  "reject","map_property_unknown_type");
        Report(!module.MapProperty("int",&v),     "reject","map_property_missing_name");
        Report(!module.MapProperty("int v",&v),   "reject","map_property_duplicate");
    }

    std::cout<<"parser tests: "<<g_pass<<" passed, "<<g_fail<<" failed"<<std::endl;
    return g_fail==0?0:1;
}
