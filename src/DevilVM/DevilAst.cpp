#include "DevilAst.h"
#include "DevilNumber.h"
#include <hgl/devil/DevilValue.h>
#include <cmath>

namespace hgl::devil
{
    AstValue AstValue::MakeVoid(){return AstValue{};}
    AstValue AstValue::MakeBool(bool v){AstValue r; r.type=TokenType::Bool; r.data.b=v; return r;}
    AstValue AstValue::MakeInt(int32_t v){AstValue r; r.type=TokenType::Int; r.data.i=v; return r;}
    AstValue AstValue::MakeUInt(uint32_t v){AstValue r; r.type=TokenType::UInt; r.data.u=v; return r;}
    AstValue AstValue::MakeInt64(int64_t v){AstValue r; r.type=TokenType::Int64; r.data.i64=v; return r;}
    AstValue AstValue::MakeUInt64(uint64_t v){AstValue r; r.type=TokenType::UInt64; r.data.u64=v; return r;}
    AstValue AstValue::MakeFloat(float v){AstValue r; r.type=TokenType::Float; r.data.f=v; return r;}
    AstValue AstValue::MakeDouble(double v){AstValue r; r.type=TokenType::Double; r.data.d=v; return r;}
    AstValue AstValue::MakeString(std::string v){AstValue r; r.type=TokenType::String; r.s=std::move(v); return r;}
    AstValue AstValue::MakeStruct(uint64_t handle){AstValue r; r.type=TokenType::Struct; r.data.u64=handle; return r;}
    AstValue AstValue::MakeArray(uint64_t handle){AstValue r; r.type=TokenType::Array; r.data.u64=handle; return r;}
    AstValue AstValue::MakeMap(uint64_t handle){AstValue r; r.type=TokenType::Map; r.data.u64=handle; return r;}
    AstValue AstValue::MakeSet(uint64_t handle){AstValue r; r.type=TokenType::Set; r.data.u64=handle; return r;}

    bool AstValue::IsNumeric() const
    {
        return type==TokenType::Bool || type==TokenType::Int || type==TokenType::UInt || type==TokenType::Float
            || type==TokenType::Double || type==TokenType::Int8 || type==TokenType::Int16
            || type==TokenType::UInt8 || type==TokenType::UInt16
            || type==TokenType::Int64 || type==TokenType::UInt64;
    }

    bool AstValue::ToBool() const
    {
        if(type==TokenType::Bool)
            return data.b;
        if(type==TokenType::Int || type==TokenType::Int8 || type==TokenType::Int16)
            return data.i!=0;
        if(type==TokenType::UInt || type==TokenType::UInt8 || type==TokenType::UInt16)
            return data.u!=0u;
        if(type==TokenType::Int64)
            return data.i64!=0;
        if(type==TokenType::UInt64)
            return data.u64!=0u;
        if(type==TokenType::Float)
            return std::fabs(data.f)>0.000001f;
        if(type==TokenType::Double)
            return std::fabs(data.d)>0.0000001;
        return false;
    }

    int32_t AstValue::ToInt() const
    {
        if(type==TokenType::Bool)
            return data.b?1:0;
        if(type==TokenType::Int || type==TokenType::Int8 || type==TokenType::Int16)
            return data.i;
        if(type==TokenType::UInt || type==TokenType::UInt8 || type==TokenType::UInt16)
            return static_cast<int32_t>(data.u);
        if(type==TokenType::Int64)
            return static_cast<int32_t>(data.i64);
        if(type==TokenType::UInt64)
            return static_cast<int32_t>(data.u64);
        if(type==TokenType::Float)
            return static_cast<int32_t>(data.f);
        if(type==TokenType::Double)
            return static_cast<int32_t>(data.d);
        return 0;
    }

    uint32_t AstValue::ToUInt() const
    {
        if(type==TokenType::Bool)
            return data.b?1u:0u;
        if(type==TokenType::Int || type==TokenType::Int8 || type==TokenType::Int16)
            return static_cast<uint32_t>(data.i);
        if(type==TokenType::UInt || type==TokenType::UInt8 || type==TokenType::UInt16)
            return data.u;
        if(type==TokenType::Int64)
            return static_cast<uint32_t>(data.i64);
        if(type==TokenType::UInt64)
            return static_cast<uint32_t>(data.u64);
        if(type==TokenType::Float)
            return static_cast<uint32_t>(data.f);
        if(type==TokenType::Double)
            return static_cast<uint32_t>(data.d);
        return 0u;
    }

