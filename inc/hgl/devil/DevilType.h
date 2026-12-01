#pragma once

#include <cstdint>
#include <hgl/devil/DevilToken.h>

namespace hgl::devil
{
    /**
     * 类型引用。
     *  - 标量类型：kind 为对应 TokenType，struct_id=-1。
     *  - struct 类型：kind=TokenType::Struct，struct_id 为模块 struct 注册表下标。
     *
     * 提供自 TokenType 的隐式构造，使既有标量赋值/比较代码（result_type=TokenType::Int、
     * type==TokenType::Float、param_types.push_back(TokenType::UInt) 等）零改动继续工作。
     * 注意：TokenType 序号被 DBCM 以 int32 序列化，新增类型一律追加于枚举末尾。
     */
    struct TypeRef
    {
        TokenType kind=TokenType::Void;
        int32_t struct_id=-1;

        TypeRef()=default;
        TypeRef(TokenType t):kind(t){}
        TypeRef(TokenType t,int32_t sid):kind(t),struct_id(sid){}

        bool IsStruct()const{return kind==TokenType::Struct;}

        bool operator==(const TypeRef &o)const{return kind==o.kind&&struct_id==o.struct_id;}
        bool operator!=(const TypeRef &o)const{return !(*this==o);}
    };
}//namespace hgl::devil