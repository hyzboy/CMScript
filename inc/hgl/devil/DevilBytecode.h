#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <utility>
#include <ankerl/unordered_dense.h>
#include <hgl/devil/DevilValue.h>
#include <hgl/devil/DevilType.h>
#include <hgl/devil/DevilStruct.h>

namespace hgl::devil
{
    class Module;
    struct FuncMap;

    // S5：native 调用的结构体编组上下文（由 VM 从脚本 native 声明 + 宿主注册表填充）。
    struct NativeCallContext
    {
        StructHeap *heap=nullptr;                 // 解析句柄 / 包装 native 返回
        int32_t result_struct_id=-1;              // 返回结构体全局 id（-1=非结构体）
        void (*result_deleter)(void *)=nullptr;   // native 返回槽的宿主释放回调
        const std::vector<TypeRef> *param_types=nullptr;  // 脚本声明的形参类型（取 struct_id）
    };

    enum class OpCode : uint8_t
    {
        Nop,
        PushConst,
        Pop,
        LoadLocal,
        StoreLocal,
        AddLocalConst,
        SubLocalConst,
        MulLocalConst,
        DivLocalConst,
        ModLocalConst,
        BitAndLocalConst,
        BitOrLocalConst,
        BitXorLocalConst,
        ShlLocalConst,
        ShrLocalConst,
        AddLocalLocal,
        SubLocalLocal,
        MulLocalLocal,
        DivLocalLocal,
        ModLocalLocal,
        BitAndLocalLocal,
        BitOrLocalLocal,
        BitXorLocalLocal,
        ShlLocalLocal,
        ShrLocalLocal,
        JumpIfLocalGeConst,
        JumpIfLocalGtConst,
        JumpIfLocalLeConst,
        JumpIfLocalLtConst,
        JumpIfLocalEqConst,
        JumpIfLocalNeConst,
        JumpIfLocalGeLocal,
        JumpIfLocalGtLocal,
        JumpIfLocalLeLocal,
        JumpIfLocalLtLocal,
        JumpIfLocalEqLocal,
        JumpIfLocalNeLocal,
        Cast,
        Add,
        Sub,
        Mul,
        Div,
        Mod,
        Neg,
        Not,
        BitNot,
        BitAnd,
        BitOr,
        BitXor,
        Shl,
        Shr,
        Eq,
        Ne,
        Lt,
        Le,
        Gt,
        Ge,
        And,
        Or,
        Jump,
        JumpIfFalse,
        CallNative,
        CallFunc,
        Ret,
        LoadGlobal,     // a=global_idx（阶段9 启用执行）
        StoreGlobal,    // a=global_idx（阶段9 启用执行）
        NewStruct,      // a=struct_id：分配零初始化 managed 槽，压入句柄（S4 启用执行）
        GetField,       // a=field_idx,b=struct_id：弹句柄压字段值（S4 启用执行）
        SetField,       // a=field_idx,b=struct_id：弹值弹句柄写字段，净 -2（S4 启用执行）

        // ── C3：容器操作码（追加于末尾，保持既有编号；VM 执行于 C4/C5/C6 启用）──
        // 栈效应记法 (弹出…) → 压入…。句柄 h 均为容器 AstValue（type=Array/Map/Set）。
        // array
        NewArray,       // a=container_id：() → h（分配空 array 槽）
        ArrayLen,       // (h) → int
        ArrayGet,       // (h,i) → elem（越界→受控运行时错误）
        ArraySet,       // (h,i,v) → v（下标赋值，净 -2）
        ArrayPush,      // (h,v) → int（新长度，净 -1）
        ArrayPop,       // (h) → elem|Void（空→Void，净 0）
        ArrayInsert,    // (h,i,v) → bool（净 -2）
        ArrayRemove,    // (h,i) → bool（净 -1）
        ArrayResize,    // (h,n) → bool（净 -1）
        ArrayClear,     // (h) → Void（净 0）
        // map
        NewMap,         // a=container_id：() → h
        MapLen,         // (h) → int
        MapGet,         // (h,k) → elem（缺键→受控运行时错误）
        MapGetDefault,  // (h,k,d) → elem|d（净 -2）
        MapSet,         // (h,k,v) → v（set 方法/下标赋值，净 -2）
        MapHas,         // (h,k) → bool（净 -1）
        MapRemove,      // (h,k) → bool（净 -1）
        MapClear,       // (h) → Void
        MapKeys,        // a=array<K> container_id：(h) → array<K> 句柄（快照，净 0）
        // set
        NewSet,         // a=container_id：() → h
        SetLen,         // (h) → int
        SetAdd,         // (h,k) → bool（是否新插入，净 -1）
        SetHas,         // (h,k) → bool（净 -1）
        SetRemove,      // (h,k) → bool（净 -1）
        SetClear,       // (h) → Void
        SetKeys,        // a=array<T> container_id：(h) → array<T> 句柄（快照，净 0）
        // F3：范围 for（迭代游标保存在 Int64 局部；-1=未开始。容器不可序列化，游标随帧释放）
        IterNext,       // a=容器局部 b=游标局部 c=值局部：游标推进到下一存活元素，值写入局部 c，push bool（净 +1）
        IterKey         // a=容器局部 b=游标局部：push 游标处条目的键（array=下标 set=元素 map=键；净 +1）
    };

