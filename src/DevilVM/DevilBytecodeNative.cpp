#include <hgl/devil/DevilBytecode.h>
#include <hgl/devil/DevilModule.h>
#include "DevilCommand.h"
#include <algorithm>

namespace hgl::devil
{
    namespace
    {
        bool SetParamFromValue(SystemFuncParam &out_param,TokenType expected,const AstValue &value,std::vector<std::string> &string_list)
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
                default:
                    return false;
            }
        }
    }

    bool CallNativeFunc(FuncMap *map,const std::vector<AstValue> &args,std::vector<std::string> &string_list,AstValue &out_value)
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
            if(!SetParamFromValue(params[i+offset],map->param[i],args[i],string_list))
                return false;
        }

        const int param_size=static_cast<int>(total_count*sizeof(SystemFuncParam));

        if(map->result==TokenType::Void)
        {
            void *ret=nullptr;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeVoid();
            return true;
        }

        if(map->result==TokenType::Bool)
        {
            bool ret=false;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeBool(ret);
            return true;
        }

        if(map->result==TokenType::Int || map->result==TokenType::Int8 || map->result==TokenType::Int16)
        {
            int ret=0;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeInt(ret);
            return true;
        }

        if(map->result==TokenType::UInt || map->result==TokenType::UInt8 || map->result==TokenType::UInt16)
        {
            uint ret=0;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeUInt(ret);
            return true;
        }

        if(map->result==TokenType::Int64)
        {
            int64 ret=0;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeInt64(ret);
            return true;
        }

        if(map->result==TokenType::UInt64)
        {
            uint64 ret=0;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeUInt64(ret);
            return true;
        }

        if(map->result==TokenType::Float)
        {
            float ret=0.0f;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeFloat(ret);
            return true;
        }

        if(map->result==TokenType::Double)
        {
            double ret=0.0;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeDouble(ret);
            return true;
        }

        if(map->result==TokenType::String)
        {
            char *ret=nullptr;
            map->Call(params.data(),param_size,&ret);
            out_value=AstValue::MakeString(ret?ret:"");
            return true;
        }

        return false;
    }
}
