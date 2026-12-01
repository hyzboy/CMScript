#pragma once

//fast 路径白名单单源（维护隐患修复）：ComputeFastInt/ComputeFastFloat 曾在
//DevilBytecodeBuilder.cpp 与 DevilBytecodeSerialize.cpp 逐字重复，H2 即两份漂移的后果。
//现提取为 header-only inline，编译器（builder）与 VM（serialize）同源共用。

#include <hgl/devil/DevilBytecode.h>

namespace hgl::devil
{
    //注意：Div 系不在 fastint 白名单内——'/' 与 AST 对齐产生 float，须走通用路径。
    inline bool ComputeFastInt(BytecodeFunction &func)
    {
        // S4：struct 签名函数禁走 fast 路径（句柄需通用路径引用计数维护）。
        if(func.struct_signature)
            return false;
        func.const_ints.clear();

        for(const AstValue &value:func.constants)
        {
            if(value.type!=TokenType::Bool && value.type!=TokenType::Int
                && value.type!=TokenType::Int8 && value.type!=TokenType::Int16)
            {
                return false;
            }
            func.const_ints.push_back(value.ToInt());
        }

        for(const Instruction &ins:func.code)
        {
            switch(ins.op)
            {
                case OpCode::Nop:
                case OpCode::PushConst:
                case OpCode::Pop:
                case OpCode::LoadLocal:
                case OpCode::StoreLocal:
                case OpCode::AddLocalConst:
                case OpCode::SubLocalConst:
                case OpCode::MulLocalConst:
                case OpCode::ModLocalConst:
                case OpCode::BitAndLocalConst:
                case OpCode::BitOrLocalConst:
                case OpCode::BitXorLocalConst:
                case OpCode::ShlLocalConst:
                case OpCode::ShrLocalConst:
                case OpCode::AddLocalLocal:
                case OpCode::SubLocalLocal:
                case OpCode::MulLocalLocal:
                case OpCode::ModLocalLocal:
                case OpCode::BitAndLocalLocal:
                case OpCode::BitOrLocalLocal:
                case OpCode::BitXorLocalLocal:
                case OpCode::ShlLocalLocal:
                case OpCode::ShrLocalLocal:
                case OpCode::JumpIfLocalGeConst:
                case OpCode::JumpIfLocalGtConst:
                case OpCode::JumpIfLocalLeConst:
                case OpCode::JumpIfLocalLtConst:
                case OpCode::JumpIfLocalEqConst:
                case OpCode::JumpIfLocalNeConst:
                case OpCode::JumpIfLocalGeLocal:
                case OpCode::JumpIfLocalGtLocal:
                case OpCode::JumpIfLocalLeLocal:
                case OpCode::JumpIfLocalLtLocal:
                case OpCode::JumpIfLocalEqLocal:
                case OpCode::JumpIfLocalNeLocal:
                case OpCode::Add:
                case OpCode::Sub:
                case OpCode::Mul:
                case OpCode::Mod:
                case OpCode::Neg:
                case OpCode::Not:
                case OpCode::BitNot:
                case OpCode::BitAnd:
                case OpCode::BitOr:
                case OpCode::BitXor:
                case OpCode::Shl:
                case OpCode::Shr:
                case OpCode::Eq:
                case OpCode::Ne:
                case OpCode::Lt:
                case OpCode::Le:
                case OpCode::Gt:
                case OpCode::Ge:
                case OpCode::And:
                case OpCode::Or:
                case OpCode::Jump:
                case OpCode::JumpIfFalse:
                case OpCode::Ret:
                    break;
                case OpCode::Cast:
                {
                    const TokenType target=static_cast<TokenType>(ins.a);
                    if(target!=TokenType::Bool && target!=TokenType::Int
                        && target!=TokenType::Int8 && target!=TokenType::Int16)
                        return false;
                    break;
                }
                default:
                    return false;
            }
        }

        return true;
    }

    //注意：Mod 系不在 fastfloat 白名单内——'%' 与 AST 对齐一律按 int 计算，须走通用路径。
    inline bool ComputeFastFloat(BytecodeFunction &func)
    {
        // S4：struct 签名函数禁走 fast 路径（句柄需通用路径引用计数维护）。
        if(func.struct_signature)
            return false;
        func.const_floats.clear();
        bool has_double=false;

        for(const AstValue &value:func.constants)
        {
            switch(value.type)
            {
                case TokenType::Bool:
                case TokenType::Int:
                case TokenType::Int8:
                case TokenType::Int16:
                case TokenType::UInt:
                case TokenType::UInt8:
                case TokenType::UInt16:
                case TokenType::Float:
                case TokenType::Double:
                    func.const_floats.push_back(value.ToDouble());
                    if(value.type==TokenType::Double)
                        has_double=true;
                    break;
                default:
                    return false;
            }
        }

        for(const Instruction &ins:func.code)
        {
            switch(ins.op)
            {
                case OpCode::Nop:
                case OpCode::PushConst:
                case OpCode::Pop:
                case OpCode::LoadLocal:
                case OpCode::StoreLocal:
                case OpCode::AddLocalConst:
                case OpCode::SubLocalConst:
                case OpCode::MulLocalConst:
                case OpCode::DivLocalConst:
                case OpCode::AddLocalLocal:
                case OpCode::SubLocalLocal:
                case OpCode::MulLocalLocal:
                case OpCode::DivLocalLocal:
                case OpCode::JumpIfLocalGeConst:
                case OpCode::JumpIfLocalGtConst:
                case OpCode::JumpIfLocalLeConst:
                case OpCode::JumpIfLocalLtConst:
                case OpCode::JumpIfLocalEqConst:
                case OpCode::JumpIfLocalNeConst:
                case OpCode::JumpIfLocalGeLocal:
                case OpCode::JumpIfLocalGtLocal:
                case OpCode::JumpIfLocalLeLocal:
                case OpCode::JumpIfLocalLtLocal:
                case OpCode::JumpIfLocalEqLocal:
                case OpCode::JumpIfLocalNeLocal:
                case OpCode::Add:
                case OpCode::Sub:
                case OpCode::Mul:
                case OpCode::Div:
                case OpCode::Neg:
                case OpCode::Not:
                case OpCode::Eq:
                case OpCode::Ne:
                case OpCode::Lt:
                case OpCode::Le:
                case OpCode::Gt:
                case OpCode::Ge:
                case OpCode::And:
                case OpCode::Or:
                case OpCode::Jump:
                case OpCode::JumpIfFalse:
                case OpCode::Ret:
                    break;
                case OpCode::Cast:
                {
                    const TokenType target=static_cast<TokenType>(ins.a);
                    if(target==TokenType::Double)
                    {
                        has_double=true;
                        break;
                    }
                    if(target!=TokenType::Bool && target!=TokenType::Float)
                        return false;
                    break;
                }
                default:
                    return false;
            }
        }

        func.fast_double=has_double;
        return true;
    }
}//namespace hgl::devil
