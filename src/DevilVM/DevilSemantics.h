#pragma once

// DevilScript 数值/比较语义共享头（header-only inline）。
// 运行时（DevilBytecode.cpp 通用 Step）与编译期常量折叠（DevilFrontend.cpp EvalConstBinary/EvalConstExpr）
// 共同引用本文件，保证「全局初始化折叠值 == 函数体运行时值」，消除重复语义实现。
//
// M4 确定性整数语义（有意偏离 C 的 UB，见 docs/DevilScript.md）：
//   移位计数按宽度掩码（32 位 &31、64 位 &63，负计数同样掩码，与 x86 一致）；
//   左移经无符号避免溢出 UB；有符号加/减/乘/取负统一经无符号回绕；
//   INT_MIN/-1 回绕为 INT_MIN，INT_MIN%-1 为 0；除零维持返回 0。
//   注意：全局常量折叠的除零是构建期错误（fail-fast），与本处运行时返回 0 为有意分歧。
//
// M2：string↔数值混合比较为受控错误（CompareValues 的 error 出参）；纯字符串按字典序。
// M3：混合符号 64 位比较按 C 常用算术转换（CompareWideInt）。
// X1：int/int '/'→Float、int64 '/'→Double（与 AST 语义对齐，非整除截断）。

#include <hgl/devil/DevilValue.h>
#include <hgl/devil/DevilToken.h>
#include <hgl/devil/DevilBytecode.h>

#include <cstdint>
#include <string>

namespace hgl::devil
{
    inline int32_t WrapAdd32(int32_t a,int32_t b){return static_cast<int32_t>(static_cast<uint32_t>(a)+static_cast<uint32_t>(b));}
    inline int32_t WrapSub32(int32_t a,int32_t b){return static_cast<int32_t>(static_cast<uint32_t>(a)-static_cast<uint32_t>(b));}
    inline int32_t WrapMul32(int32_t a,int32_t b){return static_cast<int32_t>(static_cast<uint32_t>(a)*static_cast<uint32_t>(b));}
    inline int32_t WrapNeg32(int32_t a){return static_cast<int32_t>(0u-static_cast<uint32_t>(a));}
    inline int32_t Div32(int32_t a,int32_t b){if(!b)return 0; if(a==INT32_MIN&&b==-1)return INT32_MIN; return a/b;}
    inline int32_t Mod32(int32_t a,int32_t b){return (b&&!(a==INT32_MIN&&b==-1))?a%b:0;}
    inline int32_t Shl32(int32_t a,int32_t n){return static_cast<int32_t>(static_cast<uint32_t>(a)<<(n&31));}
    inline int32_t Shr32(int32_t a,int32_t n){return a>>(n&31);}
    inline int64_t WrapAdd64(int64_t a,int64_t b){return static_cast<int64_t>(static_cast<uint64_t>(a)+static_cast<uint64_t>(b));}
    inline int64_t WrapSub64(int64_t a,int64_t b){return static_cast<int64_t>(static_cast<uint64_t>(a)-static_cast<uint64_t>(b));}
    inline int64_t WrapMul64(int64_t a,int64_t b){return static_cast<int64_t>(static_cast<uint64_t>(a)*static_cast<uint64_t>(b));}
    inline int64_t WrapNeg64(int64_t a){return static_cast<int64_t>(0ull-static_cast<uint64_t>(a));}
    inline int64_t Mod64(int64_t a,int64_t b){return (b&&!(a==INT64_MIN&&b==-1))?a%b:0;}
    inline int64_t Shl64(int64_t a,int64_t b){return static_cast<int64_t>(static_cast<uint64_t>(a)<<(b&63));}
    inline int64_t Shr64(int64_t a,int64_t b){return a>>(b&63);}

    inline bool IsSignedIntType(TokenType t)
    {
        return t==TokenType::Int || t==TokenType::Int8 || t==TokenType::Int16 || t==TokenType::Int64;
    }

