#include <hgl/devil/DevilBytecode.h>
#include <hgl/devil/DevilModule.h>
#include "DevilCommand.h"
#include "DevilNumber.h"
#include "DevilSemantics.h"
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
    bool CallNativeFunc(FuncMap *map,const std::vector<AstValue> &args,std::vector<std::string> &string_list,AstValue &out_value,const NativeCallContext *ctx=nullptr);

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

        // C4：运行期索引/尺寸须为整数标签（与编译期 IsIntegerType 一致）。
        bool IsIntegerTag(TokenType t)
        {
            switch(t)
            {
                case TokenType::Int: case TokenType::UInt:
                case TokenType::Int8: case TokenType::UInt8:
                case TokenType::Int16: case TokenType::UInt16:
                case TokenType::Int64: case TokenType::UInt64: return true;
                default: return false;
            }
        }

        // C5/C6：DevilKey → AstValue（keys() 快照用），保留原始 tag，与 DevilKey::FromValue 互逆。
        AstValue KeyToValue(const DevilKey &k)
        {
            switch(k.tag)
            {
                case TokenType::Bool:   return AstValue::MakeBool(k.scalar.u64!=0);
                case TokenType::Int:    return AstValue::MakeInt(static_cast<int32_t>(k.scalar.i64));
                case TokenType::UInt:   return AstValue::MakeUInt(static_cast<uint32_t>(k.scalar.u64));
                case TokenType::Int64:  return AstValue::MakeInt64(k.scalar.i64);
                case TokenType::UInt64: return AstValue::MakeUInt64(k.scalar.u64);
                case TokenType::Float:  return AstValue::MakeFloat(static_cast<float>(k.scalar.d));
                case TokenType::Double: return AstValue::MakeDouble(k.scalar.d);
                case TokenType::String: return AstValue::MakeString(k.s);
                default:                return AstValue::MakeVoid();
            }
        }

        // C7：DevilKey 序列化（map/set 键）。tag(u32) + 字符串 / 标量原始 8 字节。
        // 非浮点非字符串键按 u64 原始位写入——与 DevilKey::Hash/operator== 的 u64 比较一致，往返位精确。
        bool WriteKey(std::vector<uint8_t> &out,const DevilKey &k)
        {
            namespace io=bytecode_io;
            const uint32_t tag=static_cast<uint32_t>(k.tag);
            io::WriteBytes(out,&tag,sizeof(tag));
            if(k.tag==TokenType::String)
                return io::WriteString(out,k.s);
            if(k.tag==TokenType::Float||k.tag==TokenType::Double)
            {
                io::WriteBytes(out,&k.scalar.d,sizeof(k.scalar.d));
                return true;
            }
            io::WriteBytes(out,&k.scalar.u64,sizeof(k.scalar.u64));
            return true;
        }

        bool ReadKey(const std::vector<uint8_t> &data,size_t &offset,DevilKey &k)
        {
            namespace io=bytecode_io;
            uint32_t tag=0;
            if(!io::ReadBytes(data,offset,&tag,sizeof(tag)))return false;
            switch(static_cast<TokenType>(tag))
            {
                case TokenType::Bool: case TokenType::Int: case TokenType::UInt:
                case TokenType::Int64: case TokenType::UInt64:
                case TokenType::Float: case TokenType::Double: case TokenType::String: break;
                default: return false;   // 损坏/不支持的键标签
            }
            k.tag=static_cast<TokenType>(tag);
            k.scalar.u64=0;
            k.s.clear();
            if(k.tag==TokenType::String)
                return io::ReadString(data,offset,k.s);
            if(k.tag==TokenType::Float||k.tag==TokenType::Double)
                return io::ReadBytes(data,offset,&k.scalar.d,sizeof(k.scalar.d));
            return io::ReadBytes(data,offset,&k.scalar.u64,sizeof(k.scalar.u64));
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
                // S4：struct 为引用语义，按声明类型存取时原样保留句柄（不做值转换）。
                case TokenType::Struct: return value;
                // C4：容器同为引用语义，原样保留句柄（容器全局/局部按声明类型存取）。
                case TokenType::Array:
                case TokenType::Map:
                case TokenType::Set:    return value;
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
        structs.clear();
        containers.clear();          // D5：容器类型注册表同属模块内容，Clear 不得残留
        native_structs.clear();      // D5：宿主 native 结构注册表按 struct_id 索引，残留会错位挂到新模块
    }

    BytecodeModule::~BytecodeModule()
    {
        Clear();
    }

    void BytecodeModule::SwapContents(BytecodeModule &other)
    {
        // D12：事务性整体替换（Deserialize 提交 / VM::Load 共用）。
        // host_module 与 last_error 是各模块的本地状态，不参与交换；
        // 被换出的旧内容由 other 的持有者负责释放（native_bindings 的 FuncMap 随析构 delete）。
        functions.swap(other.functions);
        packages.swap(other.packages);
        symbols.swap(other.symbols);
        native_imports.swap(other.native_imports);
        globals.swap(other.globals);
        enums.swap(other.enums);
        structs.swap(other.structs);
        containers.swap(other.containers);
        native_bindings.swap(other.native_bindings);
        global_bindings.swap(other.global_bindings);
        native_structs.swap(other.native_structs);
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

    int32_t BytecodeModule::BindNativeStruct(const std::string &qualified_name,NativeStructInfo info,bool is_public)
    {
        if(qualified_name.empty())
            return -1;

        int32_t id=-1;
        for(size_t i=0;i<structs.size();++i)
        {
            if(structs[i].qualified_name==qualified_name)
            {
                id=static_cast<int32_t>(i);
                break;
            }
        }

        if(id<0)
        {
            // 必须绑定脚本已声明的结构体（就地改写布局，保持 struct_id 与已编译字段下标一致）。
            return -1;
        }
        else
        {
            // 就地改写脚本声明的 Managed 定义为 Native 布局，保持 struct_id 不变。
            StructDef &sd=structs[static_cast<size_t>(id)];
            sd.kind=StructDef::Kind::Native;
            sd.fields=info.fields;
            sd.size=info.size;
            sd.align=info.align;
            sd.is_public=is_public;
        }

        native_structs[id]=std::move(info);
        return id;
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

    // ── S4/C2：实例句柄（struct + array/map/set）引用计数显式管理点 ──────────
    void BytecodeVM::RetainVal(const AstValue &v)
    {
        if(v.type==TokenType::Struct && !v.IsNullStruct())
            struct_heap.Retain(v.ToStructHandle());
        else if(v.IsContainer() && !v.IsNullContainer())
            struct_heap.Retain(v.ToContainerHandle());
    }

    void BytecodeVM::ReleaseVal(const AstValue &v)
    {
        if(v.type==TokenType::Struct && !v.IsNullStruct())
            struct_heap.Release(v.ToStructHandle());
        else if(v.IsContainer() && !v.IsNullContainer())
            struct_heap.Release(v.ToContainerHandle());
    }

    void BytecodeVM::PushVal(const AstValue &v)
    {
        RetainVal(v);
        value_stack.push_back(v);
    }

    void BytecodeVM::ReleaseValueState()
    {
        for(const AstValue &v:value_stack)
            ReleaseVal(v);
        for(const AstValue &v:arg_buffer)
            ReleaseVal(v);
        ReleaseVal(last_result);
        value_stack.clear();
        arg_buffer.clear();
        last_result=AstValue::MakeVoid();
    }

    void BytecodeVM::EnsureGlobals()
    {
        if(!module)
            return;
        const auto &gs=module->GetGlobals();
        //L1：仅“同一模块且槽位数一致”才复用；换模块后即使全局数相同也按新表重初始化。
        if(module==globals_source && global_values.size()==gs.size())
            return;   // 已初始化：保留既有值（含宿主写入后的脚本写入），跨 Execute 持久
        // S4：重初始化前释放旧全局槽的 struct 引用（含缩容时被丢弃的槽），再 retain 新值。
        for(AstValue &old:global_values)
            ReleaseVal(old);
        global_values.assign(gs.size(),AstValue::MakeVoid());
        for(size_t i=0;i<gs.size();++i)
        {
            const TypeRef &gt=gs[i].type;
            // 容器全局裸声明 = 空容器（与局部一致）。map/set 无字面量，无法靠赋值初始化，
            // 必须在此惰性分配实例；array 全局同样受益（裸声明即可 push）。
            if(gt.IsContainer() && (gs[i].init_value.type==TokenType::Void || gs[i].init_value.IsNullContainer()))
            {
                uint64_t handle=0;
                AstValue nv;
                if(gt.kind==TokenType::Array){handle=struct_heap.AllocArray(gt.container_id);nv=AstValue::MakeArray(handle);}
                else if(gt.kind==TokenType::Map){handle=struct_heap.AllocMap(gt.container_id);nv=AstValue::MakeMap(handle);}
                else{handle=struct_heap.AllocSet(gt.container_id);nv=AstValue::MakeSet(handle);}
                if(handle!=0)
                    global_values[i]=std::move(nv);   // Alloc 已置 refcount=1，无需再 retain
                // 分配失败（槽位上限）：留 Void 空槽，首次访问受控报错。
                continue;
            }
            AstValue nv=CastToType(gs[i].init_value,gt.kind);
            RetainVal(nv);
            global_values[i]=std::move(nv);
        }
        globals_source=module;
    }

    bool BytecodeVM::RunGenericFrames()
    {
        while(!callstack.empty())
        {
            if(!Step())
                break;
        }
        return error.empty();
    }

    bool BytecodeVM::Resume()
    {
        error.clear();
        ReleaseVal(last_result);   // S4：释放上次结果可能持有的 struct 引用
        last_result=AstValue::MakeVoid();

        if(!module)
        {
            error="bytecode module not set";
            return false;
        }
        if(callstack.empty())
        {
            error="bytecode no pending frames to resume";
            return false;
        }

        EnsureGlobals();
        return RunGenericFrames();
    }

    bool BytecodeVM::Execute(const std::string &func_name,const std::vector<AstValue> &args)
    {
        error.clear();
        ReleaseValueState();   // S4：释放上次执行残留的 struct 引用（栈/实参缓冲/结果）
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
        ReleaseValueState();   // S4：释放上次执行残留的 struct 引用（栈/实参缓冲/结果）
        callstack.clear();
        string_list.clear();

        EnsureGlobals();   // 阶段9：惰性初始化全局槽位（跨 Execute 持久，不在此重置）

        if(static_cast<int32_t>(args.size())!=func.param_count)
        {
            error="bytecode param count mismatch";
            return false;
        }

        //X6：畸形模块防御（与 Deserialize/Verify 双保险）：负计数会在 reserve 处 cast 成巨量 size_t。
        if(func.local_count<0 || func.param_count<0 || func.local_count<func.param_count)
        {
            error="bytecode invalid local/param count";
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
                                if(ins.a<0 || index>=istack.size())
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
                                if(ins.a<0 || index>=istack.size())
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
                                if(ins.a<0 || index>=istack.size())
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
                                    if(ins.b<0 || other>=istack.size())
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
                                if(ins.a<0 || index>=istack.size())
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
                                    if(ins.b<0 || other>=istack.size())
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
                                    if(ins.a<0 || index>=istack.size())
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
                                    if(ins.a<0 || index>=istack.size())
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
                                    if(ins.a<0 || index>=istack.size())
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
                                        if(ins.b<0 || other>=istack.size())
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
                                    if(ins.a<0 || index>=istack.size())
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
                                        if(ins.b<0 || other>=istack.size())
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
                if(!args_ok)
                    break;
            }

            if(args_ok)
            {
                //review 修复（Medium）：fast_float 此前用无标签 double 栈，整数运算不回绕、
                //float 运算不按单精度逐操作舍入，且 Ret 一律产出 Float/Double，与通用路径
                //（DevilSemantics 值标签驱动）产生偏差。此处改为「double 数值 + 并行值标签」，
                //按 Double>Float>Int32 域规则精确镜像通用语义：
                //  · 整数域经 ToInt（UInt 族按 uint32 回绕）+ Wrap*32，结果 Int 标签；
                //  · int/int '/' 产生 Float（与通用一致）；
                //  · float 域每步舍入到单精度，double 域双精度；
                //  · 比较/逻辑/Not 产出 Bool；Ret 按栈顶真实标签还原（含 Void/Bool/UInt）。
                //数值存储不变量：double 槽精确持有其标签类型的数值（Int 存回绕后 int32、
                //UInt 存 uint32 原值、Float 存单精度舍入值、Bool 存 0/1、Void 存 0）。
                //子集内不会出现 Int64/UInt64/String（常量白名单与 args_ok 已排除），故无需 64 位域。
                struct FSlot{double v;TokenType t;};
                std::vector<FSlot> fstack;
                fstack.reserve(static_cast<size_t>(func.local_count)+args.size()+16);
                callstack.reserve(16);

                //镜像 AstValue::ToInt()：UInt 族经 uint32→int32 回绕，其余直接截断。
                const auto to_int=[](TokenType t,double v)->int32_t
                {
                    if(t==TokenType::UInt||t==TokenType::UInt8||t==TokenType::UInt16)
                        return static_cast<int32_t>(static_cast<uint32_t>(v));
                    return static_cast<int32_t>(v);
                };
                //镜像 BinaryNumeric（子集内无 64 位/String）：Double>Float>Int32 域。
                const auto binary=[&](TokenType lt,double lv,TokenType rt,double rv,OpCode op)->FSlot
                {
                    //镜像 BinaryNumeric 第(1)步：Mod 恒走整数域（ToInt），先于 Double/Float 判断。
                    //（Mod 不在 ComputeFastFloat 白名单内，此分支为防御性死代码，但保持语义忠实。）
                    if(op==OpCode::Mod)
                        return FSlot{static_cast<double>(Mod32(to_int(lt,lv),to_int(rt,rv))),TokenType::Int};
                    if(lt==TokenType::Double||rt==TokenType::Double)
                    {
                        double out=0.0;
                        switch(op)
                        {
                            case OpCode::Add: out=lv+rv; break;
                            case OpCode::Sub: out=lv-rv; break;
                            case OpCode::Mul: out=lv*rv; break;
                            case OpCode::Div: out=(rv!=0.0?lv/rv:0.0); break;
                            default: break;
                        }
                        return FSlot{out,TokenType::Double};
                    }
                    if(lt==TokenType::Float||rt==TokenType::Float)
                    {
                        const float a=static_cast<float>(lv),b=static_cast<float>(rv);
                        float out=0.0f;
                        switch(op)
                        {
                            case OpCode::Add: out=a+b; break;
                            case OpCode::Sub: out=a-b; break;
                            case OpCode::Mul: out=a*b; break;
                            case OpCode::Div: out=(b!=0.0f?a/b:0.0f); break;
                            default: break;
                        }
                        return FSlot{static_cast<double>(out),TokenType::Float};
                    }
                    const int32_t ia=to_int(lt,lv),ib=to_int(rt,rv);
                    switch(op)
                    {
                        case OpCode::Add: return FSlot{static_cast<double>(WrapAdd32(ia,ib)),TokenType::Int};
                        case OpCode::Sub: return FSlot{static_cast<double>(WrapSub32(ia,ib)),TokenType::Int};
                        case OpCode::Mul: return FSlot{static_cast<double>(WrapMul32(ia,ib)),TokenType::Int};
                        case OpCode::Div: return FSlot{static_cast<double>(ib?static_cast<float>(ia)/static_cast<float>(ib):0.0f),TokenType::Float};
                        default: return FSlot{0.0,TokenType::Int};
                    }
                };
                //镜像 CompareValues（子集内无 64 位/String）：Double>Float>UInt>Int32 域。
                const auto to_u32=[&](TokenType t,double v)->uint32_t
                {
                    if(t==TokenType::UInt||t==TokenType::UInt8||t==TokenType::UInt16)
                        return static_cast<uint32_t>(v);
                    return static_cast<uint32_t>(static_cast<int32_t>(v));
                };
                const auto compare=[&](TokenType lt,double lv,TokenType rt,double rv,OpCode op)->bool
                {
                    if(lt==TokenType::Double||rt==TokenType::Double)
                    {
                        switch(op)
                        {
                            case OpCode::Eq: return lv==rv;
                            case OpCode::Ne: return lv!=rv;
                            case OpCode::Lt: return lv<rv;
                            case OpCode::Le: return lv<=rv;
                            case OpCode::Gt: return lv>rv;
                            case OpCode::Ge: return lv>=rv;
                            default: return false;
                        }
                    }
                    if(lt==TokenType::Float||rt==TokenType::Float)
                    {
                        const float a=static_cast<float>(lv),b=static_cast<float>(rv);
                        switch(op)
                        {
                            case OpCode::Eq: return a==b;
                            case OpCode::Ne: return a!=b;
                            case OpCode::Lt: return a<b;
                            case OpCode::Le: return a<=b;
                            case OpCode::Gt: return a>b;
                            case OpCode::Ge: return a>=b;
                            default: return false;
                        }
                    }
                    if(lt==TokenType::UInt||rt==TokenType::UInt)
                    {
                        //A1：UInt 参与按无符号域（与通用 CompareValues/融合跳转统一，按 C 通常算术转换）
                        const uint32_t ua=to_u32(lt,lv),ub=to_u32(rt,rv);
                        switch(op)
                        {
                            case OpCode::Eq: return ua==ub;
                            case OpCode::Ne: return ua!=ub;
                            case OpCode::Lt: return ua<ub;
                            case OpCode::Le: return ua<=ub;
                            case OpCode::Gt: return ua>ub;
                            case OpCode::Ge: return ua>=ub;
                            default: return false;
                        }
                    }
                    const int32_t ia=to_int(lt,lv),ib=to_int(rt,rv);
                    switch(op)
                    {
                        case OpCode::Eq: return ia==ib;
                        case OpCode::Ne: return ia!=ib;
                        case OpCode::Lt: return ia<ib;
                        case OpCode::Le: return ia<=ib;
                        case OpCode::Gt: return ia>ib;
                        case OpCode::Ge: return ia>=ib;
                        default: return false;
                    }
                };
                //镜像通用「融合跳转」JumpIfLocal* 的非 64 位/String 分支：UInt 参与走无符号域（to_u32），
                //其余按 ToDouble 比较。A1 已统一栈式（CompareValues）与融合路径语义：UInt 参与恒为 C 无符号比较。
                //子集内无 Int64/UInt64/String（args_ok 与常量白名单已排除），故非 UInt 融合跳转恒走 double
                //域；存储不变量保证 FSlot.v≡ToDouble()，直接比较 v 即等价通用 lv<rv。
                const auto jump_cmp=[](double lv,double rv,OpCode op)->bool
                {
                    switch(op)
                    {
                        case OpCode::Eq: return lv==rv;
                        case OpCode::Ne: return lv!=rv;
                        case OpCode::Lt: return lv<rv;
                        case OpCode::Le: return lv<=rv;
                        case OpCode::Gt: return lv>rv;
                        case OpCode::Ge: return lv>=rv;
                        default: return false;
                    }
                };
                //镜像 NegValue（子集内无 64 位）。
                const auto neg=[&](TokenType t,double v)->FSlot
                {
                    if(t==TokenType::Double) return FSlot{-v,TokenType::Double};
                    if(t==TokenType::Float)    return FSlot{static_cast<double>(-static_cast<float>(v)),TokenType::Float};
                    return FSlot{static_cast<double>(WrapNeg32(to_int(t,v))),TokenType::Int};
                };
                //按栈顶真实标签还原 AstValue（镜像通用 Ret 的原样返回，不做声明类型强制）。
                const auto to_value=[](TokenType t,double v)->AstValue
                {
                    switch(t)
                    {
                        case TokenType::Void:   return AstValue::MakeVoid();
                        case TokenType::Bool:   return AstValue::MakeBool(v!=0.0);
                        case TokenType::UInt:
                        case TokenType::UInt8:
                        case TokenType::UInt16: return AstValue::MakeUInt(static_cast<uint32_t>(v));
                        case TokenType::Float:  return AstValue::MakeFloat(static_cast<float>(v));
                        case TokenType::Double: return AstValue::MakeDouble(v);
                        default:                return AstValue::MakeInt(static_cast<int32_t>(v));
                    }
                };

                const size_t base=fstack.size();
                for(const AstValue &v:args)
                    fstack.push_back(FSlot{v.ToDouble(),v.type});

                if(func.local_count>func.param_count)
                {
                    const size_t extra=static_cast<size_t>(func.local_count-func.param_count);
                    for(size_t i=0;i<extra;++i)
                        fstack.push_back(FSlot{0.0,TokenType::Void});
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
                            if(ins.a<0 || static_cast<size_t>(ins.a)>=frame.func->constants.size())
                            {
                                error="bytecode fastfloat const out of range";
                                return false;
                            }
                            const size_t ci=static_cast<size_t>(ins.a);
                            fstack.push_back(FSlot{frame.func->const_floats[ci],frame.func->constants[ci].type});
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
                            if(ins.a<0 || index>=fstack.size())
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
                            if(ins.a<0 || index>=fstack.size())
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
                            const FSlot slot=fstack.back();
                            fstack.pop_back();
                            fstack[index]=slot;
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
                            if(ins.a<0 || index>=fstack.size())
                            {
                                error="bytecode fastfloat local out of range";
                                return false;
                            }
#endif
                            const bool is_local=(ins.op==OpCode::AddLocalLocal||ins.op==OpCode::SubLocalLocal
                                ||ins.op==OpCode::MulLocalLocal||ins.op==OpCode::DivLocalLocal
                                ||ins.op==OpCode::ModLocalLocal);
                            FSlot rhs{0.0,TokenType::Void};
                            if(is_local)
                            {
                                const size_t other=frame.base+static_cast<size_t>(ins.b);
#if HGL_BYTECODE_BOUNDS_CHECK
                                if(ins.b<0 || other>=fstack.size())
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
                                if(ins.b<0 || static_cast<size_t>(ins.b)>=frame.func->constants.size())
                                {
                                    error="bytecode fastfloat const out of range";
                                    return false;
                                }
#endif
                                const size_t ci=static_cast<size_t>(ins.b);
                                rhs=FSlot{frame.func->const_floats[ci],frame.func->constants[ci].type};
                            }
                            OpCode base_op=OpCode::Add;
                            switch(ins.op)
                            {
                                case OpCode::AddLocalConst: case OpCode::AddLocalLocal: base_op=OpCode::Add; break;
                                case OpCode::SubLocalConst: case OpCode::SubLocalLocal: base_op=OpCode::Sub; break;
                                case OpCode::MulLocalConst: case OpCode::MulLocalLocal: base_op=OpCode::Mul; break;
                                case OpCode::DivLocalConst: case OpCode::DivLocalLocal: base_op=OpCode::Div; break;
                                case OpCode::ModLocalConst: case OpCode::ModLocalLocal: base_op=OpCode::Mod; break;
                                default: break;
                            }
                            const FSlot lhs=fstack[index];
                            fstack[index]=binary(lhs.t,lhs.v,rhs.t,rhs.v,base_op);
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
                            const FSlot rhs=fstack.back();
                            fstack.pop_back();
                            const FSlot lhs=fstack.back();
                            fstack.pop_back();
                            fstack.push_back(binary(lhs.t,lhs.v,rhs.t,rhs.v,ins.op));
                            break;
                        }
                        case OpCode::Neg:
                        {
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat neg underflow";
                                return false;
                            }
                            fstack.back()=neg(fstack.back().t,fstack.back().v);
                            break;
                        }
                        case OpCode::Not:
                        {
                            if(fstack.empty())
                            {
                                error="bytecode fastfloat not underflow";
                                return false;
                            }
                            fstack.back()=FSlot{(fstack.back().v==0.0)?1.0:0.0,TokenType::Bool};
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
                            const FSlot rhs=fstack.back();
                            fstack.pop_back();
                            const FSlot lhs=fstack.back();
                            fstack.pop_back();
                            fstack.push_back(FSlot{compare(lhs.t,lhs.v,rhs.t,rhs.v,ins.op)?1.0:0.0,TokenType::Bool});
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
                            const FSlot rhs=fstack.back();
                            fstack.pop_back();
                            const FSlot lhs=fstack.back();
                            fstack.pop_back();
                            const bool out=(ins.op==OpCode::And)?(lhs.v!=0.0 && rhs.v!=0.0):(lhs.v!=0.0 || rhs.v!=0.0);
                            fstack.push_back(FSlot{out?1.0:0.0,TokenType::Bool});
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
                            const double cond=fstack.back().v;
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
                            if(ins.a<0 || index>=fstack.size())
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
                            const bool is_local=(ins.op==OpCode::JumpIfLocalGeLocal||ins.op==OpCode::JumpIfLocalGtLocal
                                ||ins.op==OpCode::JumpIfLocalLeLocal||ins.op==OpCode::JumpIfLocalLtLocal
                                ||ins.op==OpCode::JumpIfLocalEqLocal||ins.op==OpCode::JumpIfLocalNeLocal);
                            FSlot rhs{0.0,TokenType::Void};
                            if(is_local)
                            {
                                const size_t other=frame.base+static_cast<size_t>(ins.b);
#if HGL_BYTECODE_BOUNDS_CHECK
                                if(ins.b<0 || other>=fstack.size())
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
                                if(ins.b<0 || static_cast<size_t>(ins.b)>=frame.func->constants.size())
                                {
                                    error="bytecode fastfloat const out of range";
                                    return false;
                                }
#endif
                                const size_t ci=static_cast<size_t>(ins.b);
                                rhs=FSlot{frame.func->const_floats[ci],frame.func->constants[ci].type};
                            }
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
                            const FSlot lhs=fstack[index];
                            //A1：UInt 参与走无符号域（镜像通用融合跳转的 UInt 分支；
                            //uint32 ≤ 4294967295 在 double 中精确表示，复用 jump_cmp 安全）
                            const bool taken=(lhs.t==TokenType::UInt||rhs.t==TokenType::UInt)
                                ? jump_cmp(static_cast<double>(to_u32(lhs.t,lhs.v)),
                                           static_cast<double>(to_u32(rhs.t,rhs.v)),cmp)
                                : jump_cmp(lhs.v,rhs.v,cmp);
                            if(taken)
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
                            const double v=fstack.back().v;
                            if(target==TokenType::Bool)
                                fstack.back()=FSlot{(v!=0.0)?1.0:0.0,TokenType::Bool};
                            else if(target==TokenType::Float)
                                fstack.back()=FSlot{static_cast<double>(static_cast<float>(v)),TokenType::Float};
                            else if(target==TokenType::Double)
                                fstack.back()=FSlot{v,TokenType::Double};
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
                            const FSlot ret=fstack.back();
                            fstack.pop_back();
                            callstack.pop_back();
                            if(!callstack.empty())
                            {
                                fstack.push_back(ret);
                                break;
                            }
                            last_result=to_value(ret.t,ret.v);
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
            PushVal(v);   // S4：外部实参入栈即 retain（成为被调函数局部槽的所有者）

        if(func.local_count>func.param_count)
        {
            const size_t extra=static_cast<size_t>(func.local_count-func.param_count);
            for(size_t i=0;i<extra;++i)
                value_stack.push_back(AstValue::MakeVoid());
        }

        callstack.push_back(Frame{&func,0,base});

        return RunGenericFrames();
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
                PushVal(frame.func->constants[static_cast<size_t>(ins.a)]);   // S4：常量入栈 retain
                return true;
            }

            case OpCode::Pop:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode pop underflow";
                    return false;
                }
                ReleaseVal(v);   // S4：丢弃栈顶值，释放其 struct 引用
                return true;
            }

            case OpCode::LoadLocal:
            {
                const size_t index=frame.base+static_cast<size_t>(ins.a);
                if(ins.a<0 || index>=value_stack.size())
                {
                    error="bytecode load local out of range";
                    return false;
                }
                PushVal(value_stack[index]);   // S4：读局部入栈 retain（与局部槽共享实例）
                return true;
            }

            case OpCode::StoreLocal:
            {
                const size_t index=frame.base+static_cast<size_t>(ins.a);
                if(ins.a<0 || index>=value_stack.size())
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
                ReleaseVal(value_stack[index]);   // S4：释放被覆盖的旧局部值
                value_stack[index]=std::move(v);  // 转移弹出值的所有权（不 retain）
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
                    if(!ReadHostGlobal(gd.type.kind,addr,v))
                    {
                        error="bytecode host-bound global type unsupported: "+gd.qualified_name;
                        return false;
                    }
                    PushVal(v);   // S4：宿主全局读出入栈 retain
                }
                else
                    PushVal(global_values[static_cast<size_t>(ins.a)]);   // S4：脚本全局读出入栈 retain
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
                    if(!WriteHostGlobal(gd.type.kind,addr,v))
                    {
                        ReleaseVal(v);   // S4：错误路径亦释放弹出值
                        error="bytecode host-bound global type unsupported: "+gd.qualified_name;
                        return false;
                    }
                    ReleaseVal(v);   // S4：宿主写入后丢弃弹出值（宿主内存自管生命周期）
                }
                else
                {
                    // S4：脚本全局槽——释放旧值、retain 新值、释放弹出的转移引用。
                    AstValue cv=CastToType(v,gd.type.kind);
                    ReleaseVal(global_values[static_cast<size_t>(ins.a)]);
                    RetainVal(cv);
                    global_values[static_cast<size_t>(ins.a)]=std::move(cv);
                    ReleaseVal(v);
                }
                return true;
            }

            // ── S4：struct 实例操作码（通用路径；fast 路径已由 struct_signature/白名单排除）──
            case OpCode::NewStruct:
            {
                if(!module)
                {
                    error="bytecode module not set";
                    return false;
                }
                const StructDef *sd=module->GetStructById(ins.a);
                if(!sd)
                {
                    error="bytecode new struct unknown type id";
                    return false;
                }
                if(sd->kind!=StructDef::Kind::Managed)
                {
                    error="bytecode new struct on native type: "+sd->qualified_name;
                    return false;
                }
                const uint64_t handle=struct_heap.AllocManaged(ins.a,static_cast<int32_t>(sd->fields.size()));
                if(handle==0)
                {
                    error="bytecode struct allocation failed: "+sd->qualified_name;
                    return false;
                }
                // AllocManaged 已置 refcount=1，直接压栈（不再 retain）。
                value_stack.push_back(AstValue::MakeStruct(handle));
                return true;
            }

            case OpCode::GetField:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok)
                {
                    error="bytecode get field underflow";
                    return false;
                }
                if(hv.type!=TokenType::Struct)
                {
                    ReleaseVal(hv);   // A6：弹出值已接管栈所有权，错误路径必须释放（容器句柄会泄漏）
                    error="bytecode get field on non-struct";
                    return false;
                }
                StructHeap::Slot *slot=struct_heap.Resolve(hv.ToStructHandle());
                if(!slot)
                {
                    ReleaseVal(hv);
                    error="bytecode get field invalid handle";
                    return false;
                }
                if(static_cast<int32_t>(slot->type_id)!=ins.b)
                {
                    ReleaseVal(hv);
                    error="bytecode get field type mismatch";
                    return false;
                }
                if(slot->kind==StructHeap::SlotKind::Managed)
                {
                    if(ins.a<0 || ins.a>=slot->field_count)
                    {
                        ReleaseVal(hv);
                        error="bytecode get field index out of range";
                        return false;
                    }
                    AstValue *fields=struct_heap.GetFields(hv.ToStructHandle());
                    PushVal(fields[ins.a]);   // S4：字段值入栈 retain（嵌套 struct 句柄共享实例）
                    ReleaseVal(hv);           // 释放弹出的对象句柄引用
                    return true;
                }
                // S5：Native 槽按宿主真实偏移读取标量字段（字段顺序须与脚本声明一致）。
                // D4：布局以宿主注册的 NativeStructInfo 为准（文件侧 StructDef 仅作类型标识），
                // 并校验 offset+size 落在宿主声明尺寸内——重加载伪造 offset 无法越权寻址。
                {
                    const NativeStructInfo *nsi=module?module->GetNativeStructInfo(ins.b):nullptr;
                    if(!nsi || nsi->fields.empty() || ins.a<0 || static_cast<size_t>(ins.a)>=nsi->fields.size())
                    {
                        ReleaseVal(hv);
                        error="bytecode get field index out of range";
                        return false;
                    }
                    const FieldDef &fd=nsi->fields[static_cast<size_t>(ins.a)];
                    if(fd.offset<0 || fd.size<=0
                        || static_cast<uint64_t>(fd.offset)+static_cast<uint64_t>(fd.size)>static_cast<uint64_t>(nsi->size))
                    {
                        ReleaseVal(hv);
                        error="bytecode get field native offset out of range";
                        return false;
                    }
                    void *addr=static_cast<char *>(slot->native_ptr)+fd.offset;
                    AstValue fv;
                    if(!ReadHostGlobal(fd.type.kind,addr,fv))
                    {
                        ReleaseVal(hv);
                        error="bytecode get field unsupported native field type";
                        return false;
                    }
                    PushVal(fv);
                    ReleaseVal(hv);
                    return true;
                }
            }

            case OpCode::SetField:
            {
                bool ok=false;
                AstValue value=PopValue(value_stack,ok);   // 栈顶=待写字段值
                if(!ok)
                {
                    error="bytecode set field value underflow";
                    return false;
                }
                AstValue hv=PopValue(value_stack,ok);      // 次顶=对象句柄
                if(!ok)
                {
                    ReleaseVal(value);
                    error="bytecode set field handle underflow";
                    return false;
                }
                if(hv.type!=TokenType::Struct)
                {
                    ReleaseVal(value);
                    ReleaseVal(hv);   // A6：错误路径释放句柄弹出值（容器句柄会泄漏）
                    error="bytecode set field on non-struct";
                    return false;
                }
                StructHeap::Slot *slot=struct_heap.Resolve(hv.ToStructHandle());
                if(!slot)
                {
                    ReleaseVal(value);
                    ReleaseVal(hv);
                    error="bytecode set field invalid handle";
                    return false;
                }
                if(static_cast<int32_t>(slot->type_id)!=ins.b)
                {
                    ReleaseVal(value);
                    ReleaseVal(hv);
                    error="bytecode set field type mismatch";
                    return false;
                }
                if(slot->kind==StructHeap::SlotKind::Managed)
                {
                    if(ins.a<0 || ins.a>=slot->field_count)
                    {
                        ReleaseVal(value);
                        ReleaseVal(hv);
                        error="bytecode set field index out of range";
                        return false;
                    }
                    AstValue *fields=struct_heap.GetFields(hv.ToStructHandle());
                    ReleaseVal(fields[ins.a]);          // S4：释放旧字段值
                    fields[ins.a]=std::move(value);     // 转移新值所有权（不 retain）
                    ReleaseVal(hv);                     // 释放弹出的对象句柄引用
                    return true;
                }
                // S5：Native 槽按宿主真实偏移写入标量字段。
                // D4：同 GetField——布局以宿主 NativeStructInfo 为准并做尺寸边界校验。
                {
                    const NativeStructInfo *nsi=module?module->GetNativeStructInfo(ins.b):nullptr;
                    if(!nsi || nsi->fields.empty() || ins.a<0 || static_cast<size_t>(ins.a)>=nsi->fields.size())
                    {
                        ReleaseVal(value);
                        ReleaseVal(hv);
                        error="bytecode set field index out of range";
                        return false;
                    }
                    const FieldDef &fd=nsi->fields[static_cast<size_t>(ins.a)];
                    if(fd.offset<0 || fd.size<=0
                        || static_cast<uint64_t>(fd.offset)+static_cast<uint64_t>(fd.size)>static_cast<uint64_t>(nsi->size))
                    {
                        ReleaseVal(value);
                        ReleaseVal(hv);
                        error="bytecode set field native offset out of range";
                        return false;
                    }
                    void *addr=static_cast<char *>(slot->native_ptr)+fd.offset;
                    if(!WriteHostGlobal(fd.type.kind,addr,value))
                    {
                        ReleaseVal(value);
                        ReleaseVal(hv);
                        error="bytecode set field unsupported native field type";
                        return false;
                    }
                    ReleaseVal(value);
                    ReleaseVal(hv);
                    return true;
                }
            }

            // ═══ C4：array<T> 运行时 ═══
            // 所有权契约（镜像 C2 ArrayData）：Push/Insert/Set 转移入参句柄引用（失败由容器释放）；
            // Pop 转移末尾元素所有权出栈（不 Release）；Get 借用（PushVal retain）；Remove/Clear/Resize 内部 Release。
            // 弹出的对象句柄引用在指令末尾 ReleaseVal；标量结果直接入栈。
            case OpCode::NewArray:
            {
                if(!module){error="bytecode module not set";return false;}
                const ContainerTypeDef *cd=module->GetContainerTypeById(ins.a);
                if(!cd){error="bytecode new array unknown type id";return false;}
                if(cd->kind!=ContainerKind::Array){error="bytecode new array on non-array type";return false;}
                const uint64_t handle=struct_heap.AllocArray(ins.a);
                if(handle==0){error="bytecode array allocation failed";return false;}
                value_stack.push_back(AstValue::MakeArray(handle));   // AllocArray 已置 refcount=1
                return true;
            }

            case OpCode::ArrayLen:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode array length underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(hv);error="bytecode array length invalid handle";return false;}
                value_stack.push_back(AstValue::MakeInt(static_cast<int32_t>(ad->count)));
                ReleaseVal(hv);
                return true;
            }

            case OpCode::ArrayGet:
            {
                bool ok=false;
                AstValue iv=PopValue(value_stack,ok);
                if(!ok){error="bytecode array get index underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(iv);error="bytecode array get handle underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(iv);ReleaseVal(hv);error="bytecode array get invalid handle";return false;}
                if(!IsIntegerTag(iv.type)){ReleaseVal(iv);ReleaseVal(hv);error="bytecode array index must be an integer";return false;}
                const int64_t idx=iv.ToInt64();
                if(idx<0||idx>=static_cast<int64_t>(ad->count)){ReleaseVal(iv);ReleaseVal(hv);error="bytecode array index out of range";return false;}
                PushVal(*ad->Get(static_cast<size_t>(idx)));   // 借用元素入栈 retain
                ReleaseVal(hv);
                return true;
            }

            case OpCode::ArraySet:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok){error="bytecode array set value underflow";return false;}
                AstValue iv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(v);error="bytecode array set index underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(v);ReleaseVal(iv);error="bytecode array set handle underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(v);ReleaseVal(iv);ReleaseVal(hv);error="bytecode array set invalid handle";return false;}
                if(!IsIntegerTag(iv.type)){ReleaseVal(v);ReleaseVal(iv);ReleaseVal(hv);error="bytecode array index must be an integer";return false;}
                const int64_t idx=iv.ToInt64();
                if(idx<0||idx>=static_cast<int64_t>(ad->count)){ReleaseVal(v);ReleaseVal(iv);ReleaseVal(hv);error="bytecode array index out of range";return false;}
                PushVal(v);                                    // 结果留栈（retain 借用）
                ad->Set(static_cast<size_t>(idx),std::move(v));   // 转移原引用入数组（Release 旧元素）
                ReleaseVal(hv);
                return true;
            }

            case OpCode::ArrayPush:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok){error="bytecode array push value underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(v);error="bytecode array push handle underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(v);ReleaseVal(hv);error="bytecode array push invalid handle";return false;}
                if(!ad->Push(std::move(v))){ReleaseVal(hv);error="bytecode array push failed";return false;}   // 失败时 Push 已释放 v
                value_stack.push_back(AstValue::MakeInt(static_cast<int32_t>(ad->count)));
                ReleaseVal(hv);
                return true;
            }

            case OpCode::ArrayPop:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode array pop underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(hv);error="bytecode array pop invalid handle";return false;}
                AstValue out;
                if(ad->Pop(out))
                    value_stack.push_back(std::move(out));   // 转移末尾元素所有权出栈（不 retain）
                else
                    value_stack.push_back(AstValue::MakeVoid());   // 空数组 → Void
                ReleaseVal(hv);
                return true;
            }

            case OpCode::ArrayInsert:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok){error="bytecode array insert value underflow";return false;}
                AstValue iv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(v);error="bytecode array insert index underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(v);ReleaseVal(iv);error="bytecode array insert handle underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(v);ReleaseVal(iv);ReleaseVal(hv);error="bytecode array insert invalid handle";return false;}
                if(!IsIntegerTag(iv.type)){ReleaseVal(v);ReleaseVal(iv);ReleaseVal(hv);error="bytecode array index must be an integer";return false;}
                const int64_t idx=iv.ToInt64();
                const bool in_range=(idx>=0&&idx<=static_cast<int64_t>(ad->count));
                bool done=false;
                if(in_range)
                    done=ad->Insert(static_cast<size_t>(idx),std::move(v));   // 转移 v（失败由 Insert 释放）
                else
                    ReleaseVal(v);                                            // 越界不插入，释放弹出值引用
                value_stack.push_back(AstValue::MakeBool(done));
                ReleaseVal(hv);
                return true;
            }

            case OpCode::ArrayRemove:
            {
                bool ok=false;
                AstValue iv=PopValue(value_stack,ok);
                if(!ok){error="bytecode array remove index underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(iv);error="bytecode array remove handle underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(iv);ReleaseVal(hv);error="bytecode array remove invalid handle";return false;}
                if(!IsIntegerTag(iv.type)){ReleaseVal(iv);ReleaseVal(hv);error="bytecode array index must be an integer";return false;}
                const int64_t idx=iv.ToInt64();
                const bool done=(idx>=0&&idx<static_cast<int64_t>(ad->count)&&ad->Remove(static_cast<size_t>(idx)));
                value_stack.push_back(AstValue::MakeBool(done));
                ReleaseVal(hv);
                return true;
            }

            case OpCode::ArrayResize:
            {
                bool ok=false;
                AstValue nv=PopValue(value_stack,ok);
                if(!ok){error="bytecode array resize size underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(nv);error="bytecode array resize handle underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(nv);ReleaseVal(hv);error="bytecode array resize invalid handle";return false;}
                if(!IsIntegerTag(nv.type)){ReleaseVal(nv);ReleaseVal(hv);error="bytecode array size must be an integer";return false;}
                const int64_t n=nv.ToInt64();
                if(n<0){ReleaseVal(nv);ReleaseVal(hv);error="bytecode array resize negative size";return false;}
                const bool done=ad->Resize(static_cast<size_t>(n));   // A7：OOM 不再静默报成功
                ReleaseVal(nv);
                value_stack.push_back(AstValue::MakeBool(done));
                ReleaseVal(hv);
                return true;
            }

            case OpCode::ArrayClear:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode array clear underflow";return false;}
                ArrayData *ad=struct_heap.GetArray(hv.ToContainerHandle());
                if(!ad){ReleaseVal(hv);error="bytecode array clear invalid handle";return false;}
                ad->Clear();
                value_stack.push_back(AstValue::MakeVoid());
                ReleaseVal(hv);
                return true;
            }

            case OpCode::NewMap:
            {
                if(!module){error="bytecode module not set";return false;}
                const ContainerTypeDef *cd=module->GetContainerTypeById(ins.a);
                if(!cd){error="bytecode new map unknown type id";return false;}
                if(cd->kind!=ContainerKind::Map){error="bytecode new map on non-map type";return false;}
                const uint64_t handle=struct_heap.AllocMap(ins.a);
                if(handle==0){error="bytecode map allocation failed";return false;}
                value_stack.push_back(AstValue::MakeMap(handle));   // AllocMap 已置 refcount=1
                return true;
            }

            case OpCode::MapLen:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode map length underflow";return false;}
                HashData *hd=struct_heap.GetMap(hv.ToContainerHandle());
                if(!hd){ReleaseVal(hv);error="bytecode map length invalid handle";return false;}
                value_stack.push_back(AstValue::MakeInt(static_cast<int32_t>(hd->Length())));
                ReleaseVal(hv);
                return true;
            }

            case OpCode::MapGet:
            {
                bool ok=false;
                AstValue kv=PopValue(value_stack,ok);
                if(!ok){error="bytecode map get key underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(kv);error="bytecode map get handle underflow";return false;}
                HashData *hd=struct_heap.GetMap(hv.ToContainerHandle());
                if(!hd){ReleaseVal(kv);ReleaseVal(hv);error="bytecode map get invalid handle";return false;}
                AstValue out;
                if(!hd->Get(DevilKey::FromValue(kv),out)){ReleaseVal(kv);ReleaseVal(hv);error="bytecode map key not found";return false;}
                PushVal(out);   // 借用元素入栈 retain
                ReleaseVal(kv);
                ReleaseVal(hv);
                return true;
            }

            case OpCode::MapGetDefault:
            {
                bool ok=false;
                AstValue dv=PopValue(value_stack,ok);
                if(!ok){error="bytecode map get default underflow";return false;}
                AstValue kv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(dv);error="bytecode map get default key underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(dv);ReleaseVal(kv);error="bytecode map get default handle underflow";return false;}
                HashData *hd=struct_heap.GetMap(hv.ToContainerHandle());
                if(!hd){ReleaseVal(dv);ReleaseVal(kv);ReleaseVal(hv);error="bytecode map get default invalid handle";return false;}
                AstValue out;
                if(hd->Get(DevilKey::FromValue(kv),out))
                {
                    PushVal(out);        // 命中：借用元素 retain
                    ReleaseVal(dv);      // 丢弃未用默认值引用
                }
                else
                {
                    value_stack.push_back(std::move(dv));   // 未命中：转移默认值引用入栈
                }
                ReleaseVal(kv);
                ReleaseVal(hv);
                return true;
            }

            case OpCode::MapSet:
            {
                bool ok=false;
                AstValue v=PopValue(value_stack,ok);
                if(!ok){error="bytecode map set value underflow";return false;}
                AstValue kv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(v);error="bytecode map set key underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(v);ReleaseVal(kv);error="bytecode map set handle underflow";return false;}
                HashData *hd=struct_heap.GetMap(hv.ToContainerHandle());
                if(!hd){ReleaseVal(v);ReleaseVal(kv);ReleaseVal(hv);error="bytecode map set invalid handle";return false;}
                PushVal(v);                                       // 结果留栈（retain 借用）
                hd->Set(DevilKey::FromValue(kv),std::move(v));    // 转移原引用（覆盖 Release 旧值；失败由 Set 释放）
                ReleaseVal(kv);
                ReleaseVal(hv);
                return true;
            }

            case OpCode::MapHas:
            {
                bool ok=false;
                AstValue kv=PopValue(value_stack,ok);
                if(!ok){error="bytecode map has key underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(kv);error="bytecode map has handle underflow";return false;}
                HashData *hd=struct_heap.GetMap(hv.ToContainerHandle());
                if(!hd){ReleaseVal(kv);ReleaseVal(hv);error="bytecode map has invalid handle";return false;}
                value_stack.push_back(AstValue::MakeBool(hd->Has(DevilKey::FromValue(kv))));
                ReleaseVal(kv);
                ReleaseVal(hv);
                return true;
            }

            case OpCode::MapRemove:
            {
                bool ok=false;
                AstValue kv=PopValue(value_stack,ok);
                if(!ok){error="bytecode map remove key underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(kv);error="bytecode map remove handle underflow";return false;}
                HashData *hd=struct_heap.GetMap(hv.ToContainerHandle());
                if(!hd){ReleaseVal(kv);ReleaseVal(hv);error="bytecode map remove invalid handle";return false;}
                value_stack.push_back(AstValue::MakeBool(hd->Remove(DevilKey::FromValue(kv))));
                ReleaseVal(kv);
                ReleaseVal(hv);
                return true;
            }

            case OpCode::MapClear:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode map clear underflow";return false;}
                HashData *hd=struct_heap.GetMap(hv.ToContainerHandle());
                if(!hd){ReleaseVal(hv);error="bytecode map clear invalid handle";return false;}
                hd->Clear();
                value_stack.push_back(AstValue::MakeVoid());
                ReleaseVal(hv);
                return true;
            }

            case OpCode::MapKeys:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode map keys underflow";return false;}
                HashData *hd=struct_heap.GetMap(hv.ToContainerHandle());
                if(!hd){ReleaseVal(hv);error="bytecode map keys invalid handle";return false;}
                if(!module){ReleaseVal(hv);error="bytecode module not set";return false;}
                const ContainerTypeDef *cd=module->GetContainerTypeById(ins.a);
                if(!cd||cd->kind!=ContainerKind::Array){ReleaseVal(hv);error="bytecode map keys unknown array type";return false;}
                const uint64_t ah=struct_heap.AllocArray(ins.a);
                if(ah==0){ReleaseVal(hv);error="bytecode map keys allocation failed";return false;}
                ArrayData *ad=struct_heap.GetArray(ah);
                // F2：沿插入序链快照（覆盖键不移动位置；删除的槽位不在链上）
                for(size_t i=hd->FirstIndex();i!=HashData::NIL;i=hd->NextIndex(i))
                {
                    const HashData::Entry *e=hd->EntryAt(i);
                    if(!e)break;   // 内部损坏防御
                    if(!ad->Push(KeyToValue(e->key)))   // 键为标量/string；失败仅 OOM（Push 已释放入参）
                    {
                        struct_heap.Release(ah);        // 释放半成品快照（refcount 1→0）
                        ReleaseVal(hv);
                        error="bytecode map keys push failed";
                        return false;
                    }
                }
                value_stack.push_back(AstValue::MakeArray(ah));   // 快照数组 refcount=1，不 retain
                ReleaseVal(hv);
                return true;
            }

            case OpCode::NewSet:
            {
                if(!module){error="bytecode module not set";return false;}
                const ContainerTypeDef *cd=module->GetContainerTypeById(ins.a);
                if(!cd){error="bytecode new set unknown type id";return false;}
                if(cd->kind!=ContainerKind::Set){error="bytecode new set on non-set type";return false;}
                const uint64_t handle=struct_heap.AllocSet(ins.a);
                if(handle==0){error="bytecode set allocation failed";return false;}
                value_stack.push_back(AstValue::MakeSet(handle));   // AllocSet 已置 refcount=1
                return true;
            }

            case OpCode::SetLen:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode set length underflow";return false;}
                HashData *hd=struct_heap.GetSet(hv.ToContainerHandle());
                if(!hd){ReleaseVal(hv);error="bytecode set length invalid handle";return false;}
                value_stack.push_back(AstValue::MakeInt(static_cast<int32_t>(hd->Length())));
                ReleaseVal(hv);
                return true;
            }

            case OpCode::SetAdd:
            {
                bool ok=false;
                AstValue kv=PopValue(value_stack,ok);
                if(!ok){error="bytecode set add key underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(kv);error="bytecode set add handle underflow";return false;}
                HashData *hd=struct_heap.GetSet(hv.ToContainerHandle());
                if(!hd){ReleaseVal(kv);ReleaseVal(hv);error="bytecode set add invalid handle";return false;}
                value_stack.push_back(AstValue::MakeBool(hd->Add(DevilKey::FromValue(kv))));   // 是否新插入
                ReleaseVal(kv);
                ReleaseVal(hv);
                return true;
            }

            case OpCode::SetHas:
            {
                bool ok=false;
                AstValue kv=PopValue(value_stack,ok);
                if(!ok){error="bytecode set has key underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(kv);error="bytecode set has handle underflow";return false;}
                HashData *hd=struct_heap.GetSet(hv.ToContainerHandle());
                if(!hd){ReleaseVal(kv);ReleaseVal(hv);error="bytecode set has invalid handle";return false;}
                value_stack.push_back(AstValue::MakeBool(hd->Has(DevilKey::FromValue(kv))));
                ReleaseVal(kv);
                ReleaseVal(hv);
                return true;
            }

            case OpCode::SetRemove:
            {
                bool ok=false;
                AstValue kv=PopValue(value_stack,ok);
                if(!ok){error="bytecode set remove key underflow";return false;}
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){ReleaseVal(kv);error="bytecode set remove handle underflow";return false;}
                HashData *hd=struct_heap.GetSet(hv.ToContainerHandle());
                if(!hd){ReleaseVal(kv);ReleaseVal(hv);error="bytecode set remove invalid handle";return false;}
                value_stack.push_back(AstValue::MakeBool(hd->Remove(DevilKey::FromValue(kv))));
                ReleaseVal(kv);
                ReleaseVal(hv);
                return true;
            }

            case OpCode::SetClear:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode set clear underflow";return false;}
                HashData *hd=struct_heap.GetSet(hv.ToContainerHandle());
                if(!hd){ReleaseVal(hv);error="bytecode set clear invalid handle";return false;}
                hd->Clear();
                value_stack.push_back(AstValue::MakeVoid());
                ReleaseVal(hv);
                return true;
            }

            case OpCode::SetKeys:
            {
                bool ok=false;
                AstValue hv=PopValue(value_stack,ok);
                if(!ok){error="bytecode set keys underflow";return false;}
                HashData *hd=struct_heap.GetSet(hv.ToContainerHandle());
                if(!hd){ReleaseVal(hv);error="bytecode set keys invalid handle";return false;}
                if(!module){ReleaseVal(hv);error="bytecode module not set";return false;}
                const ContainerTypeDef *cd=module->GetContainerTypeById(ins.a);
                if(!cd||cd->kind!=ContainerKind::Array){ReleaseVal(hv);error="bytecode set keys unknown array type";return false;}
                const uint64_t ah=struct_heap.AllocArray(ins.a);
                if(ah==0){ReleaseVal(hv);error="bytecode set keys allocation failed";return false;}
                ArrayData *ad=struct_heap.GetArray(ah);
                // F2：沿插入序链快照（去重插入的元素按首次插入次序输出）
                for(size_t i=hd->FirstIndex();i!=HashData::NIL;i=hd->NextIndex(i))
                {
                    const HashData::Entry *e=hd->EntryAt(i);
                    if(!e)break;   // 内部损坏防御
                    if(!ad->Push(KeyToValue(e->key)))   // 元素为标量/string；失败仅 OOM（Push 已释放入参）
                    {
                        struct_heap.Release(ah);        // 释放半成品快照（refcount 1→0）
                        ReleaseVal(hv);
                        error="bytecode set keys push failed";
                        return false;
                    }
                }
                value_stack.push_back(AstValue::MakeArray(ah));   // 快照数组 refcount=1，不 retain
                ReleaseVal(hv);
                return true;
            }

            // F3：范围 for 的迭代原语。游标是 Int 局部（builder 初始化为 -1=尚未开始）：
            // 数组游标=下标；哈希游标=B5 的 gen|index 打包值，槽复用后旧游标代际失配→提前结束。
            // 容器句柄从 a 局部槽"借用"（不 pop、不 retain，句柄由该局部随帧释放）。
            // 容器种类由句柄槽自身判定，不依赖编译期 container_id；
            // 迭代期间增删容器为未定义行为，但只能"提前结束"不得崩溃：
            // 越界/失活条目、失效句柄一律返回 false（游标不前移）。
            case OpCode::IterNext:
            {
                if(ins.a<0||ins.b<0||ins.c<0){error="bytecode iter next local out of range";return false;}
                const size_t hi=frame.base+static_cast<size_t>(ins.a);
                const size_t ci=frame.base+static_cast<size_t>(ins.b);
                const size_t vi=frame.base+static_cast<size_t>(ins.c);
                if(ins.a<0 || ins.b<0 || hi>=value_stack.size()||ci>=value_stack.size()||vi>=value_stack.size())
                {error="bytecode iter next local out of range";return false;}
                const AstValue hv=value_stack[hi];
                const int64_t cur=value_stack[ci].ToInt64();
                AstValue out=AstValue::MakeVoid();
                bool have=false;
                int64_t next=cur;
                if(hv.IsContainer()&&!hv.IsNullContainer())
                {
                    const uint64_t h=hv.ToContainerHandle();
                    if(ArrayData *ad=struct_heap.GetArray(h))
                    {
                        const int64_t idx=cur+1;   // 数组游标即下标
                        if(idx>=0&&idx<static_cast<int64_t>(ad->Length()))
                        {
                            if(const AstValue *ep=ad->Get(static_cast<size_t>(idx)))
                            {out=*ep;RetainVal(out);have=true;next=idx;}
                        }
                    }
                    else
                    {
                        HashData *hd=struct_heap.GetMap(h);
                        const bool is_map=(hd!=nullptr);
                        if(!is_map)hd=struct_heap.GetSet(h);
                        if(hd)
                        {
                            const int64_t ni=(cur<0)?hd->FirstCursor():hd->NextCursor(cur);   // B5：打包游标
                            const HashData::Entry *e=(ni<0)?nullptr:hd->EntryAt(static_cast<uint32_t>(static_cast<uint64_t>(ni)));
                            if(e&&e->live)
                            {
                                out=is_map?e->value:KeyToValue(e->key);   // map 取值（借用需 retain），set 取键（新建）
                                if(is_map)RetainVal(out);
                                have=true;next=ni;
                            }
                        }
                    }
                }
                if(have)
                {
                    ReleaseVal(value_stack[ci]);
                    value_stack[ci]=AstValue::MakeInt64(next);
                    ReleaseVal(value_stack[vi]);
                    value_stack[vi]=std::move(out);
                }
                value_stack.push_back(AstValue::MakeBool(have));
                return true;
            }

            case OpCode::IterKey:
            {
                if(ins.a<0||ins.b<0){error="bytecode iter key local out of range";return false;}
                const size_t hi=frame.base+static_cast<size_t>(ins.a);
                const size_t ci=frame.base+static_cast<size_t>(ins.b);
                if(ins.a<0 || ins.b<0 || hi>=value_stack.size()||ci>=value_stack.size())
                {error="bytecode iter key local out of range";return false;}
                const AstValue hv=value_stack[hi];
                const int64_t cur=value_stack[ci].ToInt64();
                AstValue out=AstValue::MakeVoid();
                if(hv.IsContainer()&&!hv.IsNullContainer())
                {
                    const uint64_t h=hv.ToContainerHandle();
                    if(ArrayData *ad=struct_heap.GetArray(h))
                    {
                        if(cur>=0&&static_cast<size_t>(cur)<ad->Length())out=AstValue::MakeInt(static_cast<int32_t>(cur));
                    }
                    else
                    {
                        // B5：解包 gen|index 游标并校验代际，失配给 Void（键读取失败不中断循环）
                        HashData *hd=struct_heap.GetMap(h);
                        if(!hd)hd=struct_heap.GetSet(h);
                        if(hd&&cur>=0)
                        {
                            const uint32_t g=static_cast<uint32_t>(static_cast<uint64_t>(cur)>>32);
                            const HashData::Entry *e=hd->EntryAt(static_cast<uint32_t>(static_cast<uint64_t>(cur)));
                            if(e&&e->live&&e->gen==g)out=KeyToValue(e->key);
                        }
                    }
                }
                value_stack.push_back(out);   // 游标失效时给 Void，不中断循环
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
                if(ins.a<0 || index>=value_stack.size())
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
                    if(ins.b<0 || other>=value_stack.size())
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
                ReleaseVal(value_stack[index]);   // A4：覆盖局部槽须释放旧值（与 StoreLocal 一致）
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
                if(ins.a<0 || index>=value_stack.size())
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
                    if(ins.b<0 || other>=value_stack.size())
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
                    || lhs.type==TokenType::String || rhs.type==TokenType::String
                    || lhs.type==TokenType::Struct || rhs.type==TokenType::Struct)
                {
                    //64 位操作数按原生宽度比较，避免 double 舍入（>2^53 失真）；
                    //string 操作数走 CompareValues（字典序/混合类型受控错误，M2/M3）；
                    //S4：struct 操作数走 CompareValues 句柄身份比较（仅 Eq/Ne）。
                    //此处按引用读局部、rhs 为瞬态拷贝，不产生所有权，无需 retain/release。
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
                else if(lhs.type==TokenType::UInt || rhs.type==TokenType::UInt)
                {
                    //A1：与 CompareValues 对齐——UInt 参与按 C 无符号域比较；
                    //旧实现走 ToDouble，与栈式比较的有符号 ToInt 语义不一致。
                    const unsigned ua=lhs.ToUInt();
                    const unsigned ub=rhs.ToUInt();
                    switch(ins.op)
                    {
                        case OpCode::JumpIfLocalGeConst: case OpCode::JumpIfLocalGeLocal: cond=ua>=ub; break;
                        case OpCode::JumpIfLocalGtConst: case OpCode::JumpIfLocalGtLocal: cond=ua>ub; break;
                        case OpCode::JumpIfLocalLeConst: case OpCode::JumpIfLocalLeLocal: cond=ua<=ub; break;
                        case OpCode::JumpIfLocalLtConst: case OpCode::JumpIfLocalLtLocal: cond=ua<ub; break;
                        case OpCode::JumpIfLocalEqConst: case OpCode::JumpIfLocalEqLocal: cond=ua==ub; break;
                        case OpCode::JumpIfLocalNeConst: case OpCode::JumpIfLocalNeLocal: cond=ua!=ub; break;
                        default: break;
                    }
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
                AstValue cv=CastToType(v,static_cast<TokenType>(ins.a));
                PushVal(cv);       // S4：结果入栈 retain（struct 保留句柄时与下方 release 抵消）
                ReleaseVal(v);     // 释放弹出的源操作数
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
                    ReleaseVal(rhs);   // A5：错误路径释放已弹出的 rhs
                    error="bytecode binary op underflow";
                    return false;
                }

                if(ins.op==OpCode::Add)
                {
                    AstValue out;
                    if(!StrictAdd(lhs,rhs,out,error))
                    {
                        ReleaseVal(lhs);   // S4：错误路径释放弹出操作数
                        ReleaseVal(rhs);
                        return false;
                    }
                    ReleaseVal(lhs);
                    ReleaseVal(rhs);
                    value_stack.push_back(std::move(out));
                    return true;
                }

                {
                    AstValue out=BinaryNumeric(lhs,rhs,ins.op);
                    ReleaseVal(lhs);
                    ReleaseVal(rhs);
                    value_stack.push_back(std::move(out));
                }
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
                ReleaseVal(v);   // S4：一元运算消费操作数
                value_stack.push_back(NegValue(v));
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
                ReleaseVal(v);   // S4：一元运算消费操作数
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
                ReleaseVal(v);   // S4：一元运算消费操作数
                value_stack.push_back(BitNotValue(v));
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
                    ReleaseVal(rhs);   // A5：错误路径释放已弹出的 rhs
                    error="bytecode bit op underflow";
                    return false;
                }
                {
                    AstValue out=BinaryNumeric(lhs,rhs,ins.op);
                    ReleaseVal(lhs);   // S4：位运算消费操作数
                    ReleaseVal(rhs);
                    value_stack.push_back(std::move(out));
                }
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
                    ReleaseVal(rhs);   // A5：错误路径释放已弹出的 rhs
                    error="bytecode compare underflow";
                    return false;
                }
                AstValue cv=CompareValues(lhs,rhs,ins.op,error);
                ReleaseVal(lhs);   // S4：比较消费操作数（struct 按句柄身份）
                ReleaseVal(rhs);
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
                    ReleaseVal(rhs);   // A5：错误路径释放已弹出的 rhs
                    error="bytecode logical op underflow";
                    return false;
                }
                const bool a=lhs.ToBool();
                const bool b=rhs.ToBool();
                ReleaseVal(lhs);   // S4：逻辑运算消费操作数
                ReleaseVal(rhs);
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
                ReleaseVal(cond);   // S4：条件值消费后即释放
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
                    {
                        ReleaseVal(arg);   // S4：错误路径释放实参
                        return false;
                    }
                    ReleaseVal(arg);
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

                // S5：从脚本 native 声明取结构体类型信息，供编组与 native 返回入堆。
                NativeCallContext nctx;
                nctx.heap=&struct_heap;
                if(const NativeImport *ni=module->FindNativeImport(name))
                {
                    nctx.param_types=&ni->param_types;
                    if(ni->result_type.IsStruct())
                    {
                        nctx.result_struct_id=ni->result_type.struct_id;
                        if(const NativeStructInfo *nsi=module->GetNativeStructInfo(nctx.result_struct_id))
                            nctx.result_deleter=nsi->deleter;
                    }
                }

                AstValue out;
                if(!CallNativeFunc(map,arg_buffer,string_list,out,&nctx))
                {
                    for(const AstValue &av:arg_buffer)
                        ReleaseVal(av);   // S4：错误路径释放转移入缓冲的实参
                    arg_buffer.clear();
                    string_list.clear();
                    error="bytecode call native failed: "+name;
                    return false;
                }

                // 瞬态实参缓冲在调用完成后即清空：保证指令边界保存点不变量（阶段10）。
                for(const AstValue &av:arg_buffer)
                    ReleaseVal(av);   // S4：释放转移入缓冲的实参引用
                arg_buffer.clear();
                string_list.clear();

                // S5：struct 返回经 WrapNative 已带 refcount=1，所有权随 out 转移入栈（不再 retain）；
                // 标量返回 push 无副作用。与 NewStruct 的转移语义一致。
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
                //L2：压帧前校验实参数与形参数一致，防止错误 arity 别名 caller 操作数槽。
                if(argc!=callee->param_count)
                {
                    error="bytecode call func param count mismatch: "+name;
                    return false;
                }
                //X6：畸形被调函数防御（负计数会在局部槽 reserve 处 cast 成巨量 size_t）。
                if(callee->local_count<0 || callee->param_count<0 || callee->local_count<callee->param_count)
                {
                    error="bytecode callee invalid local/param count: "+name;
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
                // S4：帧弹出前释放本帧局部槽（含实参/临时）持有的 struct 引用。
                for(size_t i=base;i<value_stack.size();++i)
                    ReleaseVal(value_stack[i]);
                if(value_stack.size()>base)
                    value_stack.resize(base);

                if(callstack.empty())
                {
                    ReleaseVal(last_result);      // S4：释放上次结果
                    last_result=std::move(ret);   // 转移返回值所有权（不 retain）
                    return false;
                }

                value_stack.push_back(std::move(ret));   // 转移返回值到 caller 栈（不 retain）
                return true;
            }
        }

        error="bytecode unknown opcode";
        return false;
    }

    // ── 阶段10：执行状态保存/恢复 ─────────────────────────────────────────
    // DBCS v3 布局（独立于模块格式 DBCM v6；向后兼容读取 v2）：
    //   header: magic(u32 'DBCS') + version(u32=3) + program fingerprint(u64)
    //   [1] value_stack:  count(u32) + WriteValue*
    //   [2] callstack:    count(u32) + {函数限定名(string), pc(u64), base(u64)}*
    //   [3] global_values: count(u32) + WriteValue*（脚本侧全局快照；宿主绑定全局归宿主）
    //   [4] last_result:  WriteValue
    //   [5] VMState:      u32（保存点只可能 Pause/Stop：有帧=Pause，无帧=Stop）
    //   [6] error:        string
    //   [7] instance heap: count(u32) + 记录*。每条记录公共头 index/generation/type_id/refcount(u32)，
    //       v3 再写 kind(u32)（SlotKind），按 kind 分支载荷：
    //         Managed(0): field_count(i32) + WriteValue*
    //         Array(2):   count(u32) + WriteValue*（元素）
    //         Map(3):     count(u32) + {WriteKey, WriteValue}*（沿插入序链；载入同序重插）
    //         Set(4):     count(u32) + WriteKey*
    //       v2 记录无 kind 字段，恒按 Managed 旧布局解析（field_count(i32)+WriteValue*）。
    //       仅 live 槽；按原 index/generation 精确重建，句柄无需重映射。struct/容器值在 [1]/[3]/[4]
    //       经 WriteValue 写完整 u64 句柄；refcount 由记录单独恢复（元素/字段句柄按整数拷贝，不 retain）。
    // 不保存：module/Frame.func 指针（按限定名重解析）、native 绑定（宿主重绑）、
    // arg_buffer/string_list（瞬态）、fast_* 标志（Deserialize 重算）。
    // S6/C7 限制：native 实例（宿主指针）不可序列化——存在任何 live native 槽时 SaveState 返回 false，
    // 宿主须在无 native 实例的保存点存档，LoadState 后重新绑定/重建 native 对象。

    bool BytecodeVM::SaveState(std::vector<uint8_t> &out) const
    {
        namespace io=bytecode_io;
            // D11：先写入局部缓冲，全部成功后才一次性提交给 out；
            // 任何中途失败 out 保持调用前原样，不会留下半截 blob 被误用
            std::vector<uint8_t> out_data;

        if(!module)
            return false;

        // 保存点不变量：瞬态实参缓冲必为空（指令边界，非 native 调用中途）。
        if(!arg_buffer.empty() || !string_list.empty())
            return false;

        const uint64_t fingerprint=module->ComputeFingerprint();
        if(fingerprint==0)
            return false;

        // [7] 预扫描：收集 live managed/容器槽；任何 live native 槽 → 拒绝（宿主指针不可持久化）。
        std::vector<uint32_t> live_slots;
        for(uint32_t i=0;i<struct_heap.GetSlotCount();++i)
        {
            const StructHeap::Slot *s=struct_heap.PeekSlot(i);
            if(!s||!s->live)continue;
            if(s->kind==StructHeap::SlotKind::Native)
                return false;
            live_slots.push_back(i);
        }
        // 校验 owning 槽中的 struct/容器句柄均指向对应 live 槽（防悬空句柄被持久化）。
        auto handle_ok=[&](const AstValue &v)->bool
        {
            const bool is_struct=(v.type==TokenType::Struct);
            if(!is_struct && !v.IsContainer())return true;
            const uint64_t h=is_struct?v.ToStructHandle():v.ToContainerHandle();
            if(h==0)return true;
            const StructHeap::Slot *s=struct_heap.PeekSlot(static_cast<uint32_t>(h&0xFFFFFFFFu));
            if(!s||!s->live||s->generation!=static_cast<uint32_t>(h>>32))return false;
            if(is_struct)return s->kind==StructHeap::SlotKind::Managed;
            const StructHeap::SlotKind want=(v.type==TokenType::Array)?StructHeap::SlotKind::Array
                :(v.type==TokenType::Map)?StructHeap::SlotKind::Map:StructHeap::SlotKind::Set;
            return s->kind==want;
        };
        for(const AstValue &v:value_stack)if(!handle_ok(v))return false;
        for(const AstValue &v:global_values)if(!handle_ok(v))return false;
        if(!handle_ok(last_result))return false;

        out_data.clear();
        const uint32_t magic=0x53434244; // DBCS
        const uint32_t version=3;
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

        // [7] instance heap：逐 live 槽写公共头 + kind + 分支载荷（managed 字段 / 容器元素键值）。
        const uint32_t heap_count=static_cast<uint32_t>(live_slots.size());
        io::WriteBytes(out_data,&heap_count,sizeof(heap_count));
        for(uint32_t idx:live_slots)
        {
            const StructHeap::Slot *s=struct_heap.PeekSlot(idx);
            io::WriteBytes(out_data,&idx,sizeof(idx));
            const uint32_t gen=s->generation;
            const uint32_t tid=s->type_id;
            const uint32_t rc=s->refcount;
            const uint32_t kind=static_cast<uint32_t>(s->kind);
            io::WriteBytes(out_data,&gen,sizeof(gen));
            io::WriteBytes(out_data,&tid,sizeof(tid));
            io::WriteBytes(out_data,&rc,sizeof(rc));
            io::WriteBytes(out_data,&kind,sizeof(kind));
            if(s->kind==StructHeap::SlotKind::Managed)
            {
                const int32_t fc=s->field_count;
                io::WriteBytes(out_data,&fc,sizeof(fc));
                for(int32_t f=0;f<fc;++f)
                    if(!io::WriteValue(out_data,s->fields[f]))
                        return false;
            }
            else if(s->kind==StructHeap::SlotKind::Array)
            {
                const ArrayData *ad=static_cast<const ArrayData *>(s->container);
                const uint32_t cnt=static_cast<uint32_t>(ad->count);
                io::WriteBytes(out_data,&cnt,sizeof(cnt));
                for(uint32_t e=0;e<cnt;++e)
                    if(!io::WriteValue(out_data,ad->data[e]))
                        return false;
            }
            else   // Map / Set：F2 沿插入序链写键（map 再写值）；载入按同序重插，插入序得以还原。
            {
                const HashData *hd=static_cast<const HashData *>(s->container);
                const uint32_t cnt=static_cast<uint32_t>(hd->count);
                io::WriteBytes(out_data,&cnt,sizeof(cnt));
                uint32_t written=0;
                for(size_t i=hd->FirstIndex();i!=HashData::NIL && written<cnt;i=hd->NextIndex(i))
                {
                    const HashData::Entry *e=hd->EntryAt(i);
                    if(!e)break;
                    if(!WriteKey(out_data,e->key))
                        return false;
                    if(s->kind==StructHeap::SlotKind::Map)
                        if(!io::WriteValue(out_data,e->value))
                            return false;
                    ++written;
                }
                if(written!=cnt)
                    return false;   // 计数与插入序链不一致 → 内部损坏
            }
        }
        out.swap(out_data);   // D11：全部写入成功后才原子提交给调用方缓冲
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

        // D1 兜底：预检之外的分配失败（恶意 blob 触发 reserve/resize bad_alloc 等）
        // 在此统一转为“加载失败”，既不崩溃，也不留下半提交状态（临时量随栈展开析构）。
        try
        {
            size_t offset=0;
            uint32_t magic=0;
            uint32_t version=0;
            uint64_t fingerprint=0;
            if(!io::ReadBytes(data,offset,&magic,sizeof(magic))
                || !io::ReadBytes(data,offset,&version,sizeof(version)))
                return fail("truncated header");
            if(magic!=0x53434244 || (version!=2 && version!=3))
                return fail("bad magic/version");
            if(!io::ReadBytes(data,offset,&fingerprint,sizeof(fingerprint)))
                return fail("truncated fingerprint");

            // 程序一致性：状态只对同一份字节码有效（防止恢复到重编译后的不同程序）。
            const uint64_t current=module->ComputeFingerprint();
            if(current==0 || fingerprint!=current)
                return fail("program fingerprint mismatch");

            // D1：恶意 blob 预检。每个“条目数”字段须同时满足：
            //   ① 不超过绝对上限 kBlobCountCap；② 不超过剩余字节 ÷ 该段单条最小编码长度。
            //   最小长度：value 段 4（tag u32）；frame 20（name 长度域 4 + pc 8 + base 8）；
            //   heap 记录 20（四个 u32 头；v3 实际 24 起）；array/字段条目 4；
            //   map 条目 12（key>=8 + value>=4）；set 条目 8（key>=4+4）。
            //   reserve/resize 由此被限制在输入规模的线性倍数内；残余 bad_alloc 由函数尾部 catch 兜底。
            constexpr uint32_t kBlobCountCap=1u<<24;   // 任何条目数绝对上限（16M）
            const size_t total=data.size();
            auto rem=[&]()->size_t{return offset<=total?total-offset:0;};
            auto count_ok=[&](uint32_t cnt,size_t min_entry)->bool
            {
                return cnt<=kBlobCountCap && min_entry>0 && static_cast<size_t>(cnt)<=rem()/min_entry;
            };

            // 先解析到临时量，全部成功才提交；失败加载不破坏现有状态。
            std::vector<AstValue> new_stack;
            uint32_t vs_count=0;
            if(!io::ReadBytes(data,offset,&vs_count,sizeof(vs_count)))
                return fail("truncated value_stack count");
            if(!count_ok(vs_count,4))
                return fail("value_stack count out of range");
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
            if(!count_ok(cs_count,20))
                return fail("callstack count out of range");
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
                // D7：pc==code.size 是合法指令边界保存点（取完最后一条指令后 pc 越过末尾），
                // 必须可载以保 Save/Load 往返；续跑时由 fetch 边界检查正常报错，而非载入拒绝
                if(pc>func->code.size() || base>new_stack.size())
                    return fail("frame pc/base out of range: "+name);
                // D12：帧局部区 [base, base+local_count) 必须完整落在恢复栈内，且与前一帧
                // （调用序=保存序，base 单调不减）不重叠——否则 Resume 后局部写跨帧别名。
                if(func->local_count<0)
                    return fail("frame negative local_count: "+name);
                const uint64_t locals_end=base+static_cast<uint64_t>(func->local_count);
                if(locals_end>new_stack.size())
                    return fail("frame locals out of range: "+name);
                if(!new_callstack.empty())
                {
                    const Frame &prev=new_callstack.back();
                    const uint64_t prev_end=prev.base+static_cast<uint64_t>(prev.func->local_count);
                    if(prev_end>base)
                        return fail("frame overlap: "+name);
                }
                new_callstack.push_back(Frame{func,static_cast<size_t>(pc),static_cast<size_t>(base)});
            }

            std::vector<AstValue> new_globals;
            uint32_t gl_count=0;
            if(!io::ReadBytes(data,offset,&gl_count,sizeof(gl_count)))
                return fail("truncated global count");
            // count=0：保存时全局尚未惰性初始化，恢复后由 EnsureGlobals 按需初始化。
            if(gl_count!=0 && gl_count!=module->GetGlobals().size())
                return fail("global count mismatch");
            if(!count_ok(gl_count,4))
                return fail("global count out of range");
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

            // [7] instance heap：解析到临时记录（全部成功才提交）。v3 带 kind 分支；v2 恒 Managed。
            struct HeapRec
            {
                uint32_t index=0,generation=0,type_id=0,refcount=0;
                uint32_t kind=0;                  // SlotKind（v2 恒 Managed）
                int32_t field_count=0;            // Managed 字段数
                std::vector<AstValue> fields;     // Managed 字段 / Array 元素
                std::vector<DevilKey> keys;       // Map/Set 键
                std::vector<AstValue> vals;       // Map 值
            };
            std::vector<HeapRec> heap_recs;
            uint32_t heap_count=0;
            if(!io::ReadBytes(data,offset,&heap_count,sizeof(heap_count)))
                return fail("truncated heap count");
            if(!count_ok(heap_count,20))
                return fail("heap count out of range");
            heap_recs.reserve(heap_count);
            std::vector<uint8_t> seen_index;   // 槽索引唯一性校验（防损坏重复槽）
            ankerl::unordered_dense::set<uint64_t> valid_handles;
            const uint32_t kManaged=static_cast<uint32_t>(StructHeap::SlotKind::Managed);
            const uint32_t kNative=static_cast<uint32_t>(StructHeap::SlotKind::Native);
            const uint32_t kArray=static_cast<uint32_t>(StructHeap::SlotKind::Array);
            const uint32_t kMap=static_cast<uint32_t>(StructHeap::SlotKind::Map);
            const uint32_t kSet=static_cast<uint32_t>(StructHeap::SlotKind::Set);
            for(uint32_t i=0;i<heap_count;++i)
            {
                HeapRec r;
                if(!io::ReadBytes(data,offset,&r.index,sizeof(r.index))
                    || !io::ReadBytes(data,offset,&r.generation,sizeof(r.generation))
                    || !io::ReadBytes(data,offset,&r.type_id,sizeof(r.type_id))
                    || !io::ReadBytes(data,offset,&r.refcount,sizeof(r.refcount)))
                    return fail("truncated heap slot");
                if(version>=3)
                {
                    if(!io::ReadBytes(data,offset,&r.kind,sizeof(r.kind)))
                        return fail("truncated heap kind");
                    if(r.kind>kSet || r.kind==kNative)
                        return fail("bad heap kind");
                }
                else
                    r.kind=kManaged;
                if(r.generation==0)
                    return fail("bad heap slot header");
                if(r.index>=StructHeap::kMaxRestoreSlot)   // D2：与 StructHeap::Restore* 双重防线
                    return fail("heap slot index too large");
                if(r.index>=seen_index.size())seen_index.resize(static_cast<size_t>(r.index)+1,0);
                if(seen_index[r.index])return fail("duplicate heap slot index");
                seen_index[r.index]=1;
                if(r.kind==kManaged)
                {
                    if(!io::ReadBytes(data,offset,&r.field_count,sizeof(r.field_count)))
                        return fail("truncated heap field count");
                    if(r.field_count<0)
                        return fail("bad heap slot header");
                    if(static_cast<size_t>(r.field_count)>rem()/4)   // D1
                        return fail("heap field count out of range");
                    r.fields.resize(static_cast<size_t>(r.field_count));
                    for(int32_t f=0;f<r.field_count;++f)
                        if(!io::ReadValue(data,offset,r.fields[static_cast<size_t>(f)]))
                            return fail("bad heap field");
                }
                else
                {
                    uint32_t cnt=0;
                    if(!io::ReadBytes(data,offset,&cnt,sizeof(cnt)))
                        return fail("truncated container count");
                    const size_t entry_min=(r.kind==kMap)?12:((r.kind==kSet)?8:4);   // D1
                    if(static_cast<size_t>(cnt)>rem()/entry_min)
                        return fail("container count out of range");
                    if(r.kind==kArray)
                    {
                        r.fields.resize(cnt);
                        for(uint32_t e=0;e<cnt;++e)
                            if(!io::ReadValue(data,offset,r.fields[e]))
                                return fail("bad array element");
                    }
                    else if(r.kind==kMap)
                    {
                        r.keys.resize(cnt);
                        r.vals.resize(cnt);
                        for(uint32_t e=0;e<cnt;++e)
                        {
                            if(!ReadKey(data,offset,r.keys[e]))
                                return fail("bad map key");
                            if(!io::ReadValue(data,offset,r.vals[e]))
                                return fail("bad map value");
                        }
                    }
                    else   // Set
                    {
                        r.keys.resize(cnt);
                        for(uint32_t e=0;e<cnt;++e)
                            if(!ReadKey(data,offset,r.keys[e]))
                                return fail("bad set key");
                    }
                }
                valid_handles.insert((static_cast<uint64_t>(r.generation)<<32)|r.index);
                heap_recs.push_back(std::move(r));
            }

            // 完整性：所有非 null struct/容器句柄（栈/全局/结果/嵌套字段/元素/值）必须指向已记录的 live 槽。
            auto handle_valid=[&](const AstValue &v)->bool
            {
                if(v.type!=TokenType::Struct && !v.IsContainer())return true;
                const uint64_t h=(v.type==TokenType::Struct)?v.ToStructHandle():v.ToContainerHandle();
                return h==0 || valid_handles.find(h)!=valid_handles.end();
            };
            for(const AstValue &v:new_stack)if(!handle_valid(v))return fail("dangling handle in stack");
            for(const AstValue &v:new_globals)if(!handle_valid(v))return fail("dangling handle in globals");
            if(!handle_valid(new_result))return fail("dangling handle in result");
            for(const HeapRec &r:heap_recs)
            {
                for(const AstValue &v:r.fields)
                    if(!handle_valid(v))return fail("dangling handle in heap field");
                for(const AstValue &v:r.vals)
                    if(!handle_valid(v))return fail("dangling handle in map value");
            }

            if(offset!=data.size())   // 尾部多余字节视为损坏
                return fail("trailing bytes");

            // 提交（D3 事务化）：堆先在临时堆上完整重建（任何失败原堆都保持完好），
            // 全部成功后 MoveFrom 一次性接管并修正容器回指针；再移交栈/帧/全局/结果。
            StructHeap tmp_heap;
            tmp_heap.SetAllocator(struct_heap.GetAllocator());
            tmp_heap.SetCapSlots(struct_heap.GetCapSlots());
            for(const HeapRec &r:heap_recs)
            {
                bool ok=false;
                if(r.kind==kManaged)
                    ok=tmp_heap.RestoreManaged(r.index,r.generation,r.type_id,r.refcount,
                                               r.field_count,r.fields.data());
                else if(r.kind==kArray)
                    ok=tmp_heap.RestoreArray(r.index,r.generation,r.type_id,r.refcount,
                                              r.fields.size(),r.fields.data());
                else if(r.kind==kMap)
                    ok=tmp_heap.RestoreMap(r.index,r.generation,r.type_id,r.refcount,
                                            r.keys.size(),r.keys.data(),r.vals.data());
                else   // Set
                    ok=tmp_heap.RestoreSet(r.index,r.generation,r.type_id,r.refcount,
                                           r.keys.size(),r.keys.data());
                if(!ok)
                    return fail("heap restore failed");   // 原堆未被触碰
            }
            tmp_heap.FinishRestore();
            struct_heap.MoveFrom(std::move(tmp_heap));

            value_stack=std::move(new_stack);
            callstack=std::move(new_callstack);
            global_values=std::move(new_globals);
            //L1：恢复的非空全局快照即权威值，标记来源防止 EnsureGlobals 用初值覆盖；
            //count=0 表示保存时尚未惰性初始化，置空来源以便下次按需初始化。
            globals_source=(gl_count!=0)?module:nullptr;
            last_result=std::move(new_result);
            error=std::move(saved_error);
            arg_buffer.clear();
            string_list.clear();
            return true;
        }
        catch(const std::exception &)
        {
            error="bytecode state load: allocation failed (corrupt blob)";
            return false;
        }
    }
}
