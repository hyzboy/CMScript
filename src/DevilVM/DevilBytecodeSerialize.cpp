#include <hgl/devil/DevilBytecode.h>
#include "DevilBytecodeIO.h"
#include <hgl/util/hash/FNV1a.h>
#include <cstring>
#include <algorithm>
#include "DevilFastPath.h"

namespace hgl::devil
{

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

        //L4/F19 不变量：Int8/16、UInt8/16 标签折叠为 Int/UInt 写入（ReadValue 同样折叠）。
        //阶段 2 决策后编译器不产生窄标签（窄 cast 只截断值、不细分标签），故往返无损；
        //若未来重新引入窄标签，须同步升级 DBCM 格式，不能只改此处。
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
                case TokenType::Struct:
                {
                    // 结构体句柄（u64）。DBCM 常量/全局仅允许 null 结构体（句柄 0）；
                    // 运行期实例句柄由 DBCS v2 状态序列化（S6）：heap 段按原 index/generation
                    // 精确重建槽表，句柄保持不变（无需重映射）。
                    const uint64_t h=value.ToStructHandle();
                    WriteBytes(out,&h,sizeof(h));
                    return true;
                }
                case TokenType::Array:
                case TokenType::Map:
                case TokenType::Set:
                {
                    // C2：容器句柄（u64）。DBCM 常量/全局仅允许 null 容器（句柄 0）；
                    // 运行期实例由 DBCS v3 状态序列化（C7）按原 index/generation 重建。
                    const uint64_t h=value.ToContainerHandle();
                    WriteBytes(out,&h,sizeof(h));
                    return true;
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
                case TokenType::Struct:
                {
                    uint64_t h=0;
                    if(!ReadBytes(data,offset,&h,sizeof(h)))
                        return false;
                    out_value=AstValue::MakeStruct(h);
                    return true;
                }
                case TokenType::Array:
                case TokenType::Map:
                case TokenType::Set:
                {
                    uint64_t h=0;
                    if(!ReadBytes(data,offset,&h,sizeof(h)))
                        return false;
                    out_value=(tt==TokenType::Array)?AstValue::MakeArray(h)
                             :(tt==TokenType::Map)?AstValue::MakeMap(h)
                             :AstValue::MakeSet(h);
                    return true;
                }
                case TokenType::Void:
                    out_value=AstValue::MakeVoid();
                    return true;
                default:
                    return false;
            }
        }

        // D6：DBCM 常量/全局初值/枚举值中 struct/容器句柄必须为 null（0）。
        // 运行期句柄只在进程内 SaveState/LoadState 流中合法；磁盘制品携带非零句柄
        // 即视为句柄走私（恢复后可与堆记录别名），一律拒绝。
        bool ReadValueNullHandle(const std::vector<uint8_t> &data,size_t &offset,AstValue &out_value)
        {
            if(!ReadValue(data,offset,out_value))
                return false;
            switch(out_value.type)
            {
                case TokenType::Struct:
                    if(out_value.ToStructHandle()!=0)
                        return false;
                    break;
                case TokenType::Array:
                case TokenType::Map:
                case TokenType::Set:
                    if(out_value.ToContainerHandle()!=0)
                        return false;
                    break;
                default:
                    break;
            }
            return true;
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
                if(!ReadValueNullHandle(data,offset,v))   // D6：常量句柄 null-only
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

        // v5：类型引用编码为 kind(i32)+struct_id(i32)+container_id(i32)；v4 无 container_id；v3 仅 kind。
        // 标量 struct_id=container_id=-1；Struct 用 struct_id；Array/Map/Set 用 container_id。
        void WriteType(std::vector<uint8_t> &out,const TypeRef &t)
        {
            const int32_t kind=static_cast<int32_t>(t.kind);
            WriteBytes(out,&kind,sizeof(kind));
            const int32_t sid=t.struct_id;
            WriteBytes(out,&sid,sizeof(sid));
            const int32_t cid=t.container_id;
            WriteBytes(out,&cid,sizeof(cid));
        }

        bool ReadType(const std::vector<uint8_t> &data,size_t &offset,TypeRef &t,uint32_t version)
        {
            int32_t kind=0;
            if(!ReadBytes(data,offset,&kind,sizeof(kind)))
                return false;
            t.kind=static_cast<TokenType>(kind);
            if(version>=4)
            {
                int32_t sid=-1;
                if(!ReadBytes(data,offset,&sid,sizeof(sid)))
                    return false;
                t.struct_id=sid;
            }
            else
                t.struct_id=-1;   // v3 无结构体
            if(version>=5)
            {
                int32_t cid=-1;
                if(!ReadBytes(data,offset,&cid,sizeof(cid)))
                    return false;
                t.container_id=cid;
            }
            else
                t.container_id=-1;   // v3/v4 无容器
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
        const uint32_t version=6;        // F3：新增 IterNext/IterKey 与范围 for（指令编码同 v5，仅版本标记）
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
            for(const TypeRef &t:s.param_types)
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
            for(const TypeRef &t:n.param_types)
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

        // [7] struct_table（S1/v4 新增）：结构体类型注册表，struct_id=下标。
        const uint32_t st_count=static_cast<uint32_t>(structs.size());
        WriteBytes(out_data,&st_count,sizeof(st_count));
        for(const StructDef &sd:structs)
        {
            WriteString(out_data,sd.qualified_name);
            WriteBytes(out_data,&sd.package_idx,sizeof(sd.package_idx));
            const uint8_t pub=sd.is_public?1u:0u;
            WriteBytes(out_data,&pub,sizeof(pub));
            const uint8_t sk=static_cast<uint8_t>(sd.kind);
            WriteBytes(out_data,&sk,sizeof(sk));
            WriteBytes(out_data,&sd.size,sizeof(sd.size));
            WriteBytes(out_data,&sd.align,sizeof(sd.align));
            const uint32_t fc=static_cast<uint32_t>(sd.fields.size());
            WriteBytes(out_data,&fc,sizeof(fc));
            for(const FieldDef &fd:sd.fields)
            {
                WriteString(out_data,fd.name);
                WriteType(out_data,fd.type);
                WriteBytes(out_data,&fd.offset,sizeof(fd.offset));
                WriteBytes(out_data,&fd.size,sizeof(fd.size));
            }
        }

        // [8] container_table（C1/v5 新增）：容器类型注册表，container_id=下标。
        const uint32_t ct_count=static_cast<uint32_t>(containers.size());
        WriteBytes(out_data,&ct_count,sizeof(ct_count));
        for(const ContainerTypeDef &cd:containers)
        {
            const uint8_t ck=static_cast<uint8_t>(cd.kind);
            WriteBytes(out_data,&ck,sizeof(ck));
            WriteType(out_data,cd.elem);
            WriteType(out_data,cd.key);
            WriteType(out_data,cd.value);
        }

        return true;
    }

    bool BytecodeModule::Deserialize(const std::vector<uint8_t> &data)
    {
        //X6：解析到临时模块，全部成功且 Verify 通过后才提交；
        //任何失败原模块（含宿主 native/全局绑定）原样保留。
        last_error="invalid bytecode stream";   // 诊断默认值；Verify 失败时在下方覆盖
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
            if(magic!=0x4D434244 || (version<3 || version>6))   // v3（标量）/v4（结构体）/v5（容器）/v6（范围 for）；拒绝旧 v1/v2
                return false;
            if(!ReadBytes(data,offset,&flags,sizeof(flags)))
                return false;

            // 类型引用编码宽度：v3=4(kind)，v4=8(kind+struct_id)，v5=12(+container_id)。
            // count_ok 下界须随版本调整，否则用较大下界校验旧版数据会误拒恰好填满缓冲的合法计数。
            const size_t tsz=(version>=5)?12u:((version>=4)?8u:4u);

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
            if(!count_ok(sym_count,18+tsz))   // name(≥4)+kind(1)+pub(1)+pkg_idx(4)+type(tsz)+pc(4)+index(4)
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
                if(kind>static_cast<uint8_t>(SymbolKind::Struct))
                    return false;
                s.kind=static_cast<SymbolKind>(kind);
                uint8_t pub=0;
                if(!ReadBytes(data,offset,&pub,sizeof(pub)))
                    return false;
                s.is_public=pub!=0;
                if(!ReadBytes(data,offset,&s.package_idx,sizeof(s.package_idx)))
                    return false;
                if(!ReadType(data,offset,s.result_type,version))
                    return false;
                uint32_t pc=0;
                if(!ReadBytes(data,offset,&pc,sizeof(pc)))
                    return false;
                if(!count_ok(pc,tsz))
                    return false;
                s.param_types.reserve(pc);
                for(uint32_t k=0;k<pc;++k)
                {
                    TypeRef t;
                    if(!ReadType(data,offset,t,version))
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
            if(!count_ok(ni_count,8+tsz))   // name(≥4)+type(tsz)+pc(4)
                return false;
            tmp.native_imports.reserve(ni_count);
            for(uint32_t i=0;i<ni_count;++i)
            {
                NativeImport n;
                if(!ReadString(data,offset,n.qualified_name))
                    return false;
                if(!ReadType(data,offset,n.result_type,version))
                    return false;
                uint32_t pc=0;
                if(!ReadBytes(data,offset,&pc,sizeof(pc)))
                    return false;
                if(!count_ok(pc,tsz))
                    return false;
                n.param_types.reserve(pc);
                for(uint32_t k=0;k<pc;++k)
                {
                    TypeRef t;
                    if(!ReadType(data,offset,t,version))
                        return false;
                    n.param_types.push_back(t);
                }
                tmp.native_imports.push_back(std::move(n));
            }

            // [4] global_table
            uint32_t gl_count=0;
            if(!ReadBytes(data,offset,&gl_count,sizeof(gl_count)))
                return false;
            if(!count_ok(gl_count,8+tsz))   // name(≥4)+type(tsz)+init(≥4)
                return false;
            tmp.globals.reserve(gl_count);
            for(uint32_t i=0;i<gl_count;++i)
            {
                GlobalDef g;
                if(!ReadString(data,offset,g.qualified_name))
                    return false;
                if(!ReadType(data,offset,g.type,version))
                    return false;
                if(!ReadValueNullHandle(data,offset,g.init_value))   // D6：全局初值句柄 null-only
                    return false;
                tmp.globals.push_back(std::move(g));
            }

            // [5] enum_table
            uint32_t en_count=0;
            if(!ReadBytes(data,offset,&en_count,sizeof(en_count)))
                return false;
            if(!count_ok(en_count,8+tsz))   // name(≥4)+underlying(tsz)+mc(4)
                return false;
            tmp.enums.reserve(en_count);
            for(uint32_t i=0;i<en_count;++i)
            {
                EnumDef e;
                if(!ReadString(data,offset,e.qualified_name))
                    return false;
                TypeRef ut;   // underlying 仍为 TokenType（整型），经 TypeRef 读取后取 .kind
                if(!ReadType(data,offset,ut,version))
                    return false;
                e.underlying=ut.kind;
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
                    if(!ReadValueNullHandle(data,offset,v))   // D6：枚举成员值句柄 null-only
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
                // S4：据符号表恢复 struct 签名标记（不序列化），再算 fast 白名单。
                // 含 struct 局部而无 struct 签名的函数必带 NewStruct/GetField 等 struct 操作码，
                // 已被白名单 default 拒绝，故仅查参数/返回即可正确排除所有 fast  eligible 的 struct 函数。
                for(const SymbolEntry &se:tmp.symbols)
                    if(se.kind==SymbolKind::Func && se.qualified_name==func.name)
                    {
                        if(se.result_type.IsStruct())
                            func.struct_signature=true;
                        for(const TypeRef &pt:se.param_types)
                            if(pt.IsStruct()){func.struct_signature=true;break;}
                        break;
                    }
                func.fast_int=ComputeFastInt(func);
                func.fast_float=ComputeFastFloat(func);
                if(func.name.empty() || tmp.functions.find(func.name)!=tmp.functions.end())
                    return false;
                tmp.functions.emplace(func.name,std::move(func));
            }

            // [7] struct_table（v4 新增；v3 无此段，structs 保持空）
            if(version>=4)
            {
                uint32_t st_count=0;
                if(!ReadBytes(data,offset,&st_count,sizeof(st_count)))
                    return false;
                if(!count_ok(st_count,22))   // name(≥4)+pkg_idx(4)+pub(1)+kind(1)+size(4)+align(4)+fc(4)
                    return false;
                tmp.structs.reserve(st_count);
                for(uint32_t i=0;i<st_count;++i)
                {
                    StructDef sd;
                    if(!ReadString(data,offset,sd.qualified_name))
                        return false;
                    if(!ReadBytes(data,offset,&sd.package_idx,sizeof(sd.package_idx)))
                        return false;
                    uint8_t pub=0;
                    if(!ReadBytes(data,offset,&pub,sizeof(pub)))
                        return false;
                    sd.is_public=pub!=0;
                    uint8_t sk=0;
                    if(!ReadBytes(data,offset,&sk,sizeof(sk)))
                        return false;
                    if(sk>static_cast<uint8_t>(StructDef::Kind::Native))
                        return false;
                    sd.kind=static_cast<StructDef::Kind>(sk);
                    if(!ReadBytes(data,offset,&sd.size,sizeof(sd.size)))
                        return false;
                    if(!ReadBytes(data,offset,&sd.align,sizeof(sd.align)))
                        return false;
                    uint32_t fc=0;
                    if(!ReadBytes(data,offset,&fc,sizeof(fc)))
                        return false;
                    if(!count_ok(fc,12+tsz))   // name(≥4)+type(tsz)+offset(4)+size(4)
                        return false;
                    sd.fields.reserve(fc);
                    for(uint32_t k=0;k<fc;++k)
                    {
                        FieldDef fd;
                        if(!ReadString(data,offset,fd.name))
                            return false;
                        if(!ReadType(data,offset,fd.type,version))
                            return false;
                        if(!ReadBytes(data,offset,&fd.offset,sizeof(fd.offset)))
                            return false;
                        if(!ReadBytes(data,offset,&fd.size,sizeof(fd.size)))
                            return false;
                        sd.fields.push_back(std::move(fd));
                    }
                    if(sd.qualified_name.empty())
                        return false;
                    // D4：不可信制品的字段偏移/尺寸校验。Native 布局字段必须完整落在声明的
                    // 结构尺寸内（运行期以 native_ptr+fd.offset 寻址，伪造 offset 即任意相对读写）；
                    // Managed 布局运行期忽略 offset，但同样拒绝负值/超大值防溢出传播。
                    if(sd.size<0 || sd.align<0)
                        return false;
                    for(const FieldDef &fd:sd.fields)
                    {
                        if(fd.offset<0 || fd.size<0 || fd.size>64)
                            return false;
                        if(sd.kind==StructDef::Kind::Native && sd.size>0
                            && static_cast<int64_t>(fd.offset)+static_cast<int64_t>(fd.size)>sd.size)
                            return false;
                    }
                    tmp.structs.push_back(std::move(sd));
                }
            }

            // [8] container_table（v5 新增；v3/v4 无此段，containers 保持空）
            if(version>=5)
            {
                uint32_t ct_count=0;
                if(!ReadBytes(data,offset,&ct_count,sizeof(ct_count)))
                    return false;
                if(!count_ok(ct_count,1+3*tsz))   // kind(1)+elem(tsz)+key(tsz)+value(tsz)
                    return false;
                tmp.containers.reserve(ct_count);
                for(uint32_t i=0;i<ct_count;++i)
                {
                    ContainerTypeDef cd;
                    uint8_t ck=0;
                    if(!ReadBytes(data,offset,&ck,sizeof(ck)))
                        return false;
                    if(ck>static_cast<uint8_t>(ContainerKind::Set))
                        return false;
                    cd.kind=static_cast<ContainerKind>(ck);
                    if(!ReadType(data,offset,cd.elem,version))
                        return false;
                    if(!ReadType(data,offset,cd.key,version))
                        return false;
                    if(!ReadType(data,offset,cd.value,version))
                        return false;
                    tmp.containers.push_back(std::move(cd));
                }
            }

            if(offset!=data.size())   // 尾部多余字节视为损坏
            {
                last_error="invalid bytecode stream: trailing bytes";
                return false;
            }

            std::string verr;
            if(!tmp.Verify(verr))
            {
                last_error=verr;
                return false;
            }
        }
        catch(...)
        {
            last_error="deserialize exception (bad_alloc/length_error)";
            return false;   //X6：bad_alloc/length_error 等兜底，保证 bool 契约（原模块不变）
        }
        last_error.clear();

        //X6：提交——整体 swap（拷贝/移动已禁用）；host_module/last_error 留在原模块。
        //tmp 析构时释放被替换的旧 native 绑定（FuncMap 所有权）。
        //D5：native_structs 一并换出——重加载后宿主须重新 BindNativeStruct，
        //杜绝旧注册表按 struct_id 错位挂到新模块结构上（配合运行期以宿主布局为准的 D4 校验）。
        SwapContents(tmp);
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
        // D9：package_idx 严格化——越界一律拒绝；packages 为空时仅放行默认包 0
        //（宿主手工构造的空包模块），堵死"空包表+任意 idx"绕过。
        auto pkg_ok=[&](uint32_t idx)->bool
        {
            return idx<packages.size() || (packages.empty() && idx==0);
        };
        // D9：SymbolEntry.index 须落在对应表内或为 -1（前向/无槽位，编译器 Enum=-1、
        // Func/Global 未解析=-1 的合法情形）。
        for(const SymbolEntry &s:symbols)
        {
            if(!pkg_ok(s.package_idx))
                return fail(s.qualified_name,"package_idx out of range");
            const int32_t si=s.index;
            switch(s.kind)
            {
                case SymbolKind::Func:
                    if(si!=-1 && (si<0 || static_cast<size_t>(si)>=functions.size()))
                        return fail(s.qualified_name,"func symbol index out of range");
                    break;
                case SymbolKind::Native:
                    if(si!=-1 && (si<0 || static_cast<size_t>(si)>=native_imports.size()))
                        return fail(s.qualified_name,"native symbol index out of range");
                    break;
                case SymbolKind::Global:
                    if(si!=-1 && (si<0 || static_cast<size_t>(si)>=globals.size()))
                        return fail(s.qualified_name,"global symbol index out of range");
                    break;
                case SymbolKind::Struct:
                    if(si!=-1 && (si<0 || static_cast<size_t>(si)>=structs.size()))
                        return fail(s.qualified_name,"struct symbol index out of range");
                    break;
                default:
                    break;
            }
        }
        for(const StructDef &sd:structs)
            if(!pkg_ok(sd.package_idx))
                return fail(sd.qualified_name,"struct package_idx out of range");
        // D9：枚举底层类型限定 Int/UInt（语法 enum_utype 仅此两种，成员值按 MakeInt/MakeUInt 存储）。
        for(const EnumDef &e:enums)
            if(e.underlying!=TokenType::Int && e.underlying!=TokenType::UInt)
                return fail(e.qualified_name,"invalid enum underlying type");

        // S1/C1：类型引用合法性——Struct 的 struct_id 落在结构体表内；Array/Map/Set 的 container_id
        // 落在容器表内；标量两者皆 -1。互斥：Struct 不带 container_id，容器不带 struct_id。
        auto type_ok=[&](const TypeRef &t)->bool
        {
            if(t.kind==TokenType::Struct)
                return t.struct_id>=0 && static_cast<size_t>(t.struct_id)<structs.size() && t.container_id<0;
            if(t.IsContainer())
                return t.container_id>=0 && static_cast<size_t>(t.container_id)<containers.size() && t.struct_id<0;
            // D9：标量种类显式白名单（与 Cast 白名单对齐），伪 kind 不得冒充标量。
            switch(t.kind)
            {
                case TokenType::Bool: case TokenType::Int: case TokenType::Int8:
                case TokenType::Int16: case TokenType::UInt: case TokenType::UInt8:
                case TokenType::UInt16: case TokenType::Int64: case TokenType::UInt64:
                case TokenType::Float: case TokenType::Double: case TokenType::String:
                case TokenType::Void:
                    return t.struct_id<0 && t.container_id<0;
                default:
                    return false;
            }
        };
        auto struct_ok=[&](int32_t id)->bool{return id>=0 && static_cast<size_t>(id)<structs.size();};
        // D8：容器类型 id 与种类校验（builder 以容器表下标作为操作数）。
        auto container_kind_ok=[&](int32_t id,ContainerKind k)->bool
        {
            return id>=0 && static_cast<size_t>(id)<containers.size()
                && containers[static_cast<size_t>(id)].kind==k;
        };
        // C1：容器类型表合法性——elem/key/value 类型引用须有效（嵌套经全表逐项校验保证）。
        for(const ContainerTypeDef &cd:containers)
        {
            if(cd.kind==ContainerKind::Map)
            {
                if(!type_ok(cd.key))
                    return fail("<container>","invalid map key type ref");
                if(!type_ok(cd.value))
                    return fail("<container>","invalid map value type ref");
            }
            else
            {
                if(!type_ok(cd.elem))
                    return fail("<container>","invalid container elem type ref");
            }
        }
        for(const StructDef &sd:structs)
        {
            if(sd.qualified_name.empty())
                return fail("<struct>","empty struct name");
            for(const FieldDef &fd:sd.fields)
                if(!type_ok(fd.type))
                    return fail(sd.qualified_name,"field '"+fd.name+"' invalid type ref");
        }
        for(const SymbolEntry &s:symbols)
        {
            if(!type_ok(s.result_type))
                return fail(s.qualified_name,"invalid result type ref");
            for(const TypeRef &t:s.param_types)
                if(!type_ok(t))
                    return fail(s.qualified_name,"invalid param type ref");
        }
        for(const NativeImport &n:native_imports)
        {
            if(!type_ok(n.result_type))
                return fail(n.qualified_name,"invalid native result type ref");
            for(const TypeRef &t:n.param_types)
                if(!type_ok(t))
                    return fail(n.qualified_name,"invalid native param type ref");
        }
        for(const GlobalDef &g:globals)
            if(!type_ok(g.type))
                return fail(g.qualified_name,"invalid global type ref");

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
                    case OpCode::NewStruct:
                        if(!struct_ok(ins.a))
                            return fail(f.name,"NewStruct struct_id out of range");
                        break;
                    // D8：容器构造/键快照——a=容器类型表下标，且种类须与操作匹配
                    //（MapKeys/SetKeys 的 a 是结果 array<K>/array<T> 的类型 id，见 builder）。
                    case OpCode::NewArray:
                        if(!container_kind_ok(ins.a,ContainerKind::Array))
                            return fail(f.name,"NewArray container type invalid");
                        break;
                    case OpCode::NewMap:
                        if(!container_kind_ok(ins.a,ContainerKind::Map))
                            return fail(f.name,"NewMap container type invalid");
                        break;
                    case OpCode::NewSet:
                        if(!container_kind_ok(ins.a,ContainerKind::Set))
                            return fail(f.name,"NewSet container type invalid");
                        break;
                    case OpCode::MapKeys:
                    case OpCode::SetKeys:
                        if(!container_kind_ok(ins.a,ContainerKind::Array))
                            return fail(f.name,"keys result container type invalid");
                        break;
                    // D8：F3 范围 for——a/b/c 均为局部槽位。
                    case OpCode::IterNext:
                        if(!local_ok(ins.a) || !local_ok(ins.b) || !local_ok(ins.c))
                            return fail(f.name,"IterNext local index out of range");
                        break;
                    case OpCode::IterKey:
                        if(!local_ok(ins.a) || !local_ok(ins.b))
                            return fail(f.name,"IterKey local index out of range");
                        break;
                    case OpCode::GetField:
                    case OpCode::SetField:
                        if(!struct_ok(ins.b))
                            return fail(f.name,"field op struct_id out of range");
                        if(ins.a<0 || ins.a>=static_cast<int32_t>(structs[static_cast<size_t>(ins.b)].fields.size()))
                            return fail(f.name,"field index out of range");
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