    //M3：UInt64 参与时负的有符号侧直接更小，否则按 uint64 比较；
    //仅 Int64 参与（无 UInt64）时统一拓宽 int64（小类型无损）。
    inline int CompareWideInt(const AstValue &lhs,const AstValue &rhs)
    {
        const bool lu=(lhs.type==TokenType::UInt64);
        const bool ru=(rhs.type==TokenType::UInt64);
        if(lu || ru)
        {
            if(!lu && IsSignedIntType(lhs.type))
            {
                const int64_t s=lhs.ToInt64();
                if(s<0)return -1;
                const uint64_t a=static_cast<uint64_t>(s),b=rhs.ToUInt64();
                return a<b?-1:(a>b?1:0);
            }
            if(!ru && IsSignedIntType(rhs.type))
            {
                const int64_t s=rhs.ToInt64();
                if(s<0)return 1;
                const uint64_t a=lhs.ToUInt64(),b=static_cast<uint64_t>(s);
                return a<b?-1:(a>b?1:0);
            }
            const uint64_t a=lhs.ToUInt64(),b=rhs.ToUInt64();
            return a<b?-1:(a>b?1:0);
        }
        const int64_t a=lhs.ToInt64(),b=rhs.ToInt64();
        return a<b?-1:(a>b?1:0);
    }

