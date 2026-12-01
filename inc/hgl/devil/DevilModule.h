#pragma once

#include <string>
#include <list>
#include <vector>
#include <utility>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <type_traits>
#include <ankerl/unordered_dense.h>
#include <hgl/log/Log.h>
#include <hgl/platform/compiler/EventFunc.h>
#include <hgl/devil/DevilBytecode.h>
#include <hgl/devil/DevilSourceLocation.h>

namespace hgl::devil
{
    namespace detail
    {
        enum class BindType
        {
            Void,
            Bool,
            Int,
            Int8,
            Int16,
            Int64,
            UInt,
            UInt8,
            UInt16,
            UInt64,
            Float,
            Double,
            String,
            Struct
        };

        template<typename>
        struct DependentFalse : std::false_type
        {
        };

        template<typename T>
        struct BindTypeTraits
        {
            static_assert(DependentFalse<T>::value, "DevilScript MapFunc: unsupported parameter type.");
        };

        template<> struct BindTypeTraits<void>          { static constexpr BindType value = BindType::Void; };
        template<> struct BindTypeTraits<bool>          { static constexpr BindType value = BindType::Bool; };
        template<> struct BindTypeTraits<int>           { static constexpr BindType value = BindType::Int; };
        template<> struct BindTypeTraits<std::int8_t>   { static constexpr BindType value = BindType::Int8; };
        template<> struct BindTypeTraits<std::int16_t>  { static constexpr BindType value = BindType::Int16; };
        template<> struct BindTypeTraits<std::int64_t>  { static constexpr BindType value = BindType::Int64; };
        template<> struct BindTypeTraits<unsigned int>  { static constexpr BindType value = BindType::UInt; };
        template<> struct BindTypeTraits<std::uint8_t>  { static constexpr BindType value = BindType::UInt8; };
        template<> struct BindTypeTraits<std::uint16_t> { static constexpr BindType value = BindType::UInt16; };
        template<> struct BindTypeTraits<std::uint64_t> { static constexpr BindType value = BindType::UInt64; };
        template<> struct BindTypeTraits<float>         { static constexpr BindType value = BindType::Float; };
        template<> struct BindTypeTraits<double>        { static constexpr BindType value = BindType::Double; };
        template<> struct BindTypeTraits<char *>        { static constexpr BindType value = BindType::String; };
        template<> struct BindTypeTraits<const char *>  { static constexpr BindType value = BindType::String; };

        // S5：宿主结构体指针（NativeT*）编组为 Struct。char*/const char* 的显式特化更特化，仍走 String。
        // 具体 struct_id 不在编译期 traits 中携带，而由脚本 native 声明的 TypeRef 在运行期提供。
        template<typename T> struct BindTypeTraits<T *> { static constexpr BindType value = BindType::Struct; };

        template<typename T>
        constexpr BindType BindTypeOf()
        {
            return BindTypeTraits<std::decay_t<T>>::value;
        }
    }//namespace detail

    class Func;
    class EnumDef;
    struct PropertyMap;
    struct FuncMap;

    namespace detail
    {
        // 由函数指针与类型签名构造 FuncMap（trampoline 载体）；调用方接管所有权。
        FuncMap *CreateFuncMap(void *base,void *func,BindType result,std::initializer_list<BindType> params);
    }

    struct ScriptEnum
    {
        TokenType underlying=TokenType::Int;
        bool is_public=false;
        SourceLocation loc;
        ankerl::unordered_dense::map<std::string,AstValue> values;
    };

    // 脚本声明的结构体（编译侧）。字段 type 为 TypeRef；引用其它结构体时
    // struct_id 为「本模块局部 id」（script_structs 下标），链接期重映射为全局 id。
    struct ScriptStruct
    {
        bool is_public=false;
        SourceLocation loc;
        std::vector<FieldDef> fields;
    };

    /**
     * 虚拟机处理模块
     */
    class Module
    {
        OBJECT_LOGGER

