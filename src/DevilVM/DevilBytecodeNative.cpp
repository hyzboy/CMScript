#include <hgl/devil/DevilBytecode.h>
#include <hgl/devil/DevilModule.h>
#include "DevilCommand.h"
#include <algorithm>
#include <cstring>

#include <hgl/platform/Platform.h>

namespace hgl::devil
{
    namespace
    {
        bool SetParamFromValue(SystemFuncParam &out_param,TokenType expected,const AstValue &value,std::vector<std::string> &string_list,StructHeap *heap,int32_t struct_id)
        {
            switch(expected)
            {
                case TokenType::Bool:
                    out_param.c=static_cast<char>(value.ToBool());
                    return true;
                case TokenType::Int:
                case TokenType::Int8:
                case TokenType::Int16:
                    out_param.i=value.ToInt();
                    return true;
                case TokenType::UInt:
                case TokenType::UInt8:
                case TokenType::UInt16:
                    out_param.u=value.ToUInt();
                    return true;
                case TokenType::Int64:
                    out_param.si64=value.ToInt64();
                    return true;
                case TokenType::UInt64:
                    out_param.ui64=value.ToUInt64();
                    return true;
                case TokenType::Float:
                    out_param.f=value.ToFloat();
                    return true;
                case TokenType::Double:
                    out_param.d=value.ToDouble();
                    return true;
                case TokenType::String:
                {
                    std::string str=value.ToString();
                    string_list.push_back(str);
                    out_param.str=const_cast<char *>(string_list.back().c_str());
                    return true;
                }
                case TokenType::Struct:
                {
                    // S5：仅 Native 槽可按真实指针传给宿主；Managed 槽无宿主布局，拒绝（宿主改用句柄访问器）。
                    if(!heap || value.type!=TokenType::Struct || value.IsNullStruct())
                        return false;
                    StructHeap::Slot *slot=heap->Resolve(value.ToStructHandle());
                    if(!slot || slot->kind!=StructHeap::SlotKind::Native)
                        return false;
                    if(struct_id>=0 && static_cast<int32_t>(slot->type_id)!=struct_id)
                        return false;
                    out_param.void_pointer=slot->native_ptr;
                    return true;
                }
                default:
                    return false;
            }
        }
    }

