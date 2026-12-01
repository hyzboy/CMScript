#include <hgl/devil/DevilBytecode.h>
#include <hgl/devil/DevilModule.h>
#include "DevilCommand.h"
#include "DevilNumber.h"
#include "DevilBytecodeIO.h"
#include <cmath>

#if defined(NDEBUG)
    #define HGL_BYTECODE_BOUNDS_CHECK 0
#else
    #define HGL_BYTECODE_BOUNDS_CHECK 1
#endif

#if defined(__GNUC__) || defined(__clang__)
    #define HGL_BYTECODE_COMPUTED_GOTO 1
#else
    #define HGL_BYTECODE_COMPUTED_GOTO 0
#endif

namespace hgl::devil
{
    bool CallNativeFunc(FuncMap *map,const std::vector<AstValue> &args,std::vector<std::string> &string_list,AstValue &out_value);

    namespace
    {
        AstValue PopValue(std::vector<AstValue> &stack,bool &ok)
        {
            if(stack.empty())
            {
                ok=false;
                return AstValue::MakeVoid();
            }

            AstValue v=std::move(stack.back());
            stack.pop_back();
            ok=true;
            return v;
        }

        //M4：确定性整数语义（有意偏离 C 的 UB，见 docs/DevilScript.md）：
        //移位计数按宽度掩码（32 位 &31、64 位 &63，负计数同样掩码，与 x86 一致）；
        //左移经无符号避免溢出 UB；有符号加/减/乘/取负统一经无符号回绕；
        //INT_MIN/-1 回绕为 INT_MIN，INT_MIN%-1 为 0；除零维持返回 0。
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

        //M3：混合符号比较按 C 常用算术转换——UInt64 参与时负的有符号侧直接更小，
        //否则按 uint64 比较；仅 Int64 参与（无 UInt64）时统一拓宽 int64（小类型无损）。
        inline bool IsSignedIntType(TokenType t)
        {
            return t==TokenType::Int || t==TokenType::Int8 || t==TokenType::Int16 || t==TokenType::Int64;
        }
        int CompareWideInt(const AstValue &lhs,const AstValue &rhs)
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

        AstValue BinaryNumeric(const AstValue &lhs,const AstValue &rhs,OpCode op)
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