        ankerl::unordered_dense::map<std::string,PropertyMap *>   prop_map;       //属性映射表
        ankerl::unordered_dense::map<std::string,FuncMap *>       func_map;       //函数映射表
        ankerl::unordered_dense::map<std::string,Func *>          script_func;    //脚本函数表
        ankerl::unordered_dense::map<std::string,EnumDef *>       enum_map;       //枚举映射表
        ankerl::unordered_dense::map<std::string,ScriptEnum>      script_enums;   //脚本枚举表
        std::vector<ScriptStruct>                                 script_structs; //脚本结构体表（下标=局部 struct_id）
        ankerl::unordered_dense::map<std::string,int32_t>         script_struct_index;
        // C3：容器类型表（下标=局部 container_id），按 (kind,elem,key,value) 规范化去重；链接期重映射为全局 id。
        std::vector<ContainerTypeDef>                             script_containers;
        ankerl::unordered_dense::map<std::string,int32_t>         script_container_index;
        BytecodeModule                                            bytecode_module;

        // ── 包模型（阶段 1：单包；跨包符号表在后续阶段建立）──────────
        std::string                                               package_name;
        std::vector<std::string>                                  imports;

    public:

        // native 函数声明：仅签名与可见性，运行时由宿主绑定。
        struct NativeDecl
        {
            std::string name;
            TypeRef return_type=TokenType::Void;
            bool is_public=false;
            SourceLocation loc;
            std::vector<std::pair<TypeRef,std::string>> params;
        };

        // 顶层全局变量声明：类型/可见性 + 常量初始化值（解析期求值；无初始化则为 Void）。
        struct GlobalDecl
        {
            std::string name;
            TypeRef type=TokenType::Void;
            bool is_public=false;
            SourceLocation loc;
            AstValue init_value=AstValue::MakeVoid();
        };

    private:

        std::vector<NativeDecl>                                   native_decls;
        std::vector<GlobalDecl>                                   global_decls;

    private:

        bool _MapFuncTyped(const char *,void *,void *,detail::BindType,std::initializer_list<detail::BindType>);

    public: //事件

        DefEvent(bool,OnTrueFuncCall,(const char *));                           ///<真实函数呼叫

    public:

        std::list<std::string> string_list;                           //字符串列表

    public:

        Module(){OnTrueFuncCall=nullptr;}
        virtual ~Module()=default;

        Func *GetScriptFunc(const std::string &);
        const ankerl::unordered_dense::map<std::string,Func *> &GetScriptFuncs() const{return script_func;}
        const ankerl::unordered_dense::map<std::string,ScriptEnum> &GetScriptEnums() const{return script_enums;}
        // 结构体：AddScriptStruct 返回局部 id（重名返回 -1）；GetScriptStructId 缺席返回 -1。
        int32_t AddScriptStruct(const std::string &name,ScriptStruct s);
        const ScriptStruct *GetScriptStruct(const std::string &name) const;
        int32_t GetScriptStructId(const std::string &name) const;
        const std::vector<ScriptStruct> &GetScriptStructs() const{return script_structs;}
        const ankerl::unordered_dense::map<std::string,int32_t> &GetScriptStructIndex() const{return script_struct_index;}
        // C3：容器类型 intern。返回局部 container_id（同规范类型复用同一下标）。
        // array/set 仅用 elem；map 用 key+value（elem 置 Void）。
        int32_t InternContainer(ContainerKind kind,TypeRef elem,TypeRef key=TypeRef(),TypeRef value=TypeRef());
        const std::vector<ContainerTypeDef> &GetScriptContainers() const{return script_containers;}
        const ContainerTypeDef *GetScriptContainer(int32_t id) const;
        FuncMap *GetFuncMap(const std::string &);
        PropertyMap *GetPropertyMap(const std::string &);
        BytecodeModule *GetBytecodeModule(){return &bytecode_module;}

