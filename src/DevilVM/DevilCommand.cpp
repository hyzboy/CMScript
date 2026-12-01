#include"DevilCommand.h"
#include <cstdint>
#include <cstring>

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
    //param_size_bytes 为参数区总字节数。Windows（MicrosoftCallX64.asm）：argv/argv_float 为同一
    //声明序共享数组，按位置装填 rcx/rdx/r8/r9 与 xmm0-3；Linux/Unix（GccCallX64.cpp）：argv 为
    //[6 整数槽][8 浮点槽][溢出(声明序)] 的 SysV 分类布局（≥112 字节），argv_float 不使用。
    extern "C" void *CallX64(void *func,int param_size_bytes,const void *argv, const void *argv_float);
    extern "C" uint64_t GetReturnedDouble();
    extern "C" uint32_t GetReturnedFloat();

    bool FuncMap::Call(const SystemFuncParam *call_param,const int param_size,void *return_result)
    {
        //X86-64位情况下，this放入参数的第一个，在解析代码时已经确定，所以无需再次处理。
        //CallX64 经 rax 返回 8 字节结果；必须按 result 的实际宽度写回调用方缓冲，
        //否则向 int/bool/float 等窄缓冲写入 8 字节会越界破坏调用方栈帧。
        void *r=CallX64(func,param_size,call_param,call_param);

        //浮点返回实际位于 xmm0；紧随 CallX64 取回，避免后续指令破坏 xmm0。
        const uint64_t fp_double=GetReturnedDouble();
        const uint32_t fp_float=GetReturnedFloat();

        switch(result)
        {
            case TokenType::Bool:
                //F17：x64 ABI 仅保证 AL 有效，RAX 高位未定义；只取低 8 位判定。
                *static_cast<bool *>(return_result)=(static_cast<uint8_t>(reinterpret_cast<uintptr_t>(r))!=0);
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

            case TokenType::Int64:
                *static_cast<int64_t *>(return_result)=static_cast<int64_t>(reinterpret_cast<intptr_t>(r));
                break;

            case TokenType::UInt64:
                *static_cast<uint64_t *>(return_result)=static_cast<uint64_t>(reinterpret_cast<uintptr_t>(r));
                break;

            case TokenType::Float:
                //xmm0 低 32 位即 float 位模式；仅写回 4 字节以避免越界。
                *static_cast<uint32_t *>(return_result)=fp_float;
                break;

            case TokenType::Double:
            {
                double d=0.0;
                std::memcpy(&d,&fp_double,sizeof(d));
                *static_cast<double *>(return_result)=d;
                break;
            }

            default:
                *static_cast<void **>(return_result)=r;
                break;
        }

        return(true);
    }
#endif//
}//namespace devil
}//namespace hgl