        AstValue CompareValues(const AstValue &lhs,const AstValue &rhs,OpCode op,std::string &error)
        {
            if(lhs.type==TokenType::String || rhs.type==TokenType::String)
            {
                //M2：string↔数值混合比较与严格 '+' 对齐——受控运行期错误，不做隐式转换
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

        AstValue CastToType(const AstValue &value,TokenType type)
        {
            switch(type)
            {
                case TokenType::Bool:   return AstValue::MakeBool(value.ToBool());
                case TokenType::Int:    return AstValue::MakeInt(value.ToInt());
                //M1：窄类型按宽度截断（C 语义）；标签保持 Int/UInt（AstValue 无窄类型 maker）
                case TokenType::Int8:   return AstValue::MakeInt(static_cast<int8_t>(value.ToInt()));
                case TokenType::Int16:  return AstValue::MakeInt(static_cast<int16_t>(value.ToInt()));
                case TokenType::UInt:   return AstValue::MakeUInt(value.ToUInt());
                case TokenType::UInt8:  return AstValue::MakeUInt(static_cast<uint8_t>(value.ToUInt()));
                case TokenType::UInt16: return AstValue::MakeUInt(static_cast<uint16_t>(value.ToUInt()));
                case TokenType::Int64:  return AstValue::MakeInt64(value.ToInt64());
                case TokenType::UInt64: return AstValue::MakeUInt64(value.ToUInt64());
                case TokenType::Float:  return AstValue::MakeFloat(value.ToFloat());
                case TokenType::Double: return AstValue::MakeDouble(value.ToDouble());
                case TokenType::String: return AstValue::MakeString(value.ToString());
                case TokenType::Void:   return AstValue::MakeVoid();
                default:                return AstValue::MakeVoid();
            }
        }

        // 阶段9：按声明类型从宿主地址读取全局值（类型正确宽度）。String/Void 不支持 → false。
        bool ReadHostGlobal(TokenType type,void *addr,AstValue &out)
        {
            switch(type)
            {
                case TokenType::Bool:   out=AstValue::MakeBool(*static_cast<bool *>(addr));return true;
                case TokenType::Int8:   out=AstValue::MakeInt(*static_cast<int8_t *>(addr));return true;
                case TokenType::UInt8:  out=AstValue::MakeUInt(*static_cast<uint8_t *>(addr));return true;
                case TokenType::Int16:  out=AstValue::MakeInt(*static_cast<int16_t *>(addr));return true;
                case TokenType::UInt16: out=AstValue::MakeUInt(*static_cast<uint16_t *>(addr));return true;
                case TokenType::Int:    out=AstValue::MakeInt(*static_cast<int32_t *>(addr));return true;
                case TokenType::UInt:   out=AstValue::MakeUInt(*static_cast<uint32_t *>(addr));return true;
                case TokenType::Int64:  out=AstValue::MakeInt64(*static_cast<int64_t *>(addr));return true;
                case TokenType::UInt64: out=AstValue::MakeUInt64(*static_cast<uint64_t *>(addr));return true;
                case TokenType::Float:  out=AstValue::MakeFloat(*static_cast<float *>(addr));return true;
                case TokenType::Double: out=AstValue::MakeDouble(*static_cast<double *>(addr));return true;
                default:                return false;
            }
        }

        // 阶段9：按声明类型向宿主地址写入全局值（类型正确宽度）。String/Void 不支持 → false。
        bool WriteHostGlobal(TokenType type,void *addr,const AstValue &v)
        {
            switch(type)
            {
                case TokenType::Bool:   *static_cast<bool *>(addr)=v.ToBool();return true;
                case TokenType::Int8:   *static_cast<int8_t *>(addr)=static_cast<int8_t>(v.ToInt());return true;
                case TokenType::UInt8:  *static_cast<uint8_t *>(addr)=static_cast<uint8_t>(v.ToUInt());return true;
                case TokenType::Int16:  *static_cast<int16_t *>(addr)=static_cast<int16_t>(v.ToInt());return true;
                case TokenType::UInt16: *static_cast<uint16_t *>(addr)=static_cast<uint16_t>(v.ToUInt());return true;
                case TokenType::Int:    *static_cast<int32_t *>(addr)=v.ToInt();return true;
                case TokenType::UInt:   *static_cast<uint32_t *>(addr)=v.ToUInt();return true;
                case TokenType::Int64:  *static_cast<int64_t *>(addr)=v.ToInt64();return true;
                case TokenType::UInt64: *static_cast<uint64_t *>(addr)=v.ToUInt64();return true;
                case TokenType::Float:  *static_cast<float *>(addr)=v.ToFloat();return true;
                case TokenType::Double: *static_cast<double *>(addr)=v.ToDouble();return true;
                default:                return false;
            }
        }

        //严格 '+'：string+string 拼接；数值+数值 算术；string 与数值混合 → 受控运行期错误。
        bool StrictAdd(const AstValue &lhs,const AstValue &rhs,AstValue &out,std::string &err)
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

        //内建数值→字符串转换（保留包 "$builtin::"）：无需绑定/宿主，直接分派。
        bool CallBuiltinConversion(const std::string &fn,const AstValue &arg,AstValue &out,std::string &err)
        {
            if(fn=="itos"){ out=AstValue::MakeString(NumberToString(arg.ToInt64()));  return true; }
            if(fn=="utos"){ out=AstValue::MakeString(NumberToString(arg.ToUInt64())); return true; }
            if(fn=="ftos"){ out=AstValue::MakeString(NumberToString(arg.ToFloat()));  return true; }
            if(fn=="dtos"){ out=AstValue::MakeString(NumberToString(arg.ToDouble())); return true; }
            err="bytecode unknown builtin conversion: "+fn;
            return false;
        }
    }

    bool BytecodeModule::AddFunction(BytecodeFunction func)
    {
        if(func.name.empty())
            return false;

        if(functions.find(func.name)!=functions.end())
            return false;

        functions.emplace(func.name,std::move(func));
        return true;
    }

    void BytecodeModule::Clear()
    {
        for(const auto &kv:native_bindings)
            delete kv.second;
        native_bindings.clear();
        global_bindings.clear();   // 宿主全局地址不接管所有权，仅清表

        functions.clear();
        packages.clear();
        symbols.clear();
        native_imports.clear();
        globals.clear();
        enums.clear();
    }

    BytecodeModule::~BytecodeModule()
    {
        Clear();
    }

    bool BytecodeModule::BindNativeMap(const std::string &qualified_name,FuncMap *map)
    {
        // 无论成败均接管 map 所有权（失败时释放，避免调用方泄漏）。
        if(qualified_name.empty()||!map)
        {
            delete map;
            return false;
        }

        if(native_bindings.find(qualified_name)!=native_bindings.end())
        {
            delete map;
            return false;
        }

        native_bindings.emplace(qualified_name,map);
        return true;
    }

    FuncMap *BytecodeModule::GetNativeBinding(const std::string &qualified_name) const
    {
        const auto it=native_bindings.find(qualified_name);
        if(it==native_bindings.end())
            return nullptr;
        return it->second;
    }

    bool BytecodeModule::BindGlobalAddress(const std::string &qualified_name,void *addr)
    {
        if(qualified_name.empty()||!addr)
            return false;
        if(global_bindings.find(qualified_name)!=global_bindings.end())
            return false;
        global_bindings.emplace(qualified_name,addr);
        return true;
    }

    void *BytecodeModule::GetGlobalAddress(const std::string &qualified_name) const
    {
        const auto it=global_bindings.find(qualified_name);
        if(it==global_bindings.end())
            return nullptr;
        return it->second;
    }

    bool BytecodeModule::VerifyBindings(std::string &error) const
    {
        for(const NativeImport &n:native_imports)
        {
            if(GetNativeBinding(n.qualified_name))
                continue;

            if(host_module&&host_module->GetFuncMap(n.qualified_name))
                continue;

            error="unbound native function: "+n.qualified_name;
            return false;
        }

        error.clear();
        return true;
    }

    BytecodeFunction *BytecodeModule::GetFunction(const std::string &name)
    {
        const auto it=functions.find(name);
        if(it==functions.end())
            return nullptr;
        return &it->second;
    }

    const SymbolEntry *BytecodeModule::FindSymbol(const std::string &qualified_name) const
    {
        for(const SymbolEntry &s:symbols)
            if(s.qualified_name==qualified_name)
                return &s;
        return nullptr;
    }

    const NativeImport *BytecodeModule::FindNativeImport(const std::string &qualified_name) const
    {
        for(const NativeImport &n:native_imports)
            if(n.qualified_name==qualified_name)
                return &n;
        return nullptr;
    }

    void BytecodeVM::EnsureGlobals()
    {
        if(!module)
            return;
        const auto &gs=module->GetGlobals();
        if(global_values.size()==gs.size())
            return;   // 已初始化：保留既有值（含宿主写入后的脚本写入），跨 Execute 持久
        global_values.resize(gs.size());
        for(size_t i=0;i<gs.size();++i)
            global_values[i]=CastToType(gs[i].init_value,gs[i].type);
    }

    bool BytecodeVM::Execute(const std::string &func_name,const std::vector<AstValue> &args)
    {
        error.clear();
        last_result=AstValue::MakeVoid();
        value_stack.clear();
        callstack.clear();

        if(!module)
        {
            error="bytecode module not set";
            return false;
        }

        BytecodeFunction *func=module->GetFunction(func_name);
        if(!func)
        {
            error="bytecode function not found: "+func_name;
            return false;
        }

        return Execute(*func,args);
    }

    bool BytecodeVM::Execute(const BytecodeFunction &func,const std::vector<AstValue> &args)
    {
        error.clear();
        last_result=AstValue::MakeVoid();
        value_stack.clear();
        callstack.clear();
        arg_buffer.clear();
        string_list.clear();

        EnsureGlobals();   // 阶段9：惰性初始化全局槽位（跨 Execute 持久，不在此重置）

        if(static_cast<int32_t>(args.size())!=func.param_count)
        {
            error="bytecode param count mismatch";
            return false;
        }

        if(func.fast_int)
        {
            bool args_ok=true;
            for(const AstValue &v:args)
            {
                if(v.type!=TokenType::Bool && v.type!=TokenType::Int
                    && v.type!=TokenType::Int8 && v.type!=TokenType::Int16)
                {
                    args_ok=false;
                    break;
                }
            }

            if(args_ok)
            {
                std::vector<int32_t> istack;
                istack.reserve(static_cast<size_t>(func.local_count)+args.size()+16);
                callstack.reserve(16);

                const size_t base=istack.size();
                for(const AstValue &v:args)
                    istack.push_back(v.ToInt());

                if(func.local_count>func.param_count)
                {
                    const size_t extra=static_cast<size_t>(func.local_count-func.param_count);
                    istack.resize(istack.size()+extra,0);
                }

                callstack.push_back(Frame{&func,0,base});

                while(!callstack.empty())
                {
                    Frame *frame=&callstack.back();
                    if(!frame->func)
                    {
                        error="bytecode missing frame function";
                        return false;
                    }

        #if HGL_BYTECODE_COMPUTED_GOTO
                            Instruction ins;

                            auto dispatch=[&](OpCode op)->void*
                            {
                                switch(op)
                                {
                                    case OpCode::Nop: return &&op_nop;
                                    case OpCode::PushConst: return &&op_push_const;
                                    case OpCode::Pop: return &&op_pop;
                                    case OpCode::LoadLocal: return &&op_load_local;
                                    case OpCode::StoreLocal: return &&op_store_local;
                                    case OpCode::AddLocalConst: return &&op_add_local_const;
                                    case OpCode::SubLocalConst: return &&op_sub_local_const;
                                    case OpCode::MulLocalConst: return &&op_mul_local_const;
                                    case OpCode::DivLocalConst: return &&op_div_local_const;
                                    case OpCode::ModLocalConst: return &&op_mod_local_const;
                                    case OpCode::BitAndLocalConst: return &&op_bitand_local_const;
                                    case OpCode::BitOrLocalConst: return &&op_bitor_local_const;
                                    case OpCode::BitXorLocalConst: return &&op_bitxor_local_const;
                                    case OpCode::ShlLocalConst: return &&op_shl_local_const;
                                    case OpCode::ShrLocalConst: return &&op_shr_local_const;
                                    case OpCode::AddLocalLocal: return &&op_add_local_local;
                                    case OpCode::SubLocalLocal: return &&op_sub_local_local;
                                    case OpCode::MulLocalLocal: return &&op_mul_local_local;
                                    case OpCode::DivLocalLocal: return &&op_div_local_local;
                                    case OpCode::ModLocalLocal: return &&op_mod_local_local;
                                    case OpCode::BitAndLocalLocal: return &&op_bitand_local_local;
                                    case OpCode::BitOrLocalLocal: return &&op_bitor_local_local;
                                    case OpCode::BitXorLocalLocal: return &&op_bitxor_local_local;
                                    case OpCode::ShlLocalLocal: return &&op_shl_local_local;
                                    case OpCode::ShrLocalLocal: return &&op_shr_local_local;
                                    case OpCode::Add: return &&op_add;
                                    case OpCode::Sub: return &&op_sub;
                                    case OpCode::Mul: return &&op_mul;
                                    case OpCode::Div: return &&op_div;
                                    case OpCode::Mod: return &&op_mod;
                                    case OpCode::Neg: return &&op_neg;
                                    case OpCode::Not: return &&op_not;
                                    case OpCode::BitNot: return &&op_bitnot;
                                    case OpCode::BitAnd: return &&op_bitand;
                                    case OpCode::BitOr: return &&op_bitor;
                                    case OpCode::BitXor: return &&op_bitxor;
                                    case OpCode::Shl: return &&op_shl;
                                    case OpCode::Shr: return &&op_shr;
                                    case OpCode::Eq: return &&op_eq;
                                    case OpCode::Ne: return &&op_ne;
                                    case OpCode::Lt: return &&op_lt;
                                    case OpCode::Le: return &&op_le;
                                    case OpCode::Gt: return &&op_gt;
                                    case OpCode::Ge: return &&op_ge;
                                    case OpCode::And: return &&op_and;
                                    case OpCode::Or: return &&op_or;
                                    case OpCode::Jump: return &&op_jump;
                                    case OpCode::JumpIfFalse: return &&op_jump_if_false;
                                    case OpCode::JumpIfLocalGeConst: return &&op_jump_if_local_ge;
                                    case OpCode::JumpIfLocalGtConst: return &&op_jump_if_local_gt;
                                    case OpCode::JumpIfLocalLeConst: return &&op_jump_if_local_le;
                                    case OpCode::JumpIfLocalLtConst: return &&op_jump_if_local_lt;
                                    case OpCode::JumpIfLocalEqConst: return &&op_jump_if_local_eq;
                                    case OpCode::JumpIfLocalNeConst: return &&op_jump_if_local_ne;
                                    case OpCode::JumpIfLocalGeLocal: return &&op_jump_if_local_ge_local;
                                    case OpCode::JumpIfLocalGtLocal: return &&op_jump_if_local_gt_local;
                                    case OpCode::JumpIfLocalLeLocal: return &&op_jump_if_local_le_local;
                                    case OpCode::JumpIfLocalLtLocal: return &&op_jump_if_local_lt_local;
                                    case OpCode::JumpIfLocalEqLocal: return &&op_jump_if_local_eq_local;
                                    case OpCode::JumpIfLocalNeLocal: return &&op_jump_if_local_ne_local;
                                    case OpCode::Cast: return &&op_cast;
                                    case OpCode::Ret: return &&op_ret;
                                    default: return &&op_default;
                                }
                            };

                            auto fetch=[&]() -> bool
                            {
                                if(frame->pc>=frame->func->code.size())
                                {
                                    error="bytecode pc out of range";
                                    return false;
                                }
                                ins=frame->func->code[frame->pc++];
                                return true;
                            };

                            #define NEXT() do { if(!fetch()) return false; goto *dispatch(ins.op); } while(0)

                            NEXT();

                            op_nop:
                                NEXT();
                            op_push_const:
                                if(ins.a<0 || static_cast<size_t>(ins.a)>=frame->func->const_ints.size())
                                {
                                    error="bytecode fastint const out of range";
                                    return false;
                                }
                                istack.push_back(frame->func->const_ints[static_cast<size_t>(ins.a)]);
                                NEXT();
                            op_pop:
                                if(istack.empty())
                                {
                                    error="bytecode fastint pop underflow";
                                    return false;
                                }
                                istack.pop_back();
                                NEXT();
                            op_load_local:
                            {
                                const size_t index=frame->base+static_cast<size_t>(ins.a);
                                if(index>=istack.size())
                                {
                                    error="bytecode fastint load local out of range";
                                    return false;
                                }
                                istack.push_back(istack[index]);
                                NEXT();
                            }
                            op_store_local:
                            {
                                const size_t index=frame->base+static_cast<size_t>(ins.a);
                                if(index>=istack.size())
                                {
                                    error="bytecode fastint store local out of range";
                                    return false;
                                }
                                if(istack.empty())
                                {
                                    error="bytecode fastint store local underflow";
                                    return false;
                                }
                                const int32_t v=istack.back();
                                istack.pop_back();
                                istack[index]=v;
                                NEXT();
                            }
                            op_add_local_const:
                            op_sub_local_const:
                            op_mul_local_const:
                            op_div_local_const:
                            op_mod_local_const:
                            op_bitand_local_const:
                            op_bitor_local_const:
                            op_bitxor_local_const:
                            op_shl_local_const:
                            op_shr_local_const:
                            op_add_local_local:
                            op_sub_local_local:
                            op_mul_local_local:
                            op_div_local_local:
                            op_mod_local_local:
                            op_bitand_local_local:
                            op_bitor_local_local:
                            op_bitxor_local_local:
                            op_shl_local_local:
                            op_shr_local_local:
                            {
                                const size_t index=frame->base+static_cast<size_t>(ins.a);
                                if(index>=istack.size())
                                {
                                    error="bytecode fastint add/sub local out of range";
                                    return false;
                                }
                                //与 MSVC switch 分支同构：*LocalLocal 的 ins.b 是局部下标，其余为 const_ints 下标
                                int32_t rhs=0;
                                if(ins.op==OpCode::AddLocalLocal || ins.op==OpCode::SubLocalLocal
                                    || ins.op==OpCode::MulLocalLocal || ins.op==OpCode::DivLocalLocal
                                    || ins.op==OpCode::ModLocalLocal || ins.op==OpCode::BitAndLocalLocal
                                    || ins.op==OpCode::BitOrLocalLocal || ins.op==OpCode::BitXorLocalLocal
                                    || ins.op==OpCode::ShlLocalLocal || ins.op==OpCode::ShrLocalLocal)
                                {
                                    const size_t other=frame->base+static_cast<size_t>(ins.b);
                                    if(other>=istack.size())
                                    {
                                        error="bytecode fastint local out of range";
                                        return false;
                                    }
                                    rhs=istack[other];
                                }
                                else
                                {
                                    if(ins.b<0 || static_cast<size_t>(ins.b)>=frame->func->const_ints.size())
                                    {
                                        error="bytecode fastint const out of range";
                                        return false;
                                    }
                                    rhs=frame->func->const_ints[static_cast<size_t>(ins.b)];
                                }
                                switch(ins.op)
                                {
                                    case OpCode::AddLocalConst: istack[index]=WrapAdd32(istack[index],rhs); break;
                                    case OpCode::SubLocalConst: istack[index]=WrapSub32(istack[index],rhs); break;
                                    case OpCode::MulLocalConst: istack[index]=WrapMul32(istack[index],rhs); break;
                                    case OpCode::DivLocalConst: istack[index]=Div32(istack[index],rhs); break;
                                    case OpCode::ModLocalConst: istack[index]=Mod32(istack[index],rhs); break;
                                    case OpCode::BitAndLocalConst: istack[index]&=rhs; break;
                                    case OpCode::BitOrLocalConst: istack[index]|=rhs; break;
                                    case OpCode::BitXorLocalConst: istack[index]^=rhs; break;
                                    case OpCode::ShlLocalConst: istack[index]=Shl32(istack[index],rhs); break;
                                    case OpCode::ShrLocalConst: istack[index]=Shr32(istack[index],rhs); break;
                                    case OpCode::AddLocalLocal: istack[index]=WrapAdd32(istack[index],rhs); break;
                                    case OpCode::SubLocalLocal: istack[index]=WrapSub32(istack[index],rhs); break;
                                    case OpCode::MulLocalLocal: istack[index]=WrapMul32(istack[index],rhs); break;
                                    case OpCode::DivLocalLocal: istack[index]=Div32(istack[index],rhs); break;
                                    case OpCode::ModLocalLocal: istack[index]=Mod32(istack[index],rhs); break;
                                    case OpCode::BitAndLocalLocal: istack[index]&=rhs; break;
                                    case OpCode::BitOrLocalLocal: istack[index]|=rhs; break;
                                    case OpCode::BitXorLocalLocal: istack[index]^=rhs; break;
                                    case OpCode::ShlLocalLocal: istack[index]=Shl32(istack[index],rhs); break;
                                    case OpCode::ShrLocalLocal: istack[index]=Shr32(istack[index],rhs); break;
                                    default: break;
                                }
                                NEXT();
                            }
                            op_add:
                            op_sub:
                            op_mul:
                            op_div:
                            op_mod:
                            {
                                if(istack.size()<2)
                                {
                                    error="bytecode fastint binary underflow";
                                    return false;
                                }
                                const int32_t rhs=istack.back();
                                istack.pop_back();
                                const int32_t lhs=istack.back();
                                istack.pop_back();
                                int32_t out=0;
                                switch(ins.op)
                                {
                                    case OpCode::Add: out=WrapAdd32(lhs,rhs); break;
                                    case OpCode::Sub: out=WrapSub32(lhs,rhs); break;
                                    case OpCode::Mul: out=WrapMul32(lhs,rhs); break;
                                    case OpCode::Div: out=Div32(lhs,rhs); break;
                                    case OpCode::Mod: out=Mod32(lhs,rhs); break;
                                    default: break;
                                }
                                istack.push_back(out);
                                NEXT();
                            }
                            op_neg:
                                if(istack.empty())
                                {
                                    error="bytecode fastint neg underflow";
                                    return false;
                                }
                                istack.back()=WrapNeg32(istack.back());
                                NEXT();
                            op_not:
                                if(istack.empty())
                                {
                                    error="bytecode fastint not underflow";
                                    return false;
                                }
                                istack.back()=!istack.back();
                                NEXT();
                            op_bitnot:
                                if(istack.empty())
                                {
                                    error="bytecode fastint bitnot underflow";
                                    return false;
                                }
                                istack.back()=~istack.back();
                                NEXT();
                            op_bitand:
                            op_bitor:
                            op_bitxor:
                            op_shl:
                            op_shr:
                            {
                                if(istack.size()<2)
                                {
                                    error="bytecode fastint bitop underflow";
                                    return false;
                                }
                                const int32_t rhs=istack.back();
                                istack.pop_back();
                                const int32_t lhs=istack.back();
                                istack.pop_back();
                                int32_t out=0;
                                switch(ins.op)
                                {
                                    case OpCode::BitAnd: out=lhs & rhs; break;
                                    case OpCode::BitOr: out=lhs | rhs; break;
                                    case OpCode::BitXor: out=lhs ^ rhs; break;
                                    case OpCode::Shl: out=Shl32(lhs,rhs); break;
                                    case OpCode::Shr: out=Shr32(lhs,rhs); break;
                                    default: break;
                                }
                                istack.push_back(out);
                                NEXT();
                            }
                            op_eq:
                            op_ne:
                            op_lt:
                            op_le:
                            op_gt:
                            op_ge:
                            {
                                if(istack.size()<2)
                                {
                                    error="bytecode fastint compare underflow";
                                    return false;
                                }
                                const int32_t rhs=istack.back();
                                istack.pop_back();
                                const int32_t lhs=istack.back();
                                istack.pop_back();
                                int32_t out=0;
                                switch(ins.op)
                                {
                                    case OpCode::Eq: out=(lhs==rhs); break;
                                    case OpCode::Ne: out=(lhs!=rhs); break;
                                    case OpCode::Lt: out=(lhs<rhs); break;
                                    case OpCode::Le: out=(lhs<=rhs); break;
                                    case OpCode::Gt: out=(lhs>rhs); break;
                                    case OpCode::Ge: out=(lhs>=rhs); break;
                                    default: break;
                                }
                                istack.push_back(out);
                                NEXT();
                            }
                            op_and:
                            op_or:
                            {
                                if(istack.size()<2)
                                {
                                    error="bytecode fastint logical underflow";
                                    return false;
                                }
                                const int32_t rhs=istack.back();
                                istack.pop_back();
                                const int32_t lhs=istack.back();
                                istack.pop_back();
                                const int32_t out=(ins.op==OpCode::And)?(lhs && rhs):(lhs || rhs);
                                istack.push_back(out);
                                NEXT();
                            }
                            op_jump:
                                if(ins.a<0 || static_cast<size_t>(ins.a)>=frame->func->code.size())
                                {
                                    error="bytecode fastint jump out of range";
                                    return false;
                                }
                                frame->pc=static_cast<size_t>(ins.a);
                                NEXT();
                            op_jump_if_false:
                                if(istack.empty())
                                {
                                    error="bytecode fastint jump if false underflow";
                                    return false;
                                }
                                {
                                    const int32_t cond=istack.back();
                                    istack.pop_back();
                                    if(!cond)
                                    {
                                        if(ins.a<0 || static_cast<size_t>(ins.a)>=frame->func->code.size())
                                        {
                                            error="bytecode fastint jump if false out of range";
                                            return false;
                                        }
                                        frame->pc=static_cast<size_t>(ins.a);
                                    }
                                }
                                NEXT();
                            op_jump_if_local_ge:
                            op_jump_if_local_gt:
                            op_jump_if_local_le:
                            op_jump_if_local_lt:
                            op_jump_if_local_eq:
                            op_jump_if_local_ne:
                            op_jump_if_local_ge_local:
                            op_jump_if_local_gt_local:
                            op_jump_if_local_le_local:
                            op_jump_if_local_lt_local:
                            op_jump_if_local_eq_local:
                            op_jump_if_local_ne_local:
                            {
                                const size_t index=frame->base+static_cast<size_t>(ins.a);
                                if(index>=istack.size())
                                {
                                    error="bytecode fastint jump local out of range";
                                    return false;
                                }
                                if(ins.c<0 || static_cast<size_t>(ins.c)>=frame->func->code.size())
                                {
                                    error="bytecode fastint jump out of range";
                                    return false;
                                }
                                const int32_t lhs=istack[index];
                                //与 MSVC switch 分支同构：*Local 变体的 ins.b 是局部下标
                                int32_t rhs=0;
                                if(ins.op==OpCode::JumpIfLocalGeLocal || ins.op==OpCode::JumpIfLocalGtLocal
                                    || ins.op==OpCode::JumpIfLocalLeLocal || ins.op==OpCode::JumpIfLocalLtLocal
                                    || ins.op==OpCode::JumpIfLocalEqLocal || ins.op==OpCode::JumpIfLocalNeLocal)
                                {
                                    const size_t other=frame->base+static_cast<size_t>(ins.b);
                                    if(other>=istack.size())
                                    {
                                        error="bytecode fastint jump local out of range";
                                        return false;
                                    }
                                    rhs=istack[other];
                                }
                                else
                                {
                                    if(ins.b<0 || static_cast<size_t>(ins.b)>=frame->func->const_ints.size())
                                    {
                                        error="bytecode fastint const out of range";
                                        return false;
                                    }
                                    rhs=frame->func->const_ints[static_cast<size_t>(ins.b)];
                                }
                                bool cond=false;
                                switch(ins.op)
                                {
                                    case OpCode::JumpIfLocalGeConst: cond=lhs>=rhs; break;
                                    case OpCode::JumpIfLocalGtConst: cond=lhs>rhs; break;
                                    case OpCode::JumpIfLocalLeConst: cond=lhs<=rhs; break;
                                    case OpCode::JumpIfLocalLtConst: cond=lhs<rhs; break;
                                    case OpCode::JumpIfLocalEqConst: cond=lhs==rhs; break;
                                    case OpCode::JumpIfLocalNeConst: cond=lhs!=rhs; break;
                                    case OpCode::JumpIfLocalGeLocal: cond=lhs>=rhs; break;
                                    case OpCode::JumpIfLocalGtLocal: cond=lhs>rhs; break;
                                    case OpCode::JumpIfLocalLeLocal: cond=lhs<=rhs; break;
                                    case OpCode::JumpIfLocalLtLocal: cond=lhs<rhs; break;
                                    case OpCode::JumpIfLocalEqLocal: cond=lhs==rhs; break;
                                    case OpCode::JumpIfLocalNeLocal: cond=lhs!=rhs; break;
                                    default: break;
                                }
                                if(cond)
                                    frame->pc=static_cast<size_t>(ins.c);
                                NEXT();
                            }
                            op_cast:
                                if(istack.empty())
                                {
                                    error="bytecode fastint cast underflow";
                                    return false;
                                }
                                {
                                    //M1：窄类型目标按宽度截断（白名单仅 Bool/Int/Int8/Int16）
                                    const TokenType target=static_cast<TokenType>(ins.a);
                                    if(target==TokenType::Bool)
                                        istack.back()=istack.back()?1:0;
                                    else if(target==TokenType::Int8)
                                        istack.back()=static_cast<int8_t>(istack.back());
                                    else if(target==TokenType::Int16)
                                        istack.back()=static_cast<int16_t>(istack.back());
                                }
                                NEXT();
                            op_ret:
                                if(istack.empty())
                                {
                                    error="bytecode fastint return underflow";
                                    return false;
                                }
                                {
                                    const int32_t ret=istack.back();
                                    istack.pop_back();
                                    callstack.pop_back();
                                    if(!callstack.empty())
                                    {
                                        istack.push_back(ret);
                                        frame=&callstack.back();
                                        NEXT();
                                    }
                                    last_result=AstValue::MakeInt(ret);
                                    return true;
                                }
                            op_default:
                                error="bytecode fastint unsupported opcode";
                                return false;

                            #undef NEXT
        #else
                            if(frame->pc>=frame->func->code.size())
                            {
                                error="bytecode pc out of range";
                                return false;
                            }

                            const Instruction ins=frame->func->code[frame->pc++];
                            switch(ins.op)
                            {
                                case OpCode::Nop:
                                    break;
                                case OpCode::PushConst:
                                {
                                    if(ins.a<0 || static_cast<size_t>(ins.a)>=frame->func->const_ints.size())
                                    {
                                        error="bytecode fastint const out of range";
                                        return false;
                                    }
                                    istack.push_back(frame->func->const_ints[static_cast<size_t>(ins.a)]);
                                    break;
                                }
                                case OpCode::Pop:
                                    if(istack.empty())
                                    {
                                        error="bytecode fastint pop underflow";
                                        return false;
                                    }
                                    istack.pop_back();
                                    break;
                                case OpCode::LoadLocal:
                                {
                                    const size_t index=frame->base+static_cast<size_t>(ins.a);
                                    if(index>=istack.size())
                                    {
                                        error="bytecode fastint load local out of range";
                                        return false;
                                    }
                                    istack.push_back(istack[index]);
                                    break;
                                }
                                case OpCode::StoreLocal:
                                {
                                    const size_t index=frame->base+static_cast<size_t>(ins.a);
                                    if(index>=istack.size())
                                    {
                                        error="bytecode fastint store local out of range";
                                        return false;
                                    }
                                    if(istack.empty())
                                    {
                                        error="bytecode fastint store local underflow";
                                        return false;
                                    }
                                    const int32_t v=istack.back();
                                    istack.pop_back();
                                    istack[index]=v;
                                    break;
                                }
                                case OpCode::AddLocalConst:
                                case OpCode::SubLocalConst:
                                case OpCode::MulLocalConst:
                                case OpCode::DivLocalConst:
                                case OpCode::ModLocalConst:
                                case OpCode::BitAndLocalConst:
                                case OpCode::BitOrLocalConst:
                                case OpCode::BitXorLocalConst:
                                case OpCode::ShlLocalConst:
                                case OpCode::ShrLocalConst:
                                case OpCode::AddLocalLocal:
                                case OpCode::SubLocalLocal:
                                case OpCode::MulLocalLocal:
                                case OpCode::DivLocalLocal:
                                case OpCode::ModLocalLocal:
                                case OpCode::BitAndLocalLocal:
                                case OpCode::BitOrLocalLocal:
                                case OpCode::BitXorLocalLocal:
                                case OpCode::ShlLocalLocal:
                                case OpCode::ShrLocalLocal:
                                {
                                    const size_t index=frame->base+static_cast<size_t>(ins.a);
#if HGL_BYTECODE_BOUNDS_CHECK
                                    if(index>=istack.size())
                                    {
                                        error="bytecode fastint local out of range";
                                        return false;
                                    }
#endif
                                    int32_t rhs=0;
                                    if(ins.op==OpCode::AddLocalLocal || ins.op==OpCode::SubLocalLocal
                                        || ins.op==OpCode::MulLocalLocal || ins.op==OpCode::DivLocalLocal
                                        || ins.op==OpCode::ModLocalLocal || ins.op==OpCode::BitAndLocalLocal
                                        || ins.op==OpCode::BitOrLocalLocal || ins.op==OpCode::BitXorLocalLocal
                                        || ins.op==OpCode::ShlLocalLocal || ins.op==OpCode::ShrLocalLocal)
                                    {
                                        const size_t other=frame->base+static_cast<size_t>(ins.b);
#if HGL_BYTECODE_BOUNDS_CHECK
                                        if(other>=istack.size())
                                        {
                                            error="bytecode fastint local out of range";
                                            return false;
                                        }
#endif
                                        rhs=istack[other];
                                    }
                                    else
                                    {
#if HGL_BYTECODE_BOUNDS_CHECK
                                        if(ins.b<0 || static_cast<size_t>(ins.b)>=frame->func->const_ints.size())
                                        {
                                            error="bytecode fastint const out of range";
                                            return false;
                                        }
#endif
                                        rhs=frame->func->const_ints[static_cast<size_t>(ins.b)];
                                    }

                                    switch(ins.op)
                                    {
                                        case OpCode::AddLocalConst: istack[index]=WrapAdd32(istack[index],rhs); break;
                                        case OpCode::SubLocalConst: istack[index]=WrapSub32(istack[index],rhs); break;
                                        case OpCode::MulLocalConst: istack[index]=WrapMul32(istack[index],rhs); break;
                                        case OpCode::DivLocalConst: istack[index]=Div32(istack[index],rhs); break;
                                        case OpCode::ModLocalConst: istack[index]=Mod32(istack[index],rhs); break;
                                        case OpCode::BitAndLocalConst: istack[index]&=rhs; break;
                                        case OpCode::BitOrLocalConst: istack[index]|=rhs; break;
                                        case OpCode::BitXorLocalConst: istack[index]^=rhs; break;
                                        case OpCode::ShlLocalConst: istack[index]=Shl32(istack[index],rhs); break;
                                        case OpCode::ShrLocalConst: istack[index]=Shr32(istack[index],rhs); break;
                                        case OpCode::AddLocalLocal: istack[index]=WrapAdd32(istack[index],rhs); break;
                                        case OpCode::SubLocalLocal: istack[index]=WrapSub32(istack[index],rhs); break;
                                        case OpCode::MulLocalLocal: istack[index]=WrapMul32(istack[index],rhs); break;
                                        case OpCode::DivLocalLocal: istack[index]=Div32(istack[index],rhs); break;
                                        case OpCode::ModLocalLocal: istack[index]=Mod32(istack[index],rhs); break;
                                        case OpCode::BitAndLocalLocal: istack[index]&=rhs; break;
                                        case OpCode::BitOrLocalLocal: istack[index]|=rhs; break;
                                        case OpCode::BitXorLocalLocal: istack[index]^=rhs; break;
                                        case OpCode::ShlLocalLocal: istack[index]=Shl32(istack[index],rhs); break;
                                        case OpCode::ShrLocalLocal: istack[index]=Shr32(istack[index],rhs); break;
                                        default: break;
                                    }
                                    break;
                                }
                                case OpCode::Add:
                                case OpCode::Sub:
                                case OpCode::Mul:
                                case OpCode::Div:
                                case OpCode::Mod:
                                {
                                    if(istack.size()<2)
                                    {
                                        error="bytecode fastint binary underflow";
                                        return false;
                                    }
                                    const int32_t rhs=istack.back();
                                    istack.pop_back();
                                    const int32_t lhs=istack.back();
                                    istack.pop_back();
                                    int32_t out=0;
                                    switch(ins.op)
                                    {
                                        case OpCode::Add: out=WrapAdd32(lhs,rhs); break;
                                        case OpCode::Sub: out=WrapSub32(lhs,rhs); break;
                                        case OpCode::Mul: out=WrapMul32(lhs,rhs); break;
                                        case OpCode::Div: out=Div32(lhs,rhs); break;
                                        case OpCode::Mod: out=Mod32(lhs,rhs); break;
                                        default: break;
                                    }
                                    istack.push_back(out);
                                    break;
                                }
                                case OpCode::Neg:
                                {
                                    if(istack.empty())
                                    {
                                        error="bytecode fastint neg underflow";
                                        return false;
                                    }
                                    istack.back()=WrapNeg32(istack.back());
                                    break;
                                }
                                case OpCode::Not:
                                {
                                    if(istack.empty())
                                    {
                                        error="bytecode fastint not underflow";
                                        return false;
                                    }
                                    istack.back()=!istack.back();
                                    break;
                                }
                                case OpCode::BitNot:
                                {
                                    if(istack.empty())
                                    {
                                        error="bytecode fastint bitnot underflow";
                                        return false;
                                    }
                                    istack.back()=~istack.back();
                                    break;
                                }
                                case OpCode::BitAnd:
                                case OpCode::BitOr:
                                case OpCode::BitXor:
                                case OpCode::Shl:
                                case OpCode::Shr:
                                {
                                    if(istack.size()<2)
                                    {
                                        error="bytecode fastint bitop underflow";
                                        return false;
                                    }
                                    const int32_t rhs=istack.back();
                                    istack.pop_back();
                                    const int32_t lhs=istack.back();
                                    istack.pop_back();
                                    int32_t out=0;
                                    switch(ins.op)
                                    {
                                        case OpCode::BitAnd: out=lhs & rhs; break;
                                        case OpCode::BitOr: out=lhs | rhs; break;
                                        case OpCode::BitXor: out=lhs ^ rhs; break;
                                        case OpCode::Shl: out=Shl32(lhs,rhs); break;
                                        case OpCode::Shr: out=Shr32(lhs,rhs); break;
                                        default: break;
                                    }
                                    istack.push_back(out);
                                    break;
                                }
                                case OpCode::Eq:
                                case OpCode::Ne:
                                case OpCode::Lt:
                                case OpCode::Le:
                                case OpCode::Gt:
                                case OpCode::Ge:
                                {
                                    if(istack.size()<2)
                                    {
                                        error="bytecode fastint compare underflow";
                                        return false;
                                    }
                                    const int32_t rhs=istack.back();
                                    istack.pop_back();
                                    const int32_t lhs=istack.back();
                                    istack.pop_back();
                                    int32_t out=0;
                                    switch(ins.op)
                                    {
                                        case OpCode::Eq: out=(lhs==rhs); break;
                                        case OpCode::Ne: out=(lhs!=rhs); break;
                                        case OpCode::Lt: out=(lhs<rhs); break;
                                        case OpCode::Le: out=(lhs<=rhs); break;
                                        case OpCode::Gt: out=(lhs>rhs); break;
                                        case OpCode::Ge: out=(lhs>=rhs); break;
                                        default: break;
                                    }
                                    istack.push_back(out);
                                    break;
                                }
                                case OpCode::And:
                                case OpCode::Or:
                                {
                                    if(istack.size()<2)
                                    {
                                        error="bytecode fastint logical underflow";
                                        return false;
                                    }
                                    const int32_t rhs=istack.back();
                                    istack.pop_back();
                                    const int32_t lhs=istack.back();
                                    istack.pop_back();
                                    const int32_t out=(ins.op==OpCode::And)?(lhs && rhs):(lhs || rhs);
                                    istack.push_back(out);
                                    break;
                                }
                                case OpCode::Jump:
                                {
#if HGL_BYTECODE_BOUNDS_CHECK
                                    if(ins.a<0 || static_cast<size_t>(ins.a)>=frame->func->code.size())
                                    {
                                        error="bytecode fastint jump out of range";
                                        return false;
                                    }
#endif
                                    frame->pc=static_cast<size_t>(ins.a);
                                    break;
                                }
                                case OpCode::JumpIfFalse:
                                {
                                    if(istack.empty())
                                    {
                                        error="bytecode fastint jump if false underflow";
                                        return false;
                                    }
                                    const int32_t cond=istack.back();
                                    istack.pop_back();
                                    if(!cond)
                                    {
#if HGL_BYTECODE_BOUNDS_CHECK
                                        if(ins.a<0 || static_cast<size_t>(ins.a)>=frame->func->code.size())
                                        {
                                            error="bytecode fastint jump if false out of range";
                                            return false;
                                        }
#endif
                                        frame->pc=static_cast<size_t>(ins.a);
                                    }
                                    break;
                                }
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
                                {
                                    const size_t index=frame->base+static_cast<size_t>(ins.a);
#if HGL_BYTECODE_BOUNDS_CHECK
                                    if(index>=istack.size())
                                    {
                                        error="bytecode fastint jump local out of range";
                                        return false;
                                    }
                                    if(ins.c<0 || static_cast<size_t>(ins.c)>=frame->func->code.size())
                                    {
                                        error="bytecode fastint jump out of range";
                                        return false;
                                    }
#endif
                                    const int32_t lhs=istack[index];
                                    int32_t rhs=0;
                                    if(ins.op==OpCode::JumpIfLocalGeLocal || ins.op==OpCode::JumpIfLocalGtLocal
                                        || ins.op==OpCode::JumpIfLocalLeLocal || ins.op==OpCode::JumpIfLocalLtLocal
                                        || ins.op==OpCode::JumpIfLocalEqLocal || ins.op==OpCode::JumpIfLocalNeLocal)
                                    {
                                        const size_t other=frame->base+static_cast<size_t>(ins.b);
#if HGL_BYTECODE_BOUNDS_CHECK
                                        if(other>=istack.size())
                                        {
                                            error="bytecode fastint jump local out of range";
                                            return false;
                                        }
#endif
                                        rhs=istack[other];
                                    }
                                    else
                                    {
#if HGL_BYTECODE_BOUNDS_CHECK
                                        if(ins.b<0 || static_cast<size_t>(ins.b)>=frame->func->const_ints.size())
                                        {
                                            error="bytecode fastint const out of range";
                                            return false;
                                        }
#endif
                                        rhs=frame->func->const_ints[static_cast<size_t>(ins.b)];
                                    }
                                    bool cond=false;
                                    switch(ins.op)
                                    {
                                        case OpCode::JumpIfLocalGeConst: cond=lhs>=rhs; break;
                                        case OpCode::JumpIfLocalGtConst: cond=lhs>rhs; break;
                                        case OpCode::JumpIfLocalLeConst: cond=lhs<=rhs; break;
                                        case OpCode::JumpIfLocalLtConst: cond=lhs<rhs; break;
                                        case OpCode::JumpIfLocalEqConst: cond=lhs==rhs; break;
                                        case OpCode::JumpIfLocalNeConst: cond=lhs!=rhs; break;
                                        case OpCode::JumpIfLocalGeLocal: cond=lhs>=rhs; break;
                                        case OpCode::JumpIfLocalGtLocal: cond=lhs>rhs; break;
                                        case OpCode::JumpIfLocalLeLocal: cond=lhs<=rhs; break;
                                        case OpCode::JumpIfLocalLtLocal: cond=lhs<rhs; break;
                                        case OpCode::JumpIfLocalEqLocal: cond=lhs==rhs; break;
                                        case OpCode::JumpIfLocalNeLocal: cond=lhs!=rhs; break;
                                        default: break;
                                    }
                                    if(cond)
                                        frame->pc=static_cast<size_t>(ins.c);
                                    break;
                                }
                                case OpCode::Cast:
                                {
                                    if(istack.empty())
                                    {
                                        error="bytecode fastint cast underflow";
                                        return false;
                                    }
                                    const TokenType target=static_cast<TokenType>(ins.a);
                                    if(target==TokenType::Bool)
                                        istack.back()=istack.back()?1:0;
                                    else if(target==TokenType::Int8)
                                        istack.back()=static_cast<int8_t>(istack.back());
                                    else if(target==TokenType::Int16)
                                        istack.back()=static_cast<int16_t>(istack.back());
                                    break;
                                }
                                case OpCode::Ret:
                                {
                                    if(istack.empty())
                                    {
                                        error="bytecode fastint return underflow";
                                        return false;
                                    }
                                    const int32_t ret=istack.back();
                                    istack.pop_back();
                                    callstack.pop_back();
                                    if(!callstack.empty())
                                    {
                                        istack.push_back(ret);
                                        break;
                                    }
                                    last_result=AstValue::MakeInt(ret);
                                    return true;
                                }
                                default:
                                    error="bytecode fastint unsupported opcode";
                                    return false;
                            }
        #endif
                }

                return error.empty();
            }
        }

        if(func.fast_float)
        {
            bool args_ok=true;
            bool use_double_result=func.fast_double;
            for(const AstValue &v:args)
            {
                switch(v.type)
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
                        break;
                    default:
                        args_ok=false;
                        break;
                }
                if(v.type==TokenType::Double)
                    use_double_result=true;
                if(!args_ok)
                    break;
            }

            if(args_ok)
            {
                std::vector<double> fstack;
                fstack.reserve(static_cast<size_t>(func.local_count)+args.size()+16);
                callstack.reserve(16);

                const size_t base=fstack.size();
                for(const AstValue &v:args)
                    fstack.push_back(v.ToDouble());

                if(func.local_count>func.param_count)
                {
                    const size_t extra=static_cast<size_t>(func.local_count-func.param_count);
                    fstack.resize(fstack.size()+extra,0.0);
                }

                callstack.push_back(Frame{&func,0,base});

                while(!callstack.empty())
                {
                    Frame &frame=callstack.back();
                    if(!frame.func)
                    {
                        error="bytecode missing frame function";
                        return false;
                    }

                    if(frame.pc>=frame.func->code.size())
                    {
                        error="bytecode pc out of range";
                        return false;
                    }

                    const Instruction ins=frame.func->code[frame.pc++];
                    switch(ins.op)
                    {
                        case OpCode::Nop:
                            break;
                        case OpCode::PushConst:
                        {
                            if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->const_floats.size())
                            {
                                error="bytecode fastfloat const out of range";
                                return false;
                            }
                            fstack.push_back(frame.func->const_floats[static_cast<size_t>(ins.a)]);
                            break;
                        }
                        case OpCode::Pop:
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat pop underflow";
                                return false;
                            }
                            fstack.pop_back();
                            break;
                        case OpCode::LoadLocal:
                        {
                            const size_t index=frame.base+static_cast<size_t>(ins.a);
#if HGL_BYTECODE_BOUNDS_CHECK
                            if(index>=fstack.size())
                            {
                                error="bytecode fastfloat load local out of range";
                                return false;
                            }
#endif
                            fstack.push_back(fstack[index]);
                            break;
                        }
                        case OpCode::StoreLocal:
                        {
                            const size_t index=frame.base+static_cast<size_t>(ins.a);
#if HGL_BYTECODE_BOUNDS_CHECK
                            if(index>=fstack.size())
                            {
                                error="bytecode fastfloat store local out of range";
                                return false;
                            }
#endif
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat store local underflow";
                                return false;
                            }
                            const double v=fstack.back();
                            fstack.pop_back();
                            fstack[index]=v;
                            break;
                        }
                        case OpCode::AddLocalConst:
                        case OpCode::SubLocalConst:
                        case OpCode::MulLocalConst:
                        case OpCode::DivLocalConst:
                        case OpCode::ModLocalConst:
                        case OpCode::AddLocalLocal:
                        case OpCode::SubLocalLocal:
                        case OpCode::MulLocalLocal:
                        case OpCode::DivLocalLocal:
                        case OpCode::ModLocalLocal:
                        {
                            const size_t index=frame.base+static_cast<size_t>(ins.a);
#if HGL_BYTECODE_BOUNDS_CHECK
                            if(index>=fstack.size())
                            {
                                error="bytecode fastfloat local out of range";
                                return false;
                            }
#endif
                            double rhs=0.0;
                            if(ins.op==OpCode::AddLocalLocal || ins.op==OpCode::SubLocalLocal
                                || ins.op==OpCode::MulLocalLocal || ins.op==OpCode::DivLocalLocal
                                || ins.op==OpCode::ModLocalLocal)
                            {
                                const size_t other=frame.base+static_cast<size_t>(ins.b);
#if HGL_BYTECODE_BOUNDS_CHECK
                                if(other>=fstack.size())
                                {
                                    error="bytecode fastfloat local out of range";
                                    return false;
                                }
#endif
                                rhs=fstack[other];
                            }
                            else
                            {
#if HGL_BYTECODE_BOUNDS_CHECK
                                if(ins.b<0 || static_cast<size_t>(ins.b)>=frame.func->const_floats.size())
                                {
                                    error="bytecode fastfloat const out of range";
                                    return false;
                                }
#endif
                                rhs=frame.func->const_floats[static_cast<size_t>(ins.b)];
                            }

                            switch(ins.op)
                            {
                                case OpCode::AddLocalConst: fstack[index]+=rhs; break;
                                case OpCode::SubLocalConst: fstack[index]-=rhs; break;
                                case OpCode::MulLocalConst: fstack[index]*=rhs; break;
                                case OpCode::DivLocalConst: fstack[index]=(rhs!=0.0?fstack[index]/rhs:0.0); break;
                                case OpCode::ModLocalConst: fstack[index]=(rhs!=0.0?std::fmod(fstack[index],rhs):0.0); break;
                                case OpCode::AddLocalLocal: fstack[index]+=rhs; break;
                                case OpCode::SubLocalLocal: fstack[index]-=rhs; break;
                                case OpCode::MulLocalLocal: fstack[index]*=rhs; break;
                                case OpCode::DivLocalLocal: fstack[index]=(rhs!=0.0?fstack[index]/rhs:0.0); break;
                                case OpCode::ModLocalLocal: fstack[index]=(rhs!=0.0?std::fmod(fstack[index],rhs):0.0); break;
                                default: break;
                            }
                            break;
                        }
                        case OpCode::Add:
                        case OpCode::Sub:
                        case OpCode::Mul:
                        case OpCode::Div:
                        case OpCode::Mod:
                        {
                            if(fstack.size()<2)
                            {
                                error="bytecode fastfloat binary underflow";
                                return false;
                            }
                            const double rhs=fstack.back();
                            fstack.pop_back();
                            const double lhs=fstack.back();
                            fstack.pop_back();
                            double out=0.0;
                            switch(ins.op)
                            {
                                case OpCode::Add: out=lhs+rhs; break;
                                case OpCode::Sub: out=lhs-rhs; break;
                                case OpCode::Mul: out=lhs*rhs; break;
                                case OpCode::Div: out=(rhs!=0.0?lhs/rhs:0.0); break;
                                case OpCode::Mod: out=(rhs!=0.0?std::fmod(lhs,rhs):0.0); break;
                                default: break;
                            }
                            fstack.push_back(out);
                            break;
                        }
                        case OpCode::Neg:
                        {
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat neg underflow";
                                return false;
                            }
                            fstack.back()=-fstack.back();
                            break;
                        }
                        case OpCode::Not:
                        {
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat not underflow";
                                return false;
                            }
                            fstack.back()=(fstack.back()!=0.0)?0.0:1.0;
                            break;
                        }
                        case OpCode::Eq:
                        case OpCode::Ne:
                        case OpCode::Lt:
                        case OpCode::Le:
                        case OpCode::Gt:
                        case OpCode::Ge:
                        {
                            if(fstack.size()<2)
                            {
                                error="bytecode fastfloat compare underflow";
                                return false;
                            }
                            const double rhs=fstack.back();
                            fstack.pop_back();
                            const double lhs=fstack.back();
                            fstack.pop_back();
                            bool out=false;
                            switch(ins.op)
                            {
                                case OpCode::Eq: out=(lhs==rhs); break;
                                case OpCode::Ne: out=(lhs!=rhs); break;
                                case OpCode::Lt: out=(lhs<rhs); break;
                                case OpCode::Le: out=(lhs<=rhs); break;
                                case OpCode::Gt: out=(lhs>rhs); break;
                                case OpCode::Ge: out=(lhs>=rhs); break;
                                default: break;
                            }
                            fstack.push_back(out?1.0:0.0);
                            break;
                        }
                        case OpCode::And:
                        case OpCode::Or:
                        {
                            if(fstack.size()<2)
                            {
                                error="bytecode fastfloat logical underflow";
                                return false;
                            }
                            const double rhs=fstack.back();
                            fstack.pop_back();
                            const double lhs=fstack.back();
                            fstack.pop_back();
                            const bool out=(ins.op==OpCode::And)?(lhs!=0.0 && rhs!=0.0):(lhs!=0.0 || rhs!=0.0);
                            fstack.push_back(out?1.0:0.0);
                            break;
                        }
                        case OpCode::Jump:
                        {
#if HGL_BYTECODE_BOUNDS_CHECK
                            if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->code.size())
                            {
                                error="bytecode fastfloat jump out of range";
                                return false;
                            }
#endif
                            frame.pc=static_cast<size_t>(ins.a);
                            break;
                        }
                        case OpCode::JumpIfFalse:
                        {
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat jump if false underflow";
                                return false;
                            }
                            const double cond=fstack.back();
                            fstack.pop_back();
                            if(cond==0.0)
                            {
#if HGL_BYTECODE_BOUNDS_CHECK
                                if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->code.size())
                                {
                                    error="bytecode fastfloat jump if false out of range";
                                    return false;
                                }
#endif
                                frame.pc=static_cast<size_t>(ins.a);
                            }
                            break;
                        }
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
                        {
                            const size_t index=frame.base+static_cast<size_t>(ins.a);
#if HGL_BYTECODE_BOUNDS_CHECK
                            if(index>=fstack.size())
                            {
                                error="bytecode fastfloat jump local out of range";
                                return false;
                            }
                            if(ins.c<0 || static_cast<size_t>(ins.c)>=frame.func->code.size())
                            {
                                error="bytecode fastfloat jump out of range";
                                return false;
                            }
#endif
                            const double lhs=fstack[index];
                            double rhs=0.0;
                            if(ins.op==OpCode::JumpIfLocalGeLocal || ins.op==OpCode::JumpIfLocalGtLocal
                                || ins.op==OpCode::JumpIfLocalLeLocal || ins.op==OpCode::JumpIfLocalLtLocal
                                || ins.op==OpCode::JumpIfLocalEqLocal || ins.op==OpCode::JumpIfLocalNeLocal)
                            {
                                const size_t other=frame.base+static_cast<size_t>(ins.b);
#if HGL_BYTECODE_BOUNDS_CHECK
                                if(other>=fstack.size())
                                {
                                    error="bytecode fastfloat jump local out of range";
                                    return false;
                                }
#endif
                                rhs=fstack[other];
                            }
                            else
                            {
#if HGL_BYTECODE_BOUNDS_CHECK
                                if(ins.b<0 || static_cast<size_t>(ins.b)>=frame.func->const_floats.size())
                                {
                                    error="bytecode fastfloat const out of range";
                                    return false;
                                }
#endif
                                rhs=frame.func->const_floats[static_cast<size_t>(ins.b)];
                            }
                            bool cond=false;
                            switch(ins.op)
                            {
                                case OpCode::JumpIfLocalGeConst: cond=lhs>=rhs; break;
                                case OpCode::JumpIfLocalGtConst: cond=lhs>rhs; break;
                                case OpCode::JumpIfLocalLeConst: cond=lhs<=rhs; break;
                                case OpCode::JumpIfLocalLtConst: cond=lhs<rhs; break;
                                case OpCode::JumpIfLocalEqConst: cond=lhs==rhs; break;
                                case OpCode::JumpIfLocalNeConst: cond=lhs!=rhs; break;
                                case OpCode::JumpIfLocalGeLocal: cond=lhs>=rhs; break;
                                case OpCode::JumpIfLocalGtLocal: cond=lhs>rhs; break;
                                case OpCode::JumpIfLocalLeLocal: cond=lhs<=rhs; break;
                                case OpCode::JumpIfLocalLtLocal: cond=lhs<rhs; break;
                                case OpCode::JumpIfLocalEqLocal: cond=lhs==rhs; break;
                                case OpCode::JumpIfLocalNeLocal: cond=lhs!=rhs; break;
                                default: break;
                            }
                            if(cond)
                                frame.pc=static_cast<size_t>(ins.c);
                            break;
                        }
                        case OpCode::Cast:
                        {
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat cast underflow";
                                return false;
                            }
                            const TokenType target=static_cast<TokenType>(ins.a);
                            if(target==TokenType::Bool)
                                fstack.back()=(fstack.back()!=0.0)?1.0:0.0;
                            else if(target==TokenType::Float)
                                fstack.back()=static_cast<float>(fstack.back());
                            else if(target==TokenType::Double)
                                fstack.back()=fstack.back();
                            else
                            {
                                error="bytecode fastfloat unsupported cast";
                                return false;
                            }
                            break;
                        }
                        case OpCode::Ret:
                        {
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat return underflow";
                                return false;
                            }
                            const double ret=fstack.back();
                            fstack.pop_back();
                            callstack.pop_back();
                            if(!callstack.empty())
                            {
                                fstack.push_back(ret);
                                break;
                            }
                            if(use_double_result)
                                last_result=AstValue::MakeDouble(ret);
                            else
                                last_result=AstValue::MakeFloat(static_cast<float>(ret));
                            return true;
                        }
                        default:
                            error="bytecode fastfloat unsupported opcode";
                            return false;
                    }
                }

                return error.empty();
            }
        }

        const size_t reserve_size=static_cast<size_t>(func.local_count)+args.size()+16;
        value_stack.reserve(reserve_size);
        callstack.reserve(16);
        arg_buffer.reserve(8);

        const size_t base=value_stack.size();
        for(const AstValue &v:args)
            value_stack.push_back(v);

        if(func.local_count>func.param_count)
        {
            const size_t extra=static_cast<size_t>(func.local_count-func.param_count);
            for(size_t i=0;i<extra;++i)
                value_stack.push_back(AstValue::MakeVoid());
        }

        callstack.push_back(Frame{&func,0,base});

        while(!callstack.empty())
        {
            if(!Step())
                break;
        }

        return error.empty();
    }

    bool BytecodeVM::Step()
    {
        if(callstack.empty())
            return false;

        Frame &frame=callstack.back();
        if(!frame.func)
        {
            error="bytecode missing frame function";
            return false;
        }

        if(frame.pc>=frame.func->code.size())
        {
            error="bytecode pc out of range";
            return false;
        }

        const Instruction ins=frame.func->code[frame.pc++];

        switch(ins.op)
        {
            case OpCode::Nop:
                return true;

            case OpCode::PushConst:
            {
                if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->constants.size())
                {
                    error="bytecode constant out of range";
                    return false;
                }
                value_stack.push_back(frame.func->constants[static_cast<size_t>(ins.a)]);
                return true;
            }

            case OpCode::Pop:
            {
                bool ok=false;
                PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode pop underflow";
                    return false;
                }
                return true;
            }

            case OpCode::LoadLocal:
            {
                const size_t index=frame.base+static_cast<size_t>(ins.a);
                if(index>=value_stack.size())
                {
                    error="bytecode load local out of range";
                    return false;
                }
                value_stack.push_back(value_stack[index]);
                return true;
            }

            case OpCode::StoreLocal:
            {
                const size_t index=frame.base+static_cast<size_t>(ins.a);
                if(index>=value_stack.size())
                {
                    error="bytecode store local out of range";
                    return false;
                }
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode store local underflow";
                    return false;
                }
                value_stack[index]=std::move(v);
                return true;
            }

            case OpCode::LoadGlobal:
            {
                if(!module || ins.a<0 || static_cast<size_t>(ins.a)>=module->GetGlobals().size())
                {
                    error="bytecode load global out of range";
                    return false;
                }
                EnsureGlobals();
                const GlobalDef &gd=module->GetGlobals()[static_cast<size_t>(ins.a)];
                void *addr=module->GetGlobalAddress(gd.qualified_name);
                if(addr)
                {
                    AstValue v;
                    if(!ReadHostGlobal(gd.type,addr,v))
                    {
                        error="bytecode host-bound global type unsupported: "+gd.qualified_name;
                        return false;
                    }
                    value_stack.push_back(std::move(v));
                }
                else
                    value_stack.push_back(global_values[static_cast<size_t>(ins.a)]);
                return true;
            }

            case OpCode::StoreGlobal:
            {
                if(!module || ins.a<0 || static_cast<size_t>(ins.a)>=module->GetGlobals().size())
                {
                    error="bytecode store global out of range";
                    return false;
                }
                EnsureGlobals();
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode store global underflow";
                    return false;
                }
                const GlobalDef &gd=module->GetGlobals()[static_cast<size_t>(ins.a)];
                void *addr=module->GetGlobalAddress(gd.qualified_name);
                if(addr)
                {
                    if(!WriteHostGlobal(gd.type,addr,v))
                    {
                        error="bytecode host-bound global type unsupported: "+gd.qualified_name;
                        return false;
                    }
                }
                else
                    global_values[static_cast<size_t>(ins.a)]=CastToType(v,gd.type);
                return true;
            }
            case OpCode::AddLocalConst:
            case OpCode::SubLocalConst:
            case OpCode::MulLocalConst:
            case OpCode::DivLocalConst:
            case OpCode::ModLocalConst:
            case OpCode::BitAndLocalConst:
            case OpCode::BitOrLocalConst:
            case OpCode::BitXorLocalConst:
            case OpCode::ShlLocalConst:
            case OpCode::ShrLocalConst:
            case OpCode::AddLocalLocal:
            case OpCode::SubLocalLocal:
            case OpCode::MulLocalLocal:
            case OpCode::DivLocalLocal:
            case OpCode::ModLocalLocal:
            case OpCode::BitAndLocalLocal:
            case OpCode::BitOrLocalLocal:
            case OpCode::BitXorLocalLocal:
            case OpCode::ShlLocalLocal:
            case OpCode::ShrLocalLocal:
            {
                const size_t index=frame.base+static_cast<size_t>(ins.a);
                if(index>=value_stack.size())
                {
                    error="bytecode add/sub local out of range";
                    return false;
                }
                //注意：*LocalLocal 的 ins.b 是局部下标，不能按常量下标校验；
                //else 分支（*LocalConst）内已有正确的常量范围检查
                AstValue lhs=value_stack[index];
                AstValue rhs;
                if(ins.op==OpCode::AddLocalLocal || ins.op==OpCode::SubLocalLocal
                    || ins.op==OpCode::MulLocalLocal || ins.op==OpCode::DivLocalLocal
                    || ins.op==OpCode::ModLocalLocal || ins.op==OpCode::BitAndLocalLocal
                    || ins.op==OpCode::BitOrLocalLocal || ins.op==OpCode::BitXorLocalLocal
                    || ins.op==OpCode::ShlLocalLocal || ins.op==OpCode::ShrLocalLocal)
                {
                    const size_t other=frame.base+static_cast<size_t>(ins.b);
                    if(other>=value_stack.size())
                    {
                        error="bytecode local out of range";
                        return false;
                    }
                    rhs=value_stack[other];
                }
                else
                {
                    if(ins.b<0 || static_cast<size_t>(ins.b)>=frame.func->constants.size())
                    {
                        error="bytecode const out of range";
                        return false;
                    }
                    rhs=frame.func->constants[static_cast<size_t>(ins.b)];
                }
                OpCode op=OpCode::Add;
                switch(ins.op)
                {
                    case OpCode::AddLocalConst: op=OpCode::Add; break;
                    case OpCode::SubLocalConst: op=OpCode::Sub; break;
                    case OpCode::MulLocalConst: op=OpCode::Mul; break;
                    case OpCode::DivLocalConst: op=OpCode::Div; break;
                    case OpCode::ModLocalConst: op=OpCode::Mod; break;
                    case OpCode::BitAndLocalConst: op=OpCode::BitAnd; break;
                    case OpCode::BitOrLocalConst: op=OpCode::BitOr; break;
                    case OpCode::BitXorLocalConst: op=OpCode::BitXor; break;
                    case OpCode::ShlLocalConst: op=OpCode::Shl; break;
                    case OpCode::ShrLocalConst: op=OpCode::Shr; break;
                    case OpCode::AddLocalLocal: op=OpCode::Add; break;
                    case OpCode::SubLocalLocal: op=OpCode::Sub; break;
                    case OpCode::MulLocalLocal: op=OpCode::Mul; break;
                    case OpCode::DivLocalLocal: op=OpCode::Div; break;
                    case OpCode::ModLocalLocal: op=OpCode::Mod; break;
                    case OpCode::BitAndLocalLocal: op=OpCode::BitAnd; break;
                    case OpCode::BitOrLocalLocal: op=OpCode::BitOr; break;
                    case OpCode::BitXorLocalLocal: op=OpCode::BitXor; break;
                    case OpCode::ShlLocalLocal: op=OpCode::Shl; break;
                    case OpCode::ShrLocalLocal: op=OpCode::Shr; break;
                    default: break;
                }
                AstValue out;
                if(op==OpCode::Add)
                {
                    if(!StrictAdd(lhs,rhs,out,error))
                        return false;
                }
                else
                {
                    out=BinaryNumeric(lhs,rhs,op);
                }
                value_stack[index]=std::move(out);
                return true;
            }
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
            {
                const size_t index=frame.base+static_cast<size_t>(ins.a);
                if(index>=value_stack.size())
                {
                    error="bytecode jump local out of range";
                    return false;
                }
                if(ins.c<0 || static_cast<size_t>(ins.c)>=frame.func->code.size())
                {
                    error="bytecode jump out of range";
                    return false;
                }
                const AstValue &lhs=value_stack[index];
                AstValue rhs;
                if(ins.op==OpCode::JumpIfLocalGeLocal || ins.op==OpCode::JumpIfLocalGtLocal
                    || ins.op==OpCode::JumpIfLocalLeLocal || ins.op==OpCode::JumpIfLocalLtLocal
                    || ins.op==OpCode::JumpIfLocalEqLocal || ins.op==OpCode::JumpIfLocalNeLocal)
                {
                    const size_t other=frame.base+static_cast<size_t>(ins.b);
                    if(other>=value_stack.size())
                    {
                        error="bytecode local out of range";
                        return false;
                    }
                    rhs=value_stack[other];
                }
                else
                {
                    if(ins.b<0 || static_cast<size_t>(ins.b)>=frame.func->constants.size())
                    {
                        error="bytecode const out of range";
                        return false;
                    }
                    rhs=frame.func->constants[static_cast<size_t>(ins.b)];
                }
                bool cond=false;
                if(lhs.type==TokenType::Int64 || lhs.type==TokenType::UInt64
                    || rhs.type==TokenType::Int64 || rhs.type==TokenType::UInt64
                    || lhs.type==TokenType::String || rhs.type==TokenType::String)
                {
                    //64 位操作数按原生宽度比较，避免 double 舍入（>2^53 失真）；
                    //string 操作数走 CompareValues（字典序/混合类型受控错误，M2/M3）
                    OpCode cmp=OpCode::Eq;
                    switch(ins.op)
                    {
                        case OpCode::JumpIfLocalGeConst: case OpCode::JumpIfLocalGeLocal: cmp=OpCode::Ge; break;
                        case OpCode::JumpIfLocalGtConst: case OpCode::JumpIfLocalGtLocal: cmp=OpCode::Gt; break;
                        case OpCode::JumpIfLocalLeConst: case OpCode::JumpIfLocalLeLocal: cmp=OpCode::Le; break;
                        case OpCode::JumpIfLocalLtConst: case OpCode::JumpIfLocalLtLocal: cmp=OpCode::Lt; break;
                        case OpCode::JumpIfLocalEqConst: case OpCode::JumpIfLocalEqLocal: cmp=OpCode::Eq; break;
                        case OpCode::JumpIfLocalNeConst: case OpCode::JumpIfLocalNeLocal: cmp=OpCode::Ne; break;
                        default: break;
                    }
                    const AstValue cv=CompareValues(lhs,rhs,cmp,error);
                    if(!error.empty())
                        return false;
                    cond=cv.ToBool();
                }
                else
                {
                    const double lv=lhs.ToDouble();
                    const double rv=rhs.ToDouble();
                    switch(ins.op)
                    {
                        case OpCode::JumpIfLocalGeConst: cond=lv>=rv; break;
                        case OpCode::JumpIfLocalGtConst: cond=lv>rv; break;
                        case OpCode::JumpIfLocalLeConst: cond=lv<=rv; break;
                        case OpCode::JumpIfLocalLtConst: cond=lv<rv; break;
                        case OpCode::JumpIfLocalEqConst: cond=lv==rv; break;
                        case OpCode::JumpIfLocalNeConst: cond=lv!=rv; break;
                        case OpCode::JumpIfLocalGeLocal: cond=lv>=rv; break;
                        case OpCode::JumpIfLocalGtLocal: cond=lv>rv; break;
                        case OpCode::JumpIfLocalLeLocal: cond=lv<=rv; break;
                        case OpCode::JumpIfLocalLtLocal: cond=lv<rv; break;
                        case OpCode::JumpIfLocalEqLocal: cond=lv==rv; break;
                        case OpCode::JumpIfLocalNeLocal: cond=lv!=rv; break;
                        default: break;
                    }
                }
                if(cond)
                    frame.pc=static_cast<size_t>(ins.c);
                return true;
            }

            case OpCode::Cast:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode cast underflow";
                    return false;
                }
                value_stack.push_back(CastToType(v,static_cast<TokenType>(ins.a)));
                return true;
            }

            case OpCode::Add:
            case OpCode::Sub:
            case OpCode::Mul:
            case OpCode::Div:
            case OpCode::Mod:
            {
                bool ok=false;
                AstValue rhs=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode binary op underflow";
                    return false;
                }
                AstValue lhs=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode binary op underflow";
                    return false;
                }

                if(ins.op==OpCode::Add)
                {
                    AstValue out;
                    if(!StrictAdd(lhs,rhs,out,error))
                        return false;
                    value_stack.push_back(std::move(out));
                    return true;
                }

                value_stack.push_back(BinaryNumeric(lhs,rhs,ins.op));
                return true;
            }

            case OpCode::Neg:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode neg underflow";
                    return false;
                }
                if(v.type==TokenType::Double)
                    value_stack.push_back(AstValue::MakeDouble(-v.ToDouble()));
                else if(v.type==TokenType::Float)
                    value_stack.push_back(AstValue::MakeFloat(-v.ToFloat()));
                else if(v.type==TokenType::Int64)
                    value_stack.push_back(AstValue::MakeInt64(WrapNeg64(v.ToInt64())));
                else if(v.type==TokenType::UInt64)
                    value_stack.push_back(AstValue::MakeInt64(WrapNeg64(static_cast<int64_t>(v.ToUInt64()))));
                else
                    value_stack.push_back(AstValue::MakeInt(WrapNeg32(v.ToInt())));
                return true;
            }

            case OpCode::Not:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode not underflow";
                    return false;
                }
                value_stack.push_back(AstValue::MakeBool(!v.ToBool()));
                return true;
            }

            case OpCode::BitNot:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode bitnot underflow";
                    return false;
                }
                if(v.type==TokenType::Int64)
                    value_stack.push_back(AstValue::MakeInt64(~v.ToInt64()));
                else if(v.type==TokenType::UInt64)
                    value_stack.push_back(AstValue::MakeUInt64(~v.ToUInt64()));
                else
                    value_stack.push_back(AstValue::MakeInt(~v.ToInt()));
                return true;
            }

            case OpCode::BitAnd:
            case OpCode::BitOr:
            case OpCode::BitXor:
            case OpCode::Shl:
            case OpCode::Shr:
            {
                bool ok=false;
                AstValue rhs=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode bit op underflow";
                    return false;
                }
                AstValue lhs=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode bit op underflow";
                    return false;
                }
                value_stack.push_back(BinaryNumeric(lhs,rhs,ins.op));
                return true;
            }

            case OpCode::Eq:
            case OpCode::Ne:
            case OpCode::Lt:
            case OpCode::Le:
            case OpCode::Gt:
            case OpCode::Ge:
            {
                bool ok=false;
                AstValue rhs=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode compare underflow";
                    return false;
                }
                AstValue lhs=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode compare underflow";
                    return false;
                }
                AstValue cv=CompareValues(lhs,rhs,ins.op,error);
                if(!error.empty())
                    return false;
                value_stack.push_back(std::move(cv));
                return true;
            }

            case OpCode::And:
            case OpCode::Or:
            {
                bool ok=false;
                AstValue rhs=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode logical op underflow";
                    return false;
                }
                AstValue lhs=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode logical op underflow";
                    return false;
                }
                const bool a=lhs.ToBool();
                const bool b=rhs.ToBool();
                value_stack.push_back(AstValue::MakeBool(ins.op==OpCode::And ? (a && b) : (a || b)));
                return true;
            }

            case OpCode::Jump:
            {
                if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->code.size())
                {
                    error="bytecode jump out of range";
                    return false;
                }
                frame.pc=static_cast<size_t>(ins.a);
                return true;
            }

            case OpCode::JumpIfFalse:
            {
                bool ok=false;
                AstValue cond=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode jump if false underflow";
                    return false;
                }
                if(!cond.ToBool())
                {
                    if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->code.size())
                    {
                        error="bytecode jump if false out of range";
                        return false;
                    }
                    frame.pc=static_cast<size_t>(ins.a);
                }
                return true;
            }

            case OpCode::CallNative:
            {
                if(!module)
                {
                    error="bytecode module not set";
                    return false;
                }
                if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->constants.size())
                {
                    error="bytecode call native constant out of range";
                    return false;
                }
                const AstValue &name_value=frame.func->constants[static_cast<size_t>(ins.a)];
                const std::string name=name_value.ToString();

                //内建数值→字符串转换：保留包 "$builtin::"，无需绑定/宿主，优先于惰性绑定表。
                if(name.compare(0,10,"$builtin::")==0)
                {
                    if(ins.b!=1 || value_stack.empty())
                    {
                        error="bytecode builtin conversion expects exactly 1 argument: "+name;
                        return false;
                    }
                    bool ok=false;
                    AstValue arg=PopValue(value_stack,ok);
                    if(!ok)
                    {
                        error="bytecode builtin conversion arg underflow";
                        return false;
                    }
                    AstValue out;
                    if(!CallBuiltinConversion(name.substr(10),arg,out,error))
                        return false;
                    value_stack.push_back(std::move(out));
                    return true;
                }

                // 惰性绑定表优先；其次回退宿主 FuncMap（兼容旧 MapFunc 路径）。
                FuncMap *map=module->GetNativeBinding(name);
                if(!map && module->GetHostModule())
                    map=module->GetHostModule()->GetFuncMap(name);
                if(!map)
                {
                    error="bytecode unbound native function: "+name;
                    return false;
                }

                const int argc=ins.b;
                if(argc<0 || static_cast<size_t>(argc)>value_stack.size())
                {
                    error="bytecode call native arg count";
                    return false;
                }

                arg_buffer.resize(static_cast<size_t>(argc));
                for(int i=argc-1;i>=0;--i)
                {
                    bool ok=false;
                    arg_buffer[static_cast<size_t>(i)]=PopValue(value_stack,ok);
                    if(!ok)
                    {
                        error="bytecode call native arg underflow";
                        return false;
                    }
                }

                AstValue out;
                if(!CallNativeFunc(map,arg_buffer,string_list,out))
                {
                    error="bytecode call native failed: "+name;
                    return false;
                }

                // 瞬态实参缓冲在调用完成后即清空：保证指令边界保存点不变量（阶段10）。
                arg_buffer.clear();
                string_list.clear();

                value_stack.push_back(std::move(out));
                return true;
            }

            case OpCode::CallFunc:
            {
                if(!module)
                {
                    error="bytecode module not set";
                    return false;
                }
                if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->constants.size())
                {
                    error="bytecode call func constant out of range";
                    return false;
                }
                const AstValue &name_value=frame.func->constants[static_cast<size_t>(ins.a)];
                const std::string name=name_value.ToString();
                BytecodeFunction *callee=module->GetFunction(name);
                if(!callee)
                {
                    error="bytecode function not found: "+name;
                    return false;
                }

                const int argc=ins.b;
                if(argc<0 || static_cast<size_t>(argc)>value_stack.size())
                {
                    error="bytecode call func arg count";
                    return false;
                }

                const size_t base=value_stack.size()-static_cast<size_t>(argc);
                if(callee->local_count>callee->param_count)
                {
                    const size_t extra=static_cast<size_t>(callee->local_count-callee->param_count);
                    value_stack.reserve(value_stack.size()+extra+8);
                    for(size_t i=0;i<extra;++i)
                        value_stack.push_back(AstValue::MakeVoid());
                }

                callstack.push_back(Frame{callee,0,base});
                return true;
            }

            case OpCode::Ret:
            {
                bool ok=false;
                AstValue ret=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode return underflow";
                    return false;
                }

                const size_t base=frame.base;
                callstack.pop_back();
                if(value_stack.size()>base)
                    value_stack.resize(base);

                if(callstack.empty())
                {
                    last_result=std::move(ret);
                    return false;
                }

                value_stack.push_back(std::move(ret));
                return true;
            }
        }

        error="bytecode unknown opcode";
        return false;
    }

    // ── 阶段10：执行状态保存/恢复 ─────────────────────────────────────────
    // DBCS v1 布局（独立于模块格式 DBCM v3）：
    //   header: magic(u32 'DBCS') + version(u32=1) + program fingerprint(u64)
    //   [1] value_stack:  count(u32) + WriteValue*
    //   [2] callstack:    count(u32) + {函数限定名(string), pc(u64), base(u64)}*
    //   [3] global_values: count(u32) + WriteValue*（脚本侧全局快照；宿主绑定全局归宿主）
    //   [4] last_result:  WriteValue
    //   [5] VMState:      u32（保存点只可能 Pause/Stop：有帧=Pause，无帧=Stop）
    //   [6] error:        string
    // 不保存：module/Frame.func 指针（按限定名重解析）、native 绑定（宿主重绑）、
    // arg_buffer/string_list（瞬态）、fast_* 标志（Deserialize 重算）。

    bool BytecodeVM::SaveState(std::vector<uint8_t> &out_data) const
    {
        namespace io=bytecode_io;

        if(!module)
            return false;

        // 保存点不变量：瞬态实参缓冲必为空（指令边界，非 native 调用中途）。
        if(!arg_buffer.empty() || !string_list.empty())
            return false;

        const uint64_t fingerprint=module->ComputeFingerprint();
        if(fingerprint==0)
            return false;

        out_data.clear();
        const uint32_t magic=0x53434244; // DBCS
        const uint32_t version=1;
        io::WriteBytes(out_data,&magic,sizeof(magic));
        io::WriteBytes(out_data,&version,sizeof(version));
        io::WriteBytes(out_data,&fingerprint,sizeof(fingerprint));

        // [1] value_stack
        const uint32_t vs_count=static_cast<uint32_t>(value_stack.size());
        io::WriteBytes(out_data,&vs_count,sizeof(vs_count));
        for(const AstValue &v:value_stack)
            if(!io::WriteValue(out_data,v))
                return false;

        // [2] callstack：指针→符号间接化，存函数限定名
        const uint32_t cs_count=static_cast<uint32_t>(callstack.size());
        io::WriteBytes(out_data,&cs_count,sizeof(cs_count));
        for(const Frame &f:callstack)
        {
            if(!f.func)
                return false;
            io::WriteString(out_data,f.func->name);
            const uint64_t pc=static_cast<uint64_t>(f.pc);
            const uint64_t base=static_cast<uint64_t>(f.base);
            io::WriteBytes(out_data,&pc,sizeof(pc));
            io::WriteBytes(out_data,&base,sizeof(base));
        }

        // [3] global_values（可能尚未惰性初始化：count=0，恢复后按需初始化）
        const uint32_t gl_count=static_cast<uint32_t>(global_values.size());
        io::WriteBytes(out_data,&gl_count,sizeof(gl_count));
        for(const AstValue &v:global_values)
            if(!io::WriteValue(out_data,v))
                return false;

        // [4] last_result
        if(!io::WriteValue(out_data,last_result))
            return false;

        // [5] VMState：保存点不变量保证不会处于 Run
        const uint32_t state=callstack.empty()?static_cast<uint32_t>(dvsStop):static_cast<uint32_t>(dvsPause);
        io::WriteBytes(out_data,&state,sizeof(state));

        // [6] error
        io::WriteString(out_data,error);
        return true;
    }

    bool BytecodeVM::LoadState(const std::vector<uint8_t> &data)
    {
        namespace io=bytecode_io;
        error.clear();

        auto fail=[&](const std::string &msg)->bool
        {
            error="bytecode state load: "+msg;
            return false;
        };

        if(!module)
            return fail("module not set");

        size_t offset=0;
        uint32_t magic=0;
        uint32_t version=0;
        uint64_t fingerprint=0;
        if(!io::ReadBytes(data,offset,&magic,sizeof(magic))
            || !io::ReadBytes(data,offset,&version,sizeof(version)))
            return fail("truncated header");
        if(magic!=0x53434244 || version!=1)
            return fail("bad magic/version");
        if(!io::ReadBytes(data,offset,&fingerprint,sizeof(fingerprint)))
            return fail("truncated fingerprint");

        // 程序一致性：状态只对同一份字节码有效（防止恢复到重编译后的不同程序）。
        const uint64_t current=module->ComputeFingerprint();
        if(current==0 || fingerprint!=current)
            return fail("program fingerprint mismatch");

        // 先解析到临时量，全部成功才提交；失败加载不破坏现有状态。
        std::vector<AstValue> new_stack;
        uint32_t vs_count=0;
        if(!io::ReadBytes(data,offset,&vs_count,sizeof(vs_count)))
            return fail("truncated value_stack count");
        new_stack.reserve(vs_count);
        for(uint32_t i=0;i<vs_count;++i)
        {
            AstValue v;
            if(!io::ReadValue(data,offset,v))
                return fail("bad value_stack entry");
            new_stack.push_back(std::move(v));
        }

        std::vector<Frame> new_callstack;
        uint32_t cs_count=0;
        if(!io::ReadBytes(data,offset,&cs_count,sizeof(cs_count)))
            return fail("truncated callstack count");
        new_callstack.reserve(cs_count);
        for(uint32_t i=0;i<cs_count;++i)
        {
            std::string name;
            uint64_t pc=0;
            uint64_t base=0;
            if(!io::ReadString(data,offset,name))
                return fail("bad frame function name");
            if(!io::ReadBytes(data,offset,&pc,sizeof(pc))
                || !io::ReadBytes(data,offset,&base,sizeof(base)))
                return fail("truncated frame");

            BytecodeFunction *func=module->GetFunction(name);   // 指针重解析
            if(!func)
                return fail("function not found: "+name);
            if(pc>=func->code.size() || base>new_stack.size())
                return fail("frame pc/base out of range: "+name);
            new_callstack.push_back(Frame{func,static_cast<size_t>(pc),static_cast<size_t>(base)});
        }

        std::vector<AstValue> new_globals;
        uint32_t gl_count=0;
        if(!io::ReadBytes(data,offset,&gl_count,sizeof(gl_count)))
            return fail("truncated global count");
        // count=0：保存时全局尚未惰性初始化，恢复后由 EnsureGlobals 按需初始化。
        if(gl_count!=0 && gl_count!=module->GetGlobals().size())
            return fail("global count mismatch");
        new_globals.reserve(gl_count);
        for(uint32_t i=0;i<gl_count;++i)
        {
            AstValue v;
            if(!io::ReadValue(data,offset,v))
                return fail("bad global entry");
            new_globals.push_back(std::move(v));
        }

        AstValue new_result;
        if(!io::ReadValue(data,offset,new_result))
            return fail("bad last_result");

        uint32_t state=0;
        if(!io::ReadBytes(data,offset,&state,sizeof(state)))
            return fail("truncated state");
        if(state>static_cast<uint32_t>(dvsStop))
            return fail("bad state value");

        std::string saved_error;
        if(!io::ReadString(data,offset,saved_error))
            return fail("bad error field");
        if(offset!=data.size())   // 尾部多余字节视为损坏
            return fail("trailing bytes");

        value_stack=std::move(new_stack);
        callstack=std::move(new_callstack);
        global_values=std::move(new_globals);
        last_result=std::move(new_result);
        error=std::move(saved_error);
        arg_buffer.clear();
        string_list.clear();
        return true;
    }
}
