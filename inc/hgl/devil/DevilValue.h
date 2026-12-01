#pragma once

#include <cstdint>
#include <string>
#include <hgl/devil/DevilToken.h>

namespace hgl::devil
{
    struct AstValue
    {
        TokenType type=TokenType::Void;
        union
        {
            bool b;
            int32_t i;
            uint32_t u;
            int64_t i64;
            uint64_t u64;
            float f;
            double d;
        } data{0};
        std::string s;

        // 默认构造产生 Void（与 MakeVoid 一致）。
        AstValue()=default;

        // 隐式转换构造：允许 ctx->Call("pkg::fn",{1,2}) 这类原生字面量直接传参，
        // 也支持 AstValue v=5; 等写法。各类型精确匹配，避免歧义。
        AstValue(bool v)        {type=TokenType::Bool;   data.b=v;}
        AstValue(int32_t v)     {type=TokenType::Int;    data.i=v;}
        AstValue(uint32_t v)    {type=TokenType::UInt;   data.u=v;}
        AstValue(int64_t v)     {type=TokenType::Int64;  data.i64=v;}
        AstValue(uint64_t v)    {type=TokenType::UInt64; data.u64=v;}
        AstValue(float v)       {type=TokenType::Float;  data.f=v;}
        AstValue(double v)      {type=TokenType::Double; data.d=v;}
        AstValue(const char *v) {type=TokenType::String; s=v?v:"";}
        AstValue(const std::string &v){type=TokenType::String; s=v;}

        static AstValue MakeVoid();
        static AstValue MakeBool(bool v);
        static AstValue MakeInt(int32_t v);
        static AstValue MakeUInt(uint32_t v);
        static AstValue MakeInt64(int64_t v);
        static AstValue MakeUInt64(uint64_t v);
        static AstValue MakeFloat(float v);
        static AstValue MakeDouble(double v);
        static AstValue MakeString(std::string v);
        // S2：结构体实例句柄（slot index|generation 编码于 data.u64）；0 表示 null 结构体。
        // 句柄为普通值拷贝，不自动 retain；引用计数由 VM 在明确站点维护（见 DevilStruct.h）。
        static AstValue MakeStruct(uint64_t handle);
        // C2：容器实例句柄（array/map/set），编码同 struct（index|generation 于 data.u64）；0=null。
        // 句柄为普通值拷贝，不自动 retain；引用计数由 VM/容器在明确站点维护（见 DevilStruct.h）。
        static AstValue MakeArray(uint64_t handle);
        static AstValue MakeMap(uint64_t handle);
        static AstValue MakeSet(uint64_t handle);

        bool IsNumeric() const;
        bool ToBool() const;
        int32_t ToInt() const;
        uint32_t ToUInt() const;
        int64_t ToInt64() const;
        uint64_t ToUInt64() const;
        float ToFloat() const;
        double ToDouble() const;
        std::string ToString() const;
        uint64_t ToStructHandle() const;   // 仅 Struct 标签有意义
        bool IsNullStruct() const;         // Struct 标签且句柄为 0
        uint64_t ToContainerHandle() const;   // Array/Map/Set 标签有意义
        bool IsContainer() const;             // tag ∈ {Array,Map,Set}
        bool IsNullContainer() const;         // 容器标签且句柄为 0
    };
}