    inline AstValue BinaryNumeric(const AstValue &lhs,const AstValue &rhs,OpCode op)
    {
        const bool l64=(lhs.type==TokenType::Int64 || lhs.type==TokenType::UInt64);
        const bool r64=(rhs.type==TokenType::Int64 || rhs.type==TokenType::UInt64);

        //% 与位运算：64 位操作数按 64 位计算（任一 int64→int64，否则 uint64）；
        //32 位及以下保持既有 ToInt→MakeInt 语义。
        switch(op)
        {
            case OpCode::Mod:
            case OpCode::BitAnd:
            case OpCode::BitOr:
            case OpCode::BitXor:
            case OpCode::Shl:
            case OpCode::Shr:
            {
                if(l64 || r64)
                {
                    if(lhs.type==TokenType::Int64 || rhs.type==TokenType::Int64)
                    {
                        const int64_t a=lhs.ToInt64();
                        const int64_t b=rhs.ToInt64();
                        switch(op)
                        {
                            case OpCode::Mod:    return AstValue::MakeInt64(Mod64(a,b));
                            case OpCode::BitAnd: return AstValue::MakeInt64(a & b);
                            case OpCode::BitOr:  return AstValue::MakeInt64(a | b);
                            case OpCode::BitXor: return AstValue::MakeInt64(a ^ b);
                            case OpCode::Shl:    return AstValue::MakeInt64(Shl64(a,b));
                            case OpCode::Shr:    return AstValue::MakeInt64(Shr64(a,b));
                            default: break;
                        }
                    }
                    else
                    {
                        const uint64_t a=lhs.ToUInt64();
                        const uint64_t b=rhs.ToUInt64();
                        switch(op)
                        {
                            case OpCode::Mod:    return AstValue::MakeUInt64(b?a%b:0);
                            case OpCode::BitAnd: return AstValue::MakeUInt64(a & b);
                            case OpCode::BitOr:  return AstValue::MakeUInt64(a | b);
                            case OpCode::BitXor: return AstValue::MakeUInt64(a ^ b);
                            case OpCode::Shl:    return AstValue::MakeUInt64(a << (b & 63));
                            case OpCode::Shr:    return AstValue::MakeUInt64(a >> (b & 63));
                            default: break;
                        }
                    }
                }
                switch(op)
                {
                    case OpCode::Mod:    return AstValue::MakeInt(Mod32(lhs.ToInt(),rhs.ToInt()));
                    case OpCode::BitAnd: return AstValue::MakeInt(lhs.ToInt() & rhs.ToInt());
                    case OpCode::BitOr:  return AstValue::MakeInt(lhs.ToInt() | rhs.ToInt());
                    case OpCode::BitXor: return AstValue::MakeInt(lhs.ToInt() ^ rhs.ToInt());
                    case OpCode::Shl:    return AstValue::MakeInt(Shl32(lhs.ToInt(),rhs.ToInt()));
                    case OpCode::Shr:    return AstValue::MakeInt(Shr32(lhs.ToInt(),rhs.ToInt()));
                    default: break;
                }
                break;
            }
            default: break;
        }

        const bool use_double=(lhs.type==TokenType::Double || rhs.type==TokenType::Double);
        const bool use_float=(lhs.type==TokenType::Float || rhs.type==TokenType::Float);
        if(use_double)
        {
            const double a=lhs.ToDouble();
            const double b=rhs.ToDouble();
            switch(op)
            {
                case OpCode::Add: return AstValue::MakeDouble(a+b);
                case OpCode::Sub: return AstValue::MakeDouble(a-b);
                case OpCode::Mul: return AstValue::MakeDouble(a*b);
                case OpCode::Div: return AstValue::MakeDouble(b!=0.0?a/b:0.0);
                default: return AstValue::MakeDouble(0.0);
            }
        }
        if(use_float)
        {
            const float a=lhs.ToFloat();
            const float b=rhs.ToFloat();
            switch(op)
            {
                case OpCode::Add: return AstValue::MakeFloat(a+b);
                case OpCode::Sub: return AstValue::MakeFloat(a-b);
                case OpCode::Mul: return AstValue::MakeFloat(a*b);
                case OpCode::Div: return AstValue::MakeFloat(b!=0.0f?a/b:0.0f);
                default: return AstValue::MakeFloat(0.0f);
            }
        }

        //64 位整数算术：int64 优先于 uint64；'/' 提升为 double（与 int/int→float 同构）
        if(l64 || r64)
        {
            if(lhs.type==TokenType::Int64 || rhs.type==TokenType::Int64)
            {
                const int64_t a=lhs.ToInt64();
                const int64_t b=rhs.ToInt64();
                switch(op)
                {
                    case OpCode::Add: return AstValue::MakeInt64(WrapAdd64(a,b));
                    case OpCode::Sub: return AstValue::MakeInt64(WrapSub64(a,b));
                    case OpCode::Mul: return AstValue::MakeInt64(WrapMul64(a,b));
                    case OpCode::Div: return AstValue::MakeDouble(b?static_cast<double>(a)/static_cast<double>(b):0.0);
                    default: return AstValue::MakeInt64(0);
                }
            }
            else
            {
                const uint64_t a=lhs.ToUInt64();
                const uint64_t b=rhs.ToUInt64();
                switch(op)
                {
                    case OpCode::Add: return AstValue::MakeUInt64(a+b);
                    case OpCode::Sub: return AstValue::MakeUInt64(a-b);
                    case OpCode::Mul: return AstValue::MakeUInt64(a*b);
                    case OpCode::Div: return AstValue::MakeDouble(b?static_cast<double>(a)/static_cast<double>(b):0.0);
                    default: return AstValue::MakeUInt64(0);
                }
            }
        }

        const int ia=lhs.ToInt();
        const int ib=rhs.ToInt();
        switch(op)
        {
            case OpCode::Add: return AstValue::MakeInt(WrapAdd32(ia,ib));
            case OpCode::Sub: return AstValue::MakeInt(WrapSub32(ia,ib));
            case OpCode::Mul: return AstValue::MakeInt(WrapMul32(ia,ib));
            //与 AST 语义对齐：int/int 的 '/' 产生 float（非整除截断）
            case OpCode::Div: return AstValue::MakeFloat(ib?static_cast<float>(ia)/static_cast<float>(ib):0.0f);
            default: return AstValue::MakeInt(0);
        }
    }