    struct Instruction
    {
        OpCode op=OpCode::Nop;
        int32_t a=0;
        int32_t b=0;
        int32_t c=0;
    };

    struct BytecodeFunction
    {
        std::string name;
        std::vector<Instruction> code;
        std::vector<AstValue> constants;
        std::vector<int32_t> const_ints;
        std::vector<double> const_floats;
        int32_t local_count=0;
        int32_t param_count=0;
        bool fast_int=false;
        bool fast_float=false;
        bool fast_double=false;
        // S4：签名含 struct（参数/返回）即禁用 fast 路径——fast 执行器以 int/double 槽
        // reinterpret 值，无法维护 struct 句柄引用计数。builder 与加载期据符号表设置（不序列化）。
        bool struct_signature=false;
    };

    // ── DBCM v4 运行时表（VM 侧；与编译器 Package/Symbol 解耦，阶段11 拆库后仍属 devil_vm）──
    enum class SymbolKind : uint8_t { Func=0, Native=1, Global=2, Enum=3, Struct=4 };

    struct PackageEntry
    {
        std::string name;             // 点分包名
        uint32_t symbol_begin=0;      // symbol_table 区间 [begin,end)
        uint32_t symbol_end=0;
    };

    struct SymbolEntry
    {
        std::string qualified_name;   // pkg::name
        SymbolKind kind=SymbolKind::Func;
        bool is_public=false;
        uint32_t package_idx=0;
        TypeRef result_type=TokenType::Void;
        std::vector<TypeRef> param_types;
        int32_t index=-1;             // Func=函数表序号；Native=native 槽；Global=全局槽；Struct=结构体槽
    };

    struct NativeImport
    {
        std::string qualified_name;
        TypeRef result_type=TokenType::Void;
        std::vector<TypeRef> param_types;
        // 实现槽由宿主 BindNative 填充（阶段5）；加载时为 null。
    };

    struct GlobalDef
    {
        std::string qualified_name;
        TypeRef type=TokenType::Void;
        AstValue init_value=AstValue::MakeVoid();
    };

    struct EnumDef
    {
        std::string qualified_name;
        TokenType underlying=TokenType::Int;
        std::vector<std::pair<std::string,AstValue>> members;
    };

    // 结构体字段定义（S1）。managed 实例以 AstValue 数组按 field_index 存取，
    // offset/size 仅供 native 布局（宿主 offsetof）使用，managed 忽略。
    struct FieldDef
    {
        std::string name;
        TypeRef type;
        int32_t offset=0;
        int32_t size=0;
    };

    // 结构体类型定义（S1）：脚本 managed 与宿主 native 统一登记于模块结构体表，
    // struct_id 即本表下标（TypeRef.struct_id 引用）。实例由 C++ 分配器/堆管理（S2）。
    struct StructDef
    {
        enum class Kind : uint8_t { Managed=0, Native=1 };
        std::string qualified_name;
        uint32_t package_idx=0;
        bool is_public=false;
        Kind kind=Kind::Managed;
        std::vector<FieldDef> fields;
        int32_t size=0;       // native 实例字节大小；managed 仅作统计
        int32_t align=0;      // native 对齐
    };

