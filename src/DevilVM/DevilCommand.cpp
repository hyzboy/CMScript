#include"DevilCommand.h"
#include <hgl/devil/DevilContext.h>
#include"DevilFunc.h"
#include <cstdint>

namespace hgl
{
namespace devil
{
#if HGL_CPU == HGL_CPU_X86_32
    void *CallCDeclFunction(void *,const void *,int);                                           ///<呼叫C函数
    void *CallThiscallFunction(void *,const void *,const void *,int);                           ///<呼叫C++函数

    bool FuncMap::Call(const SystemFuncParam *call_param,const int param_size,void *return_result)
    {
        if(base)        //有this指针
            *(void **)return_result=CallThiscallFunction(func,base,call_param,param_size);
        else
            *(void **)return_result=CallCDeclFunction(func,call_param,param_size);

        return(true);
    }
#elif HGL_CPU == HGL_CPU_X86_64
    extern "C" void *CallX64(void *func,int argc,const void *argv, const void *argv_float);

    bool FuncMap::Call(const SystemFuncParam *call_param,const int param_size,void *return_result)
    {
        //X86-64位情况下，this放入参数的第一个，在解析代码时已经确定，所以无需再次处理。
        //CallX64 经 rax 返回 8 字节结果；必须按 result 的实际宽度写回调用方缓冲，
        //否则向 int/bool/float 等窄缓冲写入 8 字节会越界破坏调用方栈帧。
        void *r=CallX64(func,param_size,call_param,call_param);

        switch(result)
        {
            case TokenType::Bool:
                *static_cast<bool *>(return_result)=(r!=nullptr);
                break;

            case TokenType::Int:
            case TokenType::Int8:
            case TokenType::Int16:
                *static_cast<int32_t *>(return_result)=static_cast<int32_t>(reinterpret_cast<intptr_t>(r));
                break;

            case TokenType::UInt:
            case TokenType::UInt8:
            case TokenType::UInt16:
                *static_cast<uint32_t *>(return_result)=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r));
                break;

            case TokenType::Float:
                //浮点返回实际位于 xmm0，此 thunk 仅经 rax 取回，故仅写回低 32 位以避免越界。
                *static_cast<uint32_t *>(return_result)=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r));
                break;

            default:
                *static_cast<void **>(return_result)=r;
                break;
        }

        return(true);
    }
#endif//
}//namespace devil
}//namespace hgl

//namespace hgl
//{
//  SystemFuncCallDynamic::SystemFuncCallDynamic(FuncMap *dfm)
//  {
//      func=dfm;
//
//      param_size=dfm->param.Count*sizeof(uint);
//      param=new uint[dfm->param.Count];
//  }
//
//  SystemFuncCallDynamic::~SystemFuncCallDynamic()
//  {
//      delete[] param;
//  }
//
//  bool SystemFuncCallDynamic::Run(Context *context)
//  {
//
//  }
//}//namespace hgl

#if 0
// Legacy command-based VM implementations removed in AST mode.
namespace hgl
{
namespace devil
{
    ScriptFuncCall::ScriptFuncCall(Module *dm,Func *df)
    {
        module=dm;
        func=df;
    }

    bool ScriptFuncCall::Run(Context *context)
    {
        context->ScriptFuncCall(func);

        return(true);
    }
}//namespace devil
}//namespace hgl

namespace hgl
{
namespace devil
{
    Goto::Goto(Module *dm,Func *df,const std::string &flag)
    {
        module=dm;

        func=df;

        name=flag;

        index=-1;
    }

    void Goto::UpdateGotoFlag()
    {
        {
            const auto it=func->goto_flag.find(name);
            if(it!=func->goto_flag.end())
                index=it->second;
        }

        if(index==-1)
            LogError("%s",
                     ("在函数<"+func->func_name+">没有找到跳转标识:"+name)
                         .c_str());
    }

    bool Goto::Run(Context *context)
    {
        #ifdef _DEBUG
            LogInfo("%s",
                    ("在函数<"+func->func_name+">中跳转:"+name)
                        .c_str());
        #endif//_DEBUG

        return context->Goto(func,index);
    }
}//namespace devil
}//namespace hgl

namespace hgl
{
namespace devil
{
    CompGoto::CompGoto(Module *dm,CompInterface *dci,Func *f)
    {
        module=dm;
        comp=dci;
        func=f;

        index=-1;
    }

    CompGoto::~CompGoto()
    {
        delete comp;
    }

    void CompGoto::UpdateGotoFlag()
    {
        {
            const auto it=func->goto_flag.find(else_flag);
            if(it!=func->goto_flag.end())
                index=it->second;
        }

        if(index==-1)
            LogError("%s",
                     ("在函数<"+func->func_name+">没有找到跳转标识:"+else_flag).c_str());
    }

    bool CompGoto::Run(Context *context)
    {
        if(comp->Comp())return(true);

        if(index==-1)
            return(false);

        return context->Goto(func,index);
    }
}//namespace devil
}//namespace hgl

namespace hgl
{
namespace devil
{
    Return::Return(Module *dm)
    {
        module=dm;
    }

    bool Return::Run(Context *context)
    {
        return context->Return();
    }
}//namespace devil
}//namespace hgl
#endif