    inline AstValue CompareValues(const AstValue &lhs,const AstValue &rhs,OpCode op,std::string &error)
    {
        // S4：struct 按句柄身份比较（引用语义）——仅 Eq/Ne 有意义，关系比较为受控错误。
        if(lhs.type==TokenType::Struct || rhs.type==TokenType::Struct)
        {
            if(lhs.type!=TokenType::Struct || rhs.type!=TokenType::Struct)
            {
                error="struct/numeric comparison not allowed";
                return AstValue::MakeVoid();
            }
            const bool same=(lhs.ToStructHandle()==rhs.ToStructHandle());
            switch(op)
            {
                case OpCode::Eq: return AstValue::MakeBool(same);
                case OpCode::Ne: return AstValue::MakeBool(!same);
                default:
                    error="struct relational comparison not allowed";
                    return AstValue::MakeVoid();
            }
        }

        if(lhs.type==TokenType::String || rhs.type==TokenType::String)
        {
            //M2：string↔数值混合比较与严格 '+' 对齐——受控错误，不做隐式转换
            if(lhs.type!=TokenType::String || rhs.type!=TokenType::String)
            {
                error="string/numeric comparison not allowed";
                return AstValue::MakeVoid();
            }
            const std::string a=lhs.ToString();
            const std::string b=rhs.ToString();
            switch(op)
            {
                case OpCode::Eq: return AstValue::MakeBool(a==b);
                case OpCode::Ne: return AstValue::MakeBool(a!=b);
                case OpCode::Lt: return AstValue::MakeBool(a<b);
                case OpCode::Le: return AstValue::MakeBool(a<=b);
                case OpCode::Gt: return AstValue::MakeBool(a>b);
                case OpCode::Ge: return AstValue::MakeBool(a>=b);
                default: return AstValue::MakeBool(false);
            }
        }

        const bool use_double=(lhs.type==TokenType::Double || rhs.type==TokenType::Double);
        const bool use_float=(lhs.type==TokenType::Float || rhs.type==TokenType::Float);
        if(use_double)
        {
            const double a=lhs.ToDouble();
            const double b=rhs.ToDouble();
            switch(op)
            {
                case OpCode::Eq: return AstValue::MakeBool(a==b);
                case OpCode::Ne: return AstValue::MakeBool(a!=b);
                case OpCode::Lt: return AstValue::MakeBool(a<b);
                case OpCode::Le: return AstValue::MakeBool(a<=b);
                case OpCode::Gt: return AstValue::MakeBool(a>b);
                case OpCode::Ge: return AstValue::MakeBool(a>=b);
                default: return AstValue::MakeBool(false);
            }
        }
        if(use_float)
        {
            const float a=lhs.ToFloat();
            const float b=rhs.ToFloat();
            switch(op)
            {
                case OpCode::Eq: return AstValue::MakeBool(a==b);
                case OpCode::Ne: return AstValue::MakeBool(a!=b);
                case OpCode::Lt: return AstValue::MakeBool(a<b);
                case OpCode::Le: return AstValue::MakeBool(a<=b);
                case OpCode::Gt: return AstValue::MakeBool(a>b);
                case OpCode::Ge: return AstValue::MakeBool(a>=b);
                default: return AstValue::MakeBool(false);
            }
        }

        if(lhs.type==TokenType::Int64 || rhs.type==TokenType::Int64
            || lhs.type==TokenType::UInt64 || rhs.type==TokenType::UInt64)
        {
            //M3：64 位参与时统一走 CompareWideInt（混合符号按 C 语义，无 double 舍入）
            const int c=CompareWideInt(lhs,rhs);
            switch(op)
            {
                case OpCode::Eq: return AstValue::MakeBool(c==0);
                case OpCode::Ne: return AstValue::MakeBool(c!=0);
                case OpCode::Lt: return AstValue::MakeBool(c<0);
                case OpCode::Le: return AstValue::MakeBool(c<=0);
                case OpCode::Gt: return AstValue::MakeBool(c>0);
                case OpCode::Ge: return AstValue::MakeBool(c>=0);
                default: return AstValue::MakeBool(false);
            }
        }

        //A1：UInt 参与时按 C 通常算术转换走无符号域（Int 按位型转 UInt，-1<1u 为假）；
        //旧实现一律 ToInt，>INT_MAX 的 uint 被误判为负数（4000000000u>1 误为 false）。
        if(lhs.type==TokenType::UInt || rhs.type==TokenType::UInt)
        {
            const unsigned ua=lhs.ToUInt();
            const unsigned ub=rhs.ToUInt();
            switch(op)
            {
                case OpCode::Eq: return AstValue::MakeBool(ua==ub);
                case OpCode::Ne: return AstValue::MakeBool(ua!=ub);
                case OpCode::Lt: return AstValue::MakeBool(ua<ub);
                case OpCode::Le: return AstValue::MakeBool(ua<=ub);
                case OpCode::Gt: return AstValue::MakeBool(ua>ub);
                case OpCode::Ge: return AstValue::MakeBool(ua>=ub);
                default: return AstValue::MakeBool(false);
            }
        }

        const int ia=lhs.ToInt();
        const int ib=rhs.ToInt();
        switch(op)
        {
            case OpCode::Eq: return AstValue::MakeBool(ia==ib);
            case OpCode::Ne: return AstValue::MakeBool(ia!=ib);
            case OpCode::Lt: return AstValue::MakeBool(ia<ib);
            case OpCode::Le: return AstValue::MakeBool(ia<=ib);
            case OpCode::Gt: return AstValue::MakeBool(ia>ib);
            case OpCode::Ge: return AstValue::MakeBool(ia>=ib);
            default: return AstValue::MakeBool(false);
        }
    }