    // C1：容器种类（与 TokenType::Array/Map/Set 对应；DBCM 以 uint8 序列化）。
    enum class ContainerKind:uint8_t
    {
        Array=0,
        Map=1,
        Set=2,
    };

    // C1：容器类型定义（类型擦除：运行时统一 AstValue 元素；元素类型仅供编译期检查与序列化）。
    // container_id = 模块容器类型表下标。elem 用于 Array/Set；key/value 用于 Map。
    struct ContainerTypeDef
    {
        ContainerKind kind=ContainerKind::Array;
        TypeRef elem;   // Array/Set 元素类型
        TypeRef key;    // Map 键类型（首版 int/string）
        TypeRef value;  // Map 值类型
    };

    // S5：宿主 native 结构体布局 + 释放回调。字段 offset 为宿主真实内存偏移（offsetof）。
    // 字段顺序必须与脚本 struct 声明顺序一致（VM 以字段下标访问）。
    struct NativeStructInfo
    {
        int32_t size=0;
        int32_t align=0;
        std::vector<FieldDef> fields;
        void (*deleter)(void *)=nullptr;   // null 表示宿主自行管理内存，堆不释放
    };

    class BytecodeModule
    {
        Module *host_module=nullptr;
        ankerl::unordered_dense::map<std::string,BytecodeFunction> functions;

        // v3 段表（旧引擎仅用 functions，其余为空；序列化仍写空段）。
        std::vector<PackageEntry> packages;
        std::vector<SymbolEntry> symbols;
        std::vector<NativeImport> native_imports;
        std::vector<GlobalDef> globals;
        std::vector<EnumDef> enums;
        std::vector<StructDef> structs;   // S1：结构体类型注册表（struct_id=下标）
        std::vector<ContainerTypeDef> containers;   // C1：容器类型注册表（container_id=下标）

        // 惰性 native 绑定表：qualified_name → 宿主实现（接管所有权；加载时为空）。
        ankerl::unordered_dense::map<std::string,FuncMap *> native_bindings;

        // 阶段9：宿主全局地址绑定表 qualified_name → 宿主内存（不接管所有权；加载时为空）。
        ankerl::unordered_dense::map<std::string,void *> global_bindings;

        // S5：宿主 native 结构体注册表 struct_id → 布局/释放回调（加载时为空，宿主 BindNativeStruct 填充）。
        ankerl::unordered_dense::map<int32_t,NativeStructInfo> native_structs;

        // 诊断：最近一次 Deserialize 失败原因（成功时清空；提交失败的原模块不受影响）。
        std::string last_error;

    public:
        void SetHostModule(Module *module){host_module=module;}
        Module *GetHostModule() const{return host_module;}

        bool AddFunction(BytecodeFunction func);
        BytecodeFunction *GetFunction(const std::string &name);
        void Clear();
        // D12：事务性整体替换——交换全部段表/绑定（含 native_structs），host_module 与
        // last_error 留在各自模块。VM::Load(Program) 先填充临时模块并校验，成功后原子提交；
        // 被换出的旧内容随 other 析构释放（native_bindings 的 FuncMap 所有权）。
        void SwapContents(BytecodeModule &other);
        BytecodeModule()=default;
        //X7：native_bindings 持裸指针所有权，拷贝会双重释放；移动同样禁用（Deserialize 以容器 swap 提交）。
        BytecodeModule(const BytecodeModule &)=delete;
        BytecodeModule &operator=(const BytecodeModule &)=delete;
        ~BytecodeModule();
        ankerl::unordered_dense::map<std::string,BytecodeFunction> &GetFunctions(){return functions;}
        const ankerl::unordered_dense::map<std::string,BytecodeFunction> &GetFunctions() const{return functions;}

