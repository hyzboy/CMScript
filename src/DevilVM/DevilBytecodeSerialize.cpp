#include <hgl/devil/DevilBytecode.h>
#include "DevilBytecodeIO.h"
#include <hgl/util/hash/FNV1a.h>
#include <cstring>
#include <algorithm>

namespace hgl::devil
{
    namespace
    {
        //注意：Div 系不在 fastint 白名单内——'/' 与 AST 对齐产生 float，须走通用路径。
        bool ComputeFastInt(BytecodeFunction &func)
        {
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
        bool ComputeFastFloat(BytecodeFunction &func)
        {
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
    }//anonymous namespace（fast 白名单计算）

    // 底层读写原语：模块序列化与 VM 状态序列化（DevilBytecode.cpp）共用。
    namespace bytecode_io
    {
        void WriteBytes(std::vector<uint8_t> &out,const void *data,size_t size)
        {
            const uint8_t *ptr=static_cast<const uint8_t *>(data);
            out.insert(out.end(),ptr,ptr+size);
        }

        bool ReadBytes(const std::vector<uint8_t> &data,size_t &offset,void *out,size_t size)
        {
            //L3：减法形式防 offset+size 在 32 位 size_t 上回绕（先保证 offset 不越界）。
            if(offset>data.size() || size>data.size()-offset)
                return false;
            std::memcpy(out,data.data()+offset,size);
            offset+=size;
            return true;
        }

        bool WriteString(std::vector<uint8_t> &out,const std::string &value)
        {
            const uint32_t len=static_cast<uint32_t>(value.size());
            WriteBytes(out,&len,sizeof(len));
            if(len>0)
                WriteBytes(out,value.data(),len);
            return true;
        }

        bool ReadString(const std::vector<uint8_t> &data,size_t &offset,std::string &out_value)
        {
            uint32_t len=0;
            if(!ReadBytes(data,offset,&len,sizeof(len)))
                return false;
            if(len>data.size()-offset)   //L3：同上，减法形式防回绕
                return false;
            out_value.assign(reinterpret_cast<const char *>(data.data()+offset),len);
            offset+=len;
            return true;
        }

        bool WriteValue(std::vector<uint8_t> &out,const AstValue &value)
        {
            const int32_t type=static_cast<int32_t>(value.type);
            WriteBytes(out,&type,sizeof(type));

            switch(value.type)
            {
                case TokenType::Bool:
                {
                    const uint8_t v=value.ToBool()?1u:0u;
                    WriteBytes(out,&v,sizeof(v));
                    return true;
                }
                case TokenType::Int:
                case TokenType::Int8:
                case TokenType::Int16:
                {
                    const int32_t v=value.ToInt();
                    WriteBytes(out,&v,sizeof(v));
                    return true;
                }
                case TokenType::UInt:
                case TokenType::UInt8:
                case TokenType::UInt16:
                {
                    const uint32_t v=value.ToUInt();
                    WriteBytes(out,&v,sizeof(v));
                    return true;
                }
                case TokenType::Int64:
                {
                    const int64_t v=value.ToInt64();
                    WriteBytes(out,&v,sizeof(v));
                    return true;
                }
                case TokenType::UInt64:
                {
                    const uint64_t v=value.ToUInt64();
                    WriteBytes(out,&v,sizeof(v));
                    return true;
                }
                case TokenType::Float:
                {
                    const float v=value.ToFloat();
                    WriteBytes(out,&v,sizeof(v));
                    return true;
                }
                case TokenType::Double:
                {
                    const double v=value.ToDouble();
                    WriteBytes(out,&v,sizeof(v));
                    return true;
                }
                case TokenType::String:
                {
                    return WriteString(out,value.ToString());
                }
                case TokenType::Void:
                    return true;
                default:
                    return false;
            }
        }

        bool ReadValue(const std::vector<uint8_t> &data,size_t &offset,AstValue &out_value)
        {
            int32_t type=0;
            if(!ReadBytes(data,offset,&type,sizeof(type)))
                return false;

            const TokenType tt=static_cast<TokenType>(type);
            switch(tt)
            {
                case TokenType::Bool:
                {
                    uint8_t v=0;
                    if(!ReadBytes(data,offset,&v,sizeof(v)))
                        return false;
                    out_value=AstValue::MakeBool(v!=0);
                    return true;
                }
                case TokenType::Int:
                case TokenType::Int8:
                case TokenType::Int16:
                {
                    int32_t v=0;
                    if(!ReadBytes(data,offset,&v,sizeof(v)))
                        return false;
                    out_value=AstValue::MakeInt(v);
                    return true;
                }
                case TokenType::UInt:
                case TokenType::UInt8:
                case TokenType::UInt16:
                {
                    uint32_t v=0;
                    if(!ReadBytes(data,offset,&v,sizeof(v)))
                        return false;
                    out_value=AstValue::MakeUInt(v);
                    return true;
                }
                case TokenType::Int64:
                {
                    int64_t v=0;
                    if(!ReadBytes(data,offset,&v,sizeof(v)))
                        return false;
                    out_value=AstValue::MakeInt64(v);
                    return true;
                }
                case TokenType::UInt64:
                {
                    uint64_t v=0;
                    if(!ReadBytes(data,offset,&v,sizeof(v)))
                        return false;
                    out_value=AstValue::MakeUInt64(v);
                    return true;
                }
                case TokenType::Float:
                {
                    float v=0.0f;
                    if(!ReadBytes(data,offset,&v,sizeof(v)))
                        return false;
                    out_value=AstValue::MakeFloat(v);
                    return true;
                }
                case TokenType::Double:
                {
                    double v=0.0;
                    if(!ReadBytes(data,offset,&v,sizeof(v)))
                        return false;
                    out_value=AstValue::MakeDouble(v);
                    return true;
                }
                case TokenType::String:
                {
                    std::string s;
                    if(!ReadString(data,offset,s))
                        return false;
                    out_value=AstValue::MakeString(std::move(s));
                    return true;
                }
                case TokenType::Void:
                    out_value=AstValue::MakeVoid();
                    return true;
                default:
                    return false;
            }
        }

    }//namespace bytecode_io

    using namespace bytecode_io;   // 模块序列化沿用非限定名调用这些原语

    namespace
    {
        // 函数体编码（v2 沿用）：name/local_count/param_count/constants/code。
        //X8：返回 bool，传播 WriteString/WriteValue 失败，杜绝“返回 true 但制品损坏”。
        bool WriteFunctionBody(std::vector<uint8_t> &out,const BytecodeFunction &func)
        {
            if(!WriteString(out,func.name))
                return false;
            WriteBytes(out,&func.local_count,sizeof(func.local_count));
            WriteBytes(out,&func.param_count,sizeof(func.param_count));

            const uint32_t const_count=static_cast<uint32_t>(func.constants.size());
            WriteBytes(out,&const_count,sizeof(const_count));
            for(const AstValue &v:func.constants)
                if(!WriteValue(out,v))
                    return false;

            const uint32_t code_count=static_cast<uint32_t>(func.code.size());
            WriteBytes(out,&code_count,sizeof(code_count));
            for(const Instruction &ins:func.code)
            {
                const uint8_t op=static_cast<uint8_t>(ins.op);
                WriteBytes(out,&op,sizeof(op));
                WriteBytes(out,&ins.a,sizeof(ins.a));
                WriteBytes(out,&ins.b,sizeof(ins.b));
                WriteBytes(out,&ins.c,sizeof(ins.c));
            }
            return true;
        }

        bool ReadFunctionBody(const std::vector<uint8_t> &data,size_t &offset,BytecodeFunction &func)
        {
            if(!ReadString(data,offset,func.name))
                return false;
            if(!ReadBytes(data,offset,&func.local_count,sizeof(func.local_count)))
                return false;
            if(!ReadBytes(data,offset,&func.param_count,sizeof(func.param_count)))
                return false;

            uint32_t const_count=0;
            if(!ReadBytes(data,offset,&const_count,sizeof(const_count)))
                return false;
            if(const_count>(data.size()-offset)/4)   //X6：ReadValue 编码至少 4 字节
                return false;
            func.constants.reserve(const_count);
            for(uint32_t c=0;c<const_count;++c)
            {
                AstValue v;
                if(!ReadValue(data,offset,v))
                    return false;
                func.constants.push_back(std::move(v));
            }

            uint32_t code_count=0;
            if(!ReadBytes(data,offset,&code_count,sizeof(code_count)))
                return false;
            if(code_count>(data.size()-offset)/13)   //X6：指令编码固定 13 字节（op1+a4+b4+c4）
                return false;
            func.code.reserve(code_count);
            for(uint32_t c=0;c<code_count;++c)
            {
                uint8_t op=0;
                Instruction ins;
                if(!ReadBytes(data,offset,&op,sizeof(op)))
                    return false;
                ins.op=static_cast<OpCode>(op);
                if(!ReadBytes(data,offset,&ins.a,sizeof(ins.a)))
                    return false;
                if(!ReadBytes(data,offset,&ins.b,sizeof(ins.b)))
                    return false;
                if(!ReadBytes(data,offset,&ins.c,sizeof(ins.c)))
                    return false;
                func.code.push_back(ins);
            }
            return true;
        }

        void WriteType(std::vector<uint8_t> &out,TokenType t)
        {
            const int32_t v=static_cast<int32_t>(t);
            WriteBytes(out,&v,sizeof(v));
        }

        bool ReadType(const std::vector<uint8_t> &data,size_t &offset,TokenType &t)
        {
            int32_t v=0;
            if(!ReadBytes(data,offset,&v,sizeof(v)))
                return false;
            t=static_cast<TokenType>(v);
            return true;
        }
    }

    uint64_t BytecodeModule::ComputeFingerprint() const
    {
        // Serialize 是确定性的（函数表按名排序，段表保持加载顺序），
        // 同一份字节码经 Serialize→Deserialize→Serialize 得到相同字节。
        std::vector<uint8_t> bytes;
        if(!Serialize(bytes))
            return 0;
        return hgl::hash::FNV1aAppendBytes(hgl::hash::FNV1aInit<uint64>(),bytes.data(),bytes.size());
    }

    bool BytecodeModule::Serialize(std::vector<uint8_t> &out_data) const
    {
        out_data.clear();
        const uint32_t magic=0x4D434244; // DBCM
        const uint32_t version=3;
        const uint32_t flags=native_imports.empty()?0u:1u; // bit0=含 native 导入
        WriteBytes(out_data,&magic,sizeof(magic));
        WriteBytes(out_data,&version,sizeof(version));
        WriteBytes(out_data,&flags,sizeof(flags));

        // [1] package_table
        const uint32_t pkg_count=static_cast<uint32_t>(packages.size());
        WriteBytes(out_data,&pkg_count,sizeof(pkg_count));
        for(const PackageEntry &p:packages)
        {
            WriteString(out_data,p.name);
            WriteBytes(out_data,&p.symbol_begin,sizeof(p.symbol_begin));
            WriteBytes(out_data,&p.symbol_end,sizeof(p.symbol_end));
        }

        // [2] symbol_table
        const uint32_t sym_count=static_cast<uint32_t>(symbols.size());
        WriteBytes(out_data,&sym_count,sizeof(sym_count));
        for(const SymbolEntry &s:symbols)
        {
            WriteString(out_data,s.qualified_name);
            const uint8_t kind=static_cast<uint8_t>(s.kind);
            WriteBytes(out_data,&kind,sizeof(kind));
            const uint8_t pub=s.is_public?1u:0u;
            WriteBytes(out_data,&pub,sizeof(pub));
            WriteBytes(out_data,&s.package_idx,sizeof(s.package_idx));
            WriteType(out_data,s.result_type);
            const uint32_t pc=static_cast<uint32_t>(s.param_types.size());
            WriteBytes(out_data,&pc,sizeof(pc));
            for(TokenType t:s.param_types)
                WriteType(out_data,t);
            WriteBytes(out_data,&s.index,sizeof(s.index));
        }

        // [3] native_imports（签名槽；加载时实现为 null）
        const uint32_t ni_count=static_cast<uint32_t>(native_imports.size());
        WriteBytes(out_data,&ni_count,sizeof(ni_count));
        for(const NativeImport &n:native_imports)
        {
            WriteString(out_data,n.qualified_name);
            WriteType(out_data,n.result_type);
            const uint32_t pc=static_cast<uint32_t>(n.param_types.size());
            WriteBytes(out_data,&pc,sizeof(pc));
            for(TokenType t:n.param_types)
                WriteType(out_data,t);
        }

        // [4] global_table
        const uint32_t gl_count=static_cast<uint32_t>(globals.size());
        WriteBytes(out_data,&gl_count,sizeof(gl_count));
        for(const GlobalDef &g:globals)
        {
            WriteString(out_data,g.qualified_name);
            WriteType(out_data,g.type);
            if(!WriteValue(out_data,g.init_value))
                return false;
        }

        // [5] enum_table
        const uint32_t en_count=static_cast<uint32_t>(enums.size());
        WriteBytes(out_data,&en_count,sizeof(en_count));
        for(const EnumDef &e:enums)
        {
            WriteString(out_data,e.qualified_name);
            WriteType(out_data,e.underlying);
            const uint32_t mc=static_cast<uint32_t>(e.members.size());
            WriteBytes(out_data,&mc,sizeof(mc));
            for(const auto &mv:e.members)
            {
                WriteString(out_data,mv.first);
                if(!WriteValue(out_data,mv.second))
                    return false;
            }
        }

        // [6] function_table（按名排序，保证确定性序列化；函数体沿用 v2 编码）
        std::vector<const BytecodeFunction *> ordered;
        ordered.reserve(functions.size());
        for(const auto &kv:functions)
            ordered.push_back(&kv.second);
        std::sort(ordered.begin(),ordered.end(),
                  [](const BytecodeFunction *a,const BytecodeFunction *b){return a->name<b->name;});

        const uint32_t func_count=static_cast<uint32_t>(ordered.size());
        WriteBytes(out_data,&func_count,sizeof(func_count));
        for(const BytecodeFunction *func:ordered)
            if(!WriteFunctionBody(out_data,*func))   //X8：传播函数体写入失败
                return false;

        return true;
    }

    bool BytecodeModule::Deserialize(const std::vector<uint8_t> &data)
    {
        //X6：解析到临时模块，全部成功且 Verify 通过后才提交；
        //任何失败原模块（含宿主 native/全局绑定）原样保留。
        BytecodeModule tmp;
        try
        {
            size_t offset=0;
            uint32_t magic=0;
            uint32_t version=0;
            uint32_t flags=0;

            if(!ReadBytes(data,offset,&magic,sizeof(magic)))
                return false;
            if(!ReadBytes(data,offset,&version,sizeof(version)))
                return false;
            if(magic!=0x4D434244 || version!=3)   // 拒绝旧 v1/v2（不兼容）
                return false;
            if(!ReadBytes(data,offset,&flags,sizeof(flags)))
                return false;

            //X6：段计数上界 = 剩余字节 / 最小元素编码尺寸，防伪造巨量计数触发巨额 reserve。
            auto count_ok=[&](uint32_t count,size_t min_elem)->bool
            {
                return count<=(data.size()-offset)/min_elem;
            };

            // [1] package_table
            uint32_t pkg_count=0;
            if(!ReadBytes(data,offset,&pkg_count,sizeof(pkg_count)))
                return false;
            if(!count_ok(pkg_count,12))   // name(≥4)+begin(4)+end(4)
                return false;
            tmp.packages.reserve(pkg_count);
            for(uint32_t i=0;i<pkg_count;++i)
            {
                PackageEntry p;
                if(!ReadString(data,offset,p.name))
                    return false;
                if(!ReadBytes(data,offset,&p.symbol_begin,sizeof(p.symbol_begin)))
                    return false;
                if(!ReadBytes(data,offset,&p.symbol_end,sizeof(p.symbol_end)))
                    return false;
                tmp.packages.push_back(std::move(p));
            }

            // [2] symbol_table
            uint32_t sym_count=0;
            if(!ReadBytes(data,offset,&sym_count,sizeof(sym_count)))
                return false;
            if(!count_ok(sym_count,22))   // name(≥4)+kind(1)+pub(1)+pkg_idx(4)+type(4)+pc(4)+index(4)
                return false;
            tmp.symbols.reserve(sym_count);
            for(uint32_t i=0;i<sym_count;++i)
            {
                SymbolEntry s;
                if(!ReadString(data,offset,s.qualified_name))
                    return false;
                uint8_t kind=0;
                if(!ReadBytes(data,offset,&kind,sizeof(kind)))
                    return false;
                if(kind>static_cast<uint8_t>(SymbolKind::Enum))
                    return false;
                s.kind=static_cast<SymbolKind>(kind);
                uint8_t pub=0;
                if(!ReadBytes(data,offset,&pub,sizeof(pub)))
                    return false;
                s.is_public=pub!=0;
                if(!ReadBytes(data,offset,&s.package_idx,sizeof(s.package_idx)))
                    return false;
                if(!ReadType(data,offset,s.result_type))
                    return false;
                uint32_t pc=0;
                if(!ReadBytes(data,offset,&pc,sizeof(pc)))
                    return false;
                if(!count_ok(pc,4))
                    return false;
                s.param_types.reserve(pc);
                for(uint32_t k=0;k<pc;++k)
                {
                    TokenType t;
                    if(!ReadType(data,offset,t))
                        return false;
                    s.param_types.push_back(t);
                }
                if(!ReadBytes(data,offset,&s.index,sizeof(s.index)))
                    return false;
                tmp.symbols.push_back(std::move(s));
            }

            // [3] native_imports
            uint32_t ni_count=0;
            if(!ReadBytes(data,offset,&ni_count,sizeof(ni_count)))
                return false;
            if(!count_ok(ni_count,12))   // name(≥4)+type(4)+pc(4)
                return false;
            tmp.native_imports.reserve(ni_count);
            for(uint32_t i=0;i<ni_count;++i)
            {
                NativeImport n;
                if(!ReadString(data,offset,n.qualified_name))
                    return false;
                if(!ReadType(data,offset,n.result_type))
                    return false;
                uint32_t pc=0;
                if(!ReadBytes(data,offset,&pc,sizeof(pc)))
                    return false;
                if(!count_ok(pc,4))
                    return false;
                n.param_types.reserve(pc);
                for(uint32_t k=0;k<pc;++k)
                {
                    TokenType t;
                    if(!ReadType(data,offset,t))
                        return false;
                    n.param_types.push_back(t);
                }
                tmp.native_imports.push_back(std::move(n));
            }

            // [4] global_table
            uint32_t gl_count=0;
            if(!ReadBytes(data,offset,&gl_count,sizeof(gl_count)))
                return false;
            if(!count_ok(gl_count,12))   // name(≥4)+type(4)+init(≥4)
                return false;
            tmp.globals.reserve(gl_count);
            for(uint32_t i=0;i<gl_count;++i)
            {
                GlobalDef g;
                if(!ReadString(data,offset,g.qualified_name))
                    return false;
                if(!ReadType(data,offset,g.type))
                    return false;
                if(!ReadValue(data,offset,g.init_value))
                    return false;
                tmp.globals.push_back(std::move(g));
            }

            // [5] enum_table
            uint32_t en_count=0;
            if(!ReadBytes(data,offset,&en_count,sizeof(en_count)))
                return false;
            if(!count_ok(en_count,12))   // name(≥4)+underlying(4)+mc(4)
                return false;
            tmp.enums.reserve(en_count);
            for(uint32_t i=0;i<en_count;++i)
            {
                EnumDef e;
                if(!ReadString(data,offset,e.qualified_name))
                    return false;
                if(!ReadType(data,offset,e.underlying))
                    return false;
                uint32_t mc=0;
                if(!ReadBytes(data,offset,&mc,sizeof(mc)))
                    return false;
                if(!count_ok(mc,8))   // 成员名(≥4)+值(≥4)
                    return false;
                e.members.reserve(mc);
                for(uint32_t k=0;k<mc;++k)
                {
                    std::string name;
                    if(!ReadString(data,offset,name))
                        return false;
                    AstValue v;
                    if(!ReadValue(data,offset,v))
                        return false;
                    e.members.emplace_back(std::move(name),std::move(v));
                }
                tmp.enums.push_back(std::move(e));
            }

            // [6] function_table
            uint32_t func_count=0;
            if(!ReadBytes(data,offset,&func_count,sizeof(func_count)))
                return false;
            if(!count_ok(func_count,20))   // name(≥4)+local(4)+param(4)+const_count(4)+code_count(4)
                return false;
            for(uint32_t i=0;i<func_count;++i)
            {
                BytecodeFunction func;
                if(!ReadFunctionBody(data,offset,func))
                    return false;
                func.fast_int=ComputeFastInt(func);
                func.fast_float=ComputeFastFloat(func);
                if(func.name.empty() || tmp.functions.find(func.name)!=tmp.functions.end())
                    return false;
                tmp.functions.emplace(func.name,std::move(func));
            }

            if(offset!=data.size())   // 尾部多余字节视为损坏
                return false;

            std::string verr;
            if(!tmp.Verify(verr))
                return false;
        }
        catch(...)
        {
            return false;   //X6：bad_alloc/length_error 等兜底，保证 bool 契约（原模块不变）
        }

        //X6：提交——逐成员 swap 容器（拷贝/移动已禁用）；host_module 留在原模块。
        //tmp 析构时释放被替换的旧 native 绑定（FuncMap 所有权）。
        functions.swap(tmp.functions);
        packages.swap(tmp.packages);
        symbols.swap(tmp.symbols);
        native_imports.swap(tmp.native_imports);
        globals.swap(tmp.globals);
        enums.swap(tmp.enums);
        native_bindings.swap(tmp.native_bindings);
        global_bindings.swap(tmp.global_bindings);
        return true;
    }

    bool BytecodeModule::Verify(std::string &error) const
    {
        auto fail=[&](const std::string &fn,const std::string &msg)->bool
        {
            error="verify '"+fn+"': "+msg;
            return false;
        };

        // 包区间合法性
        for(const PackageEntry &p:packages)
            if(p.symbol_begin>p.symbol_end || p.symbol_end>symbols.size())
                return fail(p.name,"invalid symbol range");
        for(const SymbolEntry &s:symbols)
            if(s.package_idx>=packages.size() && !packages.empty())
                return fail(s.qualified_name,"package_idx out of range");

        // 调用目标声明集合：函数表 ∪ native 导入 ∪ 符号表。
        auto call_target_known=[&](const std::string &name)->bool
        {
            //保留包 "$builtin::" 由 VM 运行期直接分派（无需绑定/导入），恒为已知目标。
            if(name.compare(0,10,"$builtin::")==0)
                return true;
            if(functions.find(name)!=functions.end())
                return true;
            if(FindNativeImport(name))
                return true;
            if(FindSymbol(name))
                return true;
            return false;
        };

        for(const auto &kv:functions)
        {
            const BytecodeFunction &f=kv.second;
            const int32_t nc=static_cast<int32_t>(f.constants.size());
            const int32_t cc=static_cast<int32_t>(f.code.size());
            const int32_t lc=f.local_count;
            //X6：计数非负且局部覆盖参数（防 Execute reserve 把负数 cast 成巨量 size_t）。
            if(f.param_count<0 || lc<0 || lc<f.param_count)
                return fail(f.name,"invalid local/param count");

            auto const_ok=[&](int32_t idx)->bool{return idx>=0 && idx<nc;};
            auto local_ok=[&](int32_t idx)->bool{return idx>=0 && idx<lc;};
            auto jump_ok=[&](int32_t idx)->bool{return idx>=0 && idx<cc;};

            for(int32_t i=0;i<cc;++i)
            {
                const Instruction &ins=f.code[static_cast<size_t>(i)];
                switch(ins.op)
                {
                    case OpCode::PushConst:
                        if(!const_ok(ins.a))
                            return fail(f.name,"PushConst const index out of range");
                        break;
                    case OpCode::LoadLocal:
                    case OpCode::StoreLocal:
                        if(!local_ok(ins.a))
                            return fail(f.name,"local index out of range");
                        break;
                    case OpCode::Jump:
                    case OpCode::JumpIfFalse:
                        if(!jump_ok(ins.a))
                            return fail(f.name,"jump target out of range");
                        break;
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
                        if(!local_ok(ins.a) || !const_ok(ins.b))
                            return fail(f.name,"local/const index out of range");
                        break;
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
                        if(!local_ok(ins.a) || !local_ok(ins.b))
                            return fail(f.name,"local index out of range");
                        break;
                    case OpCode::JumpIfLocalGeConst:
                    case OpCode::JumpIfLocalGtConst:
                    case OpCode::JumpIfLocalLeConst:
                    case OpCode::JumpIfLocalLtConst:
                    case OpCode::JumpIfLocalEqConst:
                    case OpCode::JumpIfLocalNeConst:
                        if(!local_ok(ins.a) || !const_ok(ins.b) || !jump_ok(ins.c))
                            return fail(f.name,"local/const/jump out of range");
                        break;
                    case OpCode::JumpIfLocalGeLocal:
                    case OpCode::JumpIfLocalGtLocal:
                    case OpCode::JumpIfLocalLeLocal:
                    case OpCode::JumpIfLocalLtLocal:
                    case OpCode::JumpIfLocalEqLocal:
                    case OpCode::JumpIfLocalNeLocal:
                        if(!local_ok(ins.a) || !local_ok(ins.b) || !jump_ok(ins.c))
                            return fail(f.name,"local/jump out of range");
                        break;
                    case OpCode::CallNative:
                    case OpCode::CallFunc:
                    {
                        if(!const_ok(ins.a))
                            return fail(f.name,"call name const index out of range");
                        const AstValue &nv=f.constants[static_cast<size_t>(ins.a)];
                        if(nv.type!=TokenType::String)
                            return fail(f.name,"call name const is not a string");
                        if(ins.b<0)
                            return fail(f.name,"negative call arg count");
                        const std::string target=nv.ToString();
                        if(!call_target_known(target))
                            return fail(f.name,"call to undeclared target '"+target+"'");
                        //L2：调用目标可解析时校验参数计数（仅符号表可见的目标无法解析，跳过）。
                        if(ins.op==OpCode::CallFunc)
                        {
                            auto it=functions.find(target);
                            if(it!=functions.end() && ins.b!=it->second.param_count)
                                return fail(f.name,"call arg count mismatch for '"+target+"'");
                        }
                        else
                        {
                            const NativeImport *ni=FindNativeImport(target);
                            if(ni && ins.b!=static_cast<int32_t>(ni->param_types.size()))
                                return fail(f.name,"native call arg count mismatch for '"+target+"'");
                        }
                        break;
                    }
                    case OpCode::LoadGlobal:
                    case OpCode::StoreGlobal:
                        if(ins.a<0 || static_cast<size_t>(ins.a)>=globals.size())
                            return fail(f.name,"global index out of range");
                        break;
                    case OpCode::Cast:
                        //X6：cast 目标必须属于 CastToType 支持的类型集合（防伪造指令）。
                        switch(static_cast<TokenType>(ins.a))
                        {
                            case TokenType::Bool:
                            case TokenType::Int:
                            case TokenType::Int8:
                            case TokenType::Int16:
                            case TokenType::UInt:
                            case TokenType::UInt8:
                            case TokenType::UInt16:
                            case TokenType::Int64:
                            case TokenType::UInt64:
                            case TokenType::Float:
                            case TokenType::Double:
                            case TokenType::String:
                            case TokenType::Void:
                                break;
                            default:
                                return fail(f.name,"invalid cast type");
                        }
                        break;
                    default:
                        break;  // 其余栈算术/比较/逻辑/Nop/Pop/Ret 无下标操作数
                }
            }
        }

        error.clear();
        return true;
    }
}