    bool CallNativeFunc(FuncMap *map,const std::vector<AstValue> &args,std::vector<std::string> &string_list,AstValue &out_value,const NativeCallContext *ctx)
    {
        const size_t param_count=map->param.size();
        if(args.size()!=param_count)
            return false;

        const size_t has_base=map->base?1u:0u;
        const size_t total_count=param_count+has_base;
        //X9：CallX64 汇编无条件读取 4 个参数槽（32 字节），不足 4 个也按 4 个分配并补零，
        //避免 1–3 参数 native 的堆越界读；param_size 仍按实际参数字节数传递。
        std::vector<SystemFuncParam> params(std::max<size_t>(4,total_count));

        //H4：string_list 为 vector，扩容会移动早期元素，SSO 短串缓冲区随之失效。
        //打包前一次性预留全部字符串容量，杜绝循环内扩容导致的悬垂指针。
        string_list.reserve(string_list.size()+param_count);

        size_t offset=0;
        if(map->base)
        {
            params[0].void_pointer=map->base;
            offset=1;
        }

        for(size_t i=0;i<param_count;++i)
        {
            int32_t sid=-1;
            if(ctx && ctx->param_types && i<ctx->param_types->size() && (*ctx->param_types)[i].IsStruct())
                sid=(*ctx->param_types)[i].struct_id;
            if(!SetParamFromValue(params[i+offset],map->param[i],args[i],string_list,ctx?ctx->heap:nullptr,sid))
                return false;
        }

        const SystemFuncParam *call_args=params.data();
        int param_size=static_cast<int>(total_count*sizeof(SystemFuncParam));

#if !defined(_WIN32) && HGL_CPU == HGL_CPU_X86_64
        //SysV AMD64（Linux/Unix x64）：整数/浮点寄存器按种类独立分配，与 Windows 按位置分配不同。
        //把声明序共享数组重排为 GccCallX64 约定布局：[6 整数槽][8 浮点槽][溢出(声明序)]，不足补零。
        //溢出判定：整数类第 7 个起 / 浮点类第 9 个起走栈；按声明序扫描保证栈参顺序正确。
        //Windows（MicrosoftCallX64.asm）保持声明序共享数组，不做此重排。
        std::vector<uint64_t> sysv(14,0);
        size_t int_n=0,float_n=0;
        for(size_t i=0;i<total_count;++i)
        {
            const bool is_base=(map->base && i==0);
            const TokenType t=is_base?TokenType::UInt64:map->param[i-(map->base?1u:0u)];
            uint64_t bits=0;
            bool is_float=false;
            if(t==TokenType::Float)
            {
                const float f=params[i].f;
                uint32_t u=0;
                std::memcpy(&u,&f,sizeof(u));
                bits=u;
                is_float=true;
            }
            else if(t==TokenType::Double)
            {
                const double d=params[i].d;
                std::memcpy(&bits,&d,sizeof(bits));
                is_float=true;
            }
            else
            {
                std::memcpy(&bits,&params[i],sizeof(bits));
            }
            if(is_float)
            {
                if(float_n<8)
                    sysv[6+float_n]=bits;
                else
                    sysv.push_back(bits);
                ++float_n;
            }
            else
            {
                if(int_n<6)
                    sysv[int_n]=bits;
                else
                    sysv.push_back(bits);
                ++int_n;
            }
        }
        call_args=reinterpret_cast<const SystemFuncParam *>(sysv.data());
        param_size=static_cast<int>(sysv.size()*sizeof(uint64_t));
#endif

        if(map->result==TokenType::Void)
        {
            void *ret=nullptr;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeVoid();
            return true;
        }

        if(map->result==TokenType::Bool)
        {
            bool ret=false;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeBool(ret);
            return true;
        }

        if(map->result==TokenType::Int || map->result==TokenType::Int8 || map->result==TokenType::Int16)
        {
            int ret=0;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeInt(ret);
            return true;
        }

        if(map->result==TokenType::UInt || map->result==TokenType::UInt8 || map->result==TokenType::UInt16)
        {
            uint ret=0;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeUInt(ret);
            return true;
        }

        if(map->result==TokenType::Int64)
        {
            int64 ret=0;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeInt64(ret);
            return true;
        }

        if(map->result==TokenType::UInt64)
        {
            uint64 ret=0;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeUInt64(ret);
            return true;
        }

        if(map->result==TokenType::Float)
        {
            float ret=0.0f;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeFloat(ret);
            return true;
        }

        if(map->result==TokenType::Double)
        {
            double ret=0.0;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeDouble(ret);
            return true;
        }

        if(map->result==TokenType::String)
        {
            char *ret=nullptr;
            map->Call(call_args,param_size,&ret);
            out_value=AstValue::MakeString(ret?ret:"");
            return true;
        }

        if(map->result==TokenType::Struct)
        {
            // S5：宿主返回 native 指针 → WrapNative 入堆（refcount=1，所有权随 out_value 转移给 VM）。
            void *ret=nullptr;
            map->Call(call_args,param_size,&ret);
            if(!ctx || !ctx->heap || ctx->result_struct_id<0)
            {
                // A8：入堆失败时按宿主 deleter 释放 ret，否则每次失败都泄漏一块宿主内存；
                //     未注册 deleter 的场景无法由 VM 释放，属宿主契约缺口（文档已注明）。
                if(ret&&ctx&&ctx->result_deleter)ctx->result_deleter(ret);
                return false;
            }
            if(!ret)
            {
                out_value=AstValue::MakeStruct(0);   // null 结构体
                return true;
            }
            uint64_t h=ctx->heap->WrapNative(ctx->result_struct_id,ret,ctx->result_deleter);
            if(h==0)
            {
                if(ctx->result_deleter)ctx->result_deleter(ret);   // A8：WrapNative OOM 同样释放
                return false;
            }
            out_value=AstValue::MakeStruct(h);
            return true;
        }

        return false;
    }
}