        std::vector<PackageEntry> &GetPackages(){return packages;}
        const std::vector<PackageEntry> &GetPackages() const{return packages;}
        std::vector<SymbolEntry> &GetSymbols(){return symbols;}
        const std::vector<SymbolEntry> &GetSymbols() const{return symbols;}
        std::vector<NativeImport> &GetNativeImports(){return native_imports;}
        const std::vector<NativeImport> &GetNativeImports() const{return native_imports;}
        std::vector<GlobalDef> &GetGlobals(){return globals;}
        const std::vector<GlobalDef> &GetGlobals() const{return globals;}
        std::vector<EnumDef> &GetEnums(){return enums;}
        const std::vector<EnumDef> &GetEnums() const{return enums;}
        std::vector<StructDef> &GetStructs(){return structs;}
        const std::vector<StructDef> &GetStructs() const{return structs;}
        const StructDef *FindStruct(const std::string &qualified_name) const
        {
            for(const StructDef &s:structs)
                if(s.qualified_name==qualified_name)
                    return &s;
            return nullptr;
        }
        const StructDef *GetStructById(int32_t id) const
        {
            if(id<0 || static_cast<size_t>(id)>=structs.size())
                return nullptr;
            return &structs[static_cast<size_t>(id)];
        }

        std::vector<ContainerTypeDef> &GetContainerTypes(){return containers;}
        const std::vector<ContainerTypeDef> &GetContainerTypes() const{return containers;}
        const ContainerTypeDef *GetContainerTypeById(int32_t id) const
        {
            if(id<0 || static_cast<size_t>(id)>=containers.size())
                return nullptr;
            return &containers[static_cast<size_t>(id)];
        }

        const SymbolEntry *FindSymbol(const std::string &qualified_name) const;
        const NativeImport *FindNativeImport(const std::string &qualified_name) const;

        // 惰性 native 绑定：始终接管 map 所有权；空名/重名返回 false 并释放 map。
        bool BindNativeMap(const std::string &qualified_name,FuncMap *map);
        FuncMap *GetNativeBinding(const std::string &qualified_name) const;

        // S5：注册宿主 native 结构体。仅能绑定**脚本已声明**的同名 StructDef：就地改写为 Native
        // 布局（保持 struct_id 不变，使已编译的 GetField/SetField 下标仍有效）；不追加新定义。
        // 返回模块内 struct_id；空名或脚本未声明该结构体返回 -1。字段顺序须与脚本声明一致。
        int32_t BindNativeStruct(const std::string &qualified_name,NativeStructInfo info,bool is_public=false);
        const NativeStructInfo *GetNativeStructInfo(int32_t struct_id) const
        {
            auto it=native_structs.find(struct_id);
            return it==native_structs.end()?nullptr:&it->second;
        }
        // 阶段9：宿主全局地址绑定（不接管所有权）；空名/空址/重名返回 false。
        bool BindGlobalAddress(const std::string &qualified_name,void *addr);
        void *GetGlobalAddress(const std::string &qualified_name) const;
        // opt-in 严格校验：每个 native 导入都已绑定（本表或宿主 FuncMap）。
        bool VerifyBindings(std::string &error) const;

        // 加载期校验（常量下标/跳转目标/局部下标/调用目标声明/参数计数/计数符号/Cast 类型）。
        bool Verify(std::string &error) const;

        bool Serialize(std::vector<uint8_t> &out_data) const;
        bool Deserialize(const std::vector<uint8_t> &data);
        // 最近一次 Deserialize 失败原因（含内部 Verify 诊断）；成功为空串。
        const std::string &GetLastError() const{return last_error;}


        // 程序指纹：确定性序列化字节的 FNV1a64（阶段10 状态一致性校验）。
        // 序列化失败返回 0；同一份字节码经加载/再序列化指纹不变。
        uint64_t ComputeFingerprint() const;
    };

    /**
    * 虚拟机状态
    */
    enum VMState
    {
        dvsRun,     //运行
        dvsPause,   //暂停
        dvsStop,    //停止
    };//enum VMState

    struct Frame
    {
        const BytecodeFunction *func=nullptr;
        size_t pc=0;
        size_t base=0;
    };

    class BytecodeVM
    {
        BytecodeModule *module=nullptr;
        std::vector<AstValue> value_stack;
        std::vector<Frame> callstack;
        std::vector<AstValue> arg_buffer;
        std::vector<std::string> string_list;   // native 字符串实参生命周期保持
        AstValue last_result=AstValue::MakeVoid();
        std::string error;

        // 阶段9：全局槽位存储（惰性初始化自 module.globals 的 init_value；跨 Execute 持久）。
        std::vector<AstValue> global_values;
        const BytecodeModule *globals_source=nullptr;   //L1：已初始化全局对应的模块身份
        void EnsureGlobals();