        // ── 包 / 导入 / native 声明 ───────────────────────────────────
        void SetPackageName(const std::string &name){package_name=name;}
        const std::string &GetPackageName() const{return package_name;}
        void AddImportName(const std::string &name){imports.push_back(name);}
        const std::vector<std::string> &GetImports() const{return imports;}
        void AddNativeDecl(NativeDecl decl){native_decls.push_back(std::move(decl));}
        const NativeDecl *FindNativeDecl(const std::string &name) const
        {
            for(const auto &d:native_decls)
                if(d.name==name)
                    return &d;
            return nullptr;
        }
        const std::vector<NativeDecl> &GetNativeDecls() const{return native_decls;}

        void AddGlobalDecl(GlobalDecl decl){global_decls.push_back(std::move(decl));}

        const GlobalDecl *FindGlobalDecl(const std::string &name) const
        {
            for(const auto &d:global_decls)
                if(d.name==name)return &d;
            return nullptr;
        }

        const std::vector<GlobalDecl> &GetGlobalDecls() const{return global_decls;}

        virtual bool MapProperty(const char *,void *);                         ///<映射属性(真实变量的映射，在整个模块中全局有效)
        template<typename R,typename... Args>
        bool MapFunc(const char *name,R (*func)(Args...))
        {
            return _MapFuncTyped(name,nullptr,reinterpret_cast<void *>(func),detail::BindTypeOf<R>(),{detail::BindTypeOf<Args>()...});
        }

        template<typename C,typename R,typename... Args>
        bool MapFunc(const char *name,C *instance,R (C::*func)(Args...))
        {
            void *func_ptr=nullptr;

            static_assert(sizeof(func)==sizeof(func_ptr),"DevilScript MapFunc: member function pointer ABI is not supported.");

            std::memcpy(&func_ptr,&func,sizeof(func_ptr));

            return _MapFuncTyped(name,instance,func_ptr,detail::BindTypeOf<R>(),{detail::BindTypeOf<Args>()...});
        }

        template<typename C,typename R,typename... Args>
        bool MapFunc(const char *name,const C *instance,R (C::*func)(Args...) const)
        {
            void *func_ptr=nullptr;

            static_assert(sizeof(func)==sizeof(func_ptr),"DevilScript MapFunc: member function pointer ABI is not supported.");

            std::memcpy(&func_ptr,&func,sizeof(func_ptr));

            return _MapFuncTyped(name,const_cast<C *>(instance),func_ptr,detail::BindTypeOf<R>(),{detail::BindTypeOf<Args>()...});
        }

        virtual bool AddScript(const char *,int=-1);                           ///<添加脚本（仅解析）
        bool RegisterScriptFunc(Func *func);                                 ///<注册已解析的脚本函数（接管所有权；仅登记，字节码由 BuildBytecode 统一生成）
        virtual bool BuildBytecode();                                          ///<从现有脚本函数生成字节码

        virtual bool AddEnum(const char *,EnumDef *);
        bool AddScriptEnum(const std::string &,ScriptEnum);
        const ScriptEnum *GetScriptEnum(const std::string &) const;

        virtual void Clear();                                                  ///<清除所有模块和映射

    public: //调试用函数

        #ifdef _DEBUG

        virtual void LogPropertyList();                                        ///<输出属性变量列表
        virtual void LogMapFuncList();                                         ///<输出映射函数列表
        virtual void LogScriptFuncList();                                      ///<输出脚本函数列表

        #endif//_DEBUG
    };//class Module

    /**
     * 将真实函数绑定到纯字节码模块的惰性 native 表（按限定名）。
     * 加载后可任意时刻调用；未绑定的 native 调用在运行时报可控 Devil 错误。
     */
    template<typename R,typename... Args>
    bool BindNative(BytecodeModule &mod,const char *qualified_name,R (*func)(Args...))
    {
        FuncMap *map=detail::CreateFuncMap(nullptr,reinterpret_cast<void *>(func),
                                           detail::BindTypeOf<R>(),{detail::BindTypeOf<Args>()...});
        return mod.BindNativeMap(qualified_name,map);
    }
}//namespace hgl::devil