    //严格 '+'：string+string 拼接；数值+数值 算术；string 与数值混合 → 受控错误。
    //运行时为运行期错误；常量折叠复用同一文案作为构建诊断。
    inline bool StrictAdd(const AstValue &lhs,const AstValue &rhs,AstValue &out,std::string &err)
    {
        const bool ls=(lhs.type==TokenType::String);
        const bool rs=(rhs.type==TokenType::String);
        if(ls && rs)
        {
            out=AstValue::MakeString(lhs.s+rhs.s);
            return true;
        }
        if(ls || rs)
        {
            err="bytecode '+' type mismatch: cannot add string and numeric operand";
            return false;
        }
        out=BinaryNumeric(lhs,rhs,OpCode::Add);
        return true;
    }

    //一元取负：与运行时通用 Neg 完全一致（Double/Float 直取负；Int64/UInt64 经 64 位回绕；其余 32 位回绕）。
    inline AstValue NegValue(const AstValue &v)
    {
        if(v.type==TokenType::Double)
            return AstValue::MakeDouble(-v.ToDouble());
        if(v.type==TokenType::Float)
            return AstValue::MakeFloat(-v.ToFloat());
        if(v.type==TokenType::Int64)
            return AstValue::MakeInt64(WrapNeg64(v.ToInt64()));
        if(v.type==TokenType::UInt64)
            return AstValue::MakeInt64(WrapNeg64(static_cast<int64_t>(v.ToUInt64())));
        return AstValue::MakeInt(WrapNeg32(v.ToInt()));
    }

    //按位取反：与运行时通用 BitNot 完全一致。
    inline AstValue BitNotValue(const AstValue &v)
    {
        if(v.type==TokenType::Int64)
            return AstValue::MakeInt64(~v.ToInt64());
        if(v.type==TokenType::UInt64)
            return AstValue::MakeUInt64(~v.ToUInt64());
        return AstValue::MakeInt(~v.ToInt());
    }
}