        // S4：struct 句柄引用计数显式管理点。PushVal=retain+压栈；RetainVal/ReleaseVal 仅对
        // 非 null Struct 标签生效（容器同理）。PopValue 转移所有权（不 release），消费方丢弃旧值时 release。
        // RetainVal/ReleaseVal 同时公开（见 public 段）：宿主配合 StealLastResult 对称管理结果句柄。
        void PushVal(const AstValue &v);
        void ReleaseValueState();   // 释放 value_stack/arg_buffer/last_result 的 struct 引用并清空

        // S2：struct 实例堆（运行时状态，与 global_values 同级；模块为共享字节码不持有实例）。
        // 每个 BytecodeVM 独立堆；引用计数显式管理点见 S4 执行集成。
        StructHeap struct_heap;

        // 通用帧循环（Execute 通用路径与 Resume 共用）：逐条 Step 至帧清空或出错。
        bool RunGenericFrames();

    public:
        explicit BytecodeVM(BytecodeModule *m=nullptr):module(m){}

        void SetModule(BytecodeModule *m){module=m;globals_source=nullptr;}   //L1：换模块强制重建全局
        const std::string &GetError() const{return error;}
        const AstValue &GetLastResult() const{return last_result;}

        // A2：取走上次执行结果：last_result 持有的 struct/容器引用所有权转移给调用方
        // （不额外 retain），last_result 置 Void。此前经 GetLastResult 拷贝返回的宿主值会在
        // 下一次 Execute/Resume/ReleaseValueState 释放 last_result 后悬垂。
        // 返回句柄使用完毕后宿主必须调用 ReleaseVal 归还，否则引用泄漏（存活计数不归零）。
        AstValue StealLastResult(){AstValue v=last_result;last_result=AstValue::MakeVoid();return v;}

        // S4：引用计数公开管理点。对非句柄值（Void/标量/字符串）为空操作。
        void RetainVal(const AstValue &v);
        void ReleaseVal(const AstValue &v);

        StructHeap &GetStructHeap(){return struct_heap;}
        const StructHeap &GetStructHeap() const{return struct_heap;}

        bool Execute(const std::string &func_name,const std::vector<AstValue> &args);
        bool Execute(const BytecodeFunction &func,const std::vector<AstValue> &args);
        bool Step();

        bool HasPendingFrames() const{return !callstack.empty();}   ///<是否有未完成的调用帧（可续跑）

        // 续跑 LoadState/Step 留下的未完成帧：不清空值栈/调用栈，直接跑通用帧循环。
        // 无待执行帧返回 false + error；fast 路径自包含不产生持久帧，续跑一律走通用路径。
        bool Resume();

        // 阶段10/S6：执行状态保存/恢复（当前 DBCS v3，向后兼容读取 v2；独立于模块格式 DBCM v6）。
        // SaveState 要求瞬态实参缓冲为空（指令边界保存点）；帧函数按限定名保存。
        // v2 增 struct heap 段：live managed 槽按原 index/generation 精确重建（句柄无需重映射），
        // 引用计数与嵌套引用图完整保留。native 实例（宿主指针）不可序列化：存在 live native 槽时
        // SaveState 返回 false；LoadState 校验程序指纹/句柄完整性并按限定名重解析帧函数，
        // native 绑定与宿主全局由宿主另行重建。
        // v3 把 heap 段扩展为带 kind 的槽（Managed/Array/Map/Set）：容器按原 index/generation 重建，
        // map/set 沿插入序链写出并按同序重插（插入次序跨存档保持）；live native 槽仍拒绝保存。
        // D11：SaveState 具备原子性——失败返回 false 时输出缓冲保持调用前原样，不会留下半截 blob。
        // D7：帧 pc 允许等于 code.size（取完末条指令后的指令边界保存点），载入后可正常 Restore，
        // 续跑该帧时由解释器 fetch 边界检查报错，不属于载入期拒绝。
        bool SaveState(std::vector<uint8_t> &) const;
        bool LoadState(const std::vector<uint8_t> &);
    };

    const char *OpCodeToString(OpCode op);
    std::string DisassembleInstruction(const BytecodeFunction &func,size_t index);
    std::string DisassembleFunction(const BytecodeFunction &func);
    std::string DisassembleModule(const BytecodeModule &module);
}
