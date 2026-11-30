// Module 的编译器侧成员（阶段11 拆库）：依赖 flex/bison 前端与 BytecodeBuilder，
// 归 devil_compiler；devil_vm 中的 DevilModule.cpp 不再引用任何前端/发射代码。
#include <hgl/devil/DevilModule.h>
#include "DevilFrontend.h"
#include "DevilBytecodeBuilder.h"
#include "DevilFunc.h"

namespace hgl
{
namespace devil
{
    bool Module::AddScript(const char *source,int source_length)
    {
        return ParseScript(this,source,source_length);
    }

    bool Module::BuildBytecode()
    {
        bytecode_module.SetHostModule(this);
        bytecode_module.Clear();

        BytecodeBuilder builder(this,&bytecode_module);
        for(const auto &kv:script_func)
        {
            if(!builder.BuildAndAdd(kv.second))
            {
                LogError("%s",("编译字节码失败: "+builder.GetError()).c_str());
                return false;
            }
        }

        return true;
    }
}//namespace devil
}//namespace hgl