    int64_t AstValue::ToInt64() const
    {
        if(type==TokenType::Bool)
            return data.b?1:0;
        if(type==TokenType::Int || type==TokenType::Int8 || type==TokenType::Int16)
            return static_cast<int64_t>(data.i);
        if(type==TokenType::UInt || type==TokenType::UInt8 || type==TokenType::UInt16)
            return static_cast<int64_t>(data.u);
        if(type==TokenType::Int64)
            return data.i64;
        if(type==TokenType::UInt64)
            return static_cast<int64_t>(data.u64);
        if(type==TokenType::Float)
            return static_cast<int64_t>(data.f);
        if(type==TokenType::Double)
            return static_cast<int64_t>(data.d);
        return 0;
    }

    uint64_t AstValue::ToUInt64() const
    {
        if(type==TokenType::Bool)
            return data.b?1u:0u;
        if(type==TokenType::Int || type==TokenType::Int8 || type==TokenType::Int16)
            return static_cast<uint64_t>(data.i);
        if(type==TokenType::UInt || type==TokenType::UInt8 || type==TokenType::UInt16)
            return static_cast<uint64_t>(data.u);
        if(type==TokenType::Int64)
            return static_cast<uint64_t>(data.i64);
        if(type==TokenType::UInt64)
            return data.u64;
        if(type==TokenType::Float)
            return static_cast<uint64_t>(data.f);
        if(type==TokenType::Double)
            return static_cast<uint64_t>(data.d);
        return 0u;
    }

    float AstValue::ToFloat() const
    {
        if(type==TokenType::Bool)
            return data.b?1.0f:0.0f;
        if(type==TokenType::Int || type==TokenType::Int8 || type==TokenType::Int16)
            return static_cast<float>(data.i);
        if(type==TokenType::UInt || type==TokenType::UInt8 || type==TokenType::UInt16)
            return static_cast<float>(data.u);
        if(type==TokenType::Int64)
            return static_cast<float>(data.i64);
        if(type==TokenType::UInt64)
            return static_cast<float>(data.u64);
        if(type==TokenType::Float)
            return data.f;
        if(type==TokenType::Double)
            return static_cast<float>(data.d);
        return 0.0f;
    }

    double AstValue::ToDouble() const
    {
        if(type==TokenType::Bool)
            return data.b?1.0:0.0;
        if(type==TokenType::Int || type==TokenType::Int8 || type==TokenType::Int16)
            return static_cast<double>(data.i);
        if(type==TokenType::UInt || type==TokenType::UInt8 || type==TokenType::UInt16)
            return static_cast<double>(data.u);
        if(type==TokenType::Int64)
            return static_cast<double>(data.i64);
        if(type==TokenType::UInt64)
            return static_cast<double>(data.u64);
        if(type==TokenType::Float)
            return static_cast<double>(data.f);
        if(type==TokenType::Double)
            return data.d;
        return 0.0;
    }

    std::string AstValue::ToString() const
    {
        if(type==TokenType::String)
            return s;
        if(type==TokenType::Bool)
            return data.b?"true":"false";
        if(type==TokenType::Int || type==TokenType::Int8 || type==TokenType::Int16)
            return NumberToString(data.i);
        if(type==TokenType::UInt || type==TokenType::UInt8 || type==TokenType::UInt16)
            return NumberToString(data.u);
        if(type==TokenType::Int64)
            return NumberToString(data.i64);
        if(type==TokenType::UInt64)
            return NumberToString(data.u64);
        if(type==TokenType::Float)
            return NumberToString(data.f);
        if(type==TokenType::Double)
            return NumberToString(data.d);
        return std::string();
    }

    uint64_t AstValue::ToStructHandle() const
    {
        return data.u64;
    }

    bool AstValue::IsNullStruct() const
    {
        return type==TokenType::Struct && data.u64==0;
    }

    uint64_t AstValue::ToContainerHandle() const
    {
        return data.u64;
    }

    bool AstValue::IsContainer() const
    {
        return type==TokenType::Array || type==TokenType::Map || type==TokenType::Set;
    }

    bool AstValue::IsNullContainer() const
    {
        return IsContainer() && data.u64==0;
    }
}
