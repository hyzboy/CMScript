#include <hgl/devil/DevilModule.h>
#include <hgl/devil/DevilToken.h>
#include "DevilCommand.h"
#include "DevilNumber.h"
#include "DevilFunc.h"
#include <cstring>

namespace hgl
{
namespace devil
{
    namespace
    {
        TokenType ToToken(detail::BindType type)
        {
            switch(type)
            {
                case detail::BindType::Void:   return TokenType::Void;
                case detail::BindType::Bool:   return TokenType::Bool;
                case detail::BindType::Int:    return TokenType::Int;
                case detail::BindType::Int8:   return TokenType::Int8;
                case detail::BindType::Int16:  return TokenType::Int16;
                case detail::BindType::Int64:  return TokenType::Int64;
                case detail::BindType::UInt:   return TokenType::UInt;
                case detail::BindType::UInt8:  return TokenType::UInt8;
                case detail::BindType::UInt16: return TokenType::UInt16;
                case detail::BindType::UInt64: return TokenType::UInt64;
                case detail::BindType::Float:  return TokenType::Float;
                case detail::BindType::Double: return TokenType::Double;
                case detail::BindType::String: return TokenType::String;
                case detail::BindType::Struct: return TokenType::Struct;
            }

            return TokenType::Void;
        }
    }//namespace

    /**
    * 映射一个属性
    * @param intro 属性在脚本语言中的描述,如"int value","string name"等
    * @param address 属性的地址
    * @return 是否创建映射成功
    */
    bool Module::MapProperty(const char *intro,void *address)
    {
        TokenType type;
        std::string name;

        if(!ParseTypeAndName(intro,type,name))
        {
            LogError("%s",
                     ("无效的属性描述: "+std::string(intro?intro:"(null)")).c_str());
            return(false);
        }

        if(prop_map.find(name)!=prop_map.end())     //在已有记录找到同名的映射
        {
            LogError("%s",
                     ("重复属性名映射: "+std::string(intro)).c_str());
            return(false);
        }
        else
        {
                LogInfo("%s",
                    ("映射属性: "+std::string(intro)).c_str());
        }

        {
            PropertyMap *dpm=new PropertyMap;

            dpm->type=type;
            dpm->address=address;

            prop_map.emplace(name,dpm);

            return(true);
        }
    }

    namespace detail
    {
        FuncMap *CreateFuncMap(void *base,void *func,BindType result,std::initializer_list<BindType> params)
        {
            FuncMap *dfm=new FuncMap;

            dfm->base=base;
            dfm->func=func;
            dfm->result=ToToken(result);

            dfm->param.reserve(params.size());
            for(const BindType type:params)
                dfm->param.push_back(ToToken(type));

            return dfm;
        }
    }//namespace detail

    bool Module::_MapFuncTyped(const char *name,void *this_pointer,void *func_pointer,detail::BindType result,std::initializer_list<detail::BindType> params)
    {
        if(!name||!(*name))
            return(false);

        if(func_map.find(name)!=func_map.end())
        {
            LogError("%s",
                     ("repeat func name:"+std::string(name)).c_str());
            return(false);
        }

        FuncMap *dfm=detail::CreateFuncMap(this_pointer,func_pointer,result,params);

        func_map.emplace(name,dfm);

        #ifdef _DEBUG
        {
            std::string func_intro=std::string(GetTokenName(dfm->result)) + " " + name + "(";

            for(size_t i=0;i<dfm->param.size();++i)
            {
                if(i>0)
                    func_intro.push_back(',');

                func_intro+=GetTokenName(dfm->param[i]);
            }

            func_intro.push_back(')');

            LogInfo("%s",
                ("映射函数成功，参数"
                 +NumberToString(static_cast<int>(dfm->param.size()))
                 +"个:"+func_intro).c_str());
        }
        #endif//_DEBUG

        return(true);
    }

    Func *Module::GetScriptFunc(const std::string &name)
    {
        const auto it=script_func.find(name);
        if(it!=script_func.end())
            return it->second;

           LogError("%s",
               ("没有找到指定脚本函数: "+name).c_str());
        return(nullptr);
    }

        FuncMap *Module::GetFuncMap(const std::string &name)
    {
        const auto it=func_map.find(name);
        if(it!=func_map.end())
            return it->second;
        else
            return(nullptr);
    }

    bool Module::AddEnum(const char *enum_name,EnumDef *script_enum)
    {
        if(enum_map.find(enum_name)!=enum_map.end())
        {
            LogError("%s",
                     ("枚举名称重复: "+std::string(enum_name)).c_str());
            return(false);
        }

        enum_map.emplace(enum_name,script_enum);
        return(true);
    }

    bool Module::AddScriptEnum(const std::string &enum_name,ScriptEnum script_enum)
    {
        if(script_enums.find(enum_name)!=script_enums.end())
        {
            LogError("%s",("脚本枚举名称重复: "+enum_name).c_str());
            return false;
        }

        script_enums.emplace(enum_name,std::move(script_enum));
        return true;
    }

    const ScriptEnum *Module::GetScriptEnum(const std::string &enum_name) const
    {
        const auto it=script_enums.find(enum_name);
        if(it==script_enums.end())
            return nullptr;
        return &it->second;
    }

    int32_t Module::AddScriptStruct(const std::string &name,ScriptStruct s)
    {
        if(script_struct_index.find(name)!=script_struct_index.end())
        {
            LogError("%s",("脚本结构体名称重复: "+name).c_str());
            return -1;
        }
        const int32_t id=static_cast<int32_t>(script_structs.size());
        script_structs.push_back(std::move(s));
        script_struct_index.emplace(name,id);
        return id;
    }

    const ScriptStruct *Module::GetScriptStruct(const std::string &name) const
    {
        const auto it=script_struct_index.find(name);
        if(it==script_struct_index.end())
            return nullptr;
        return &script_structs[it->second];
    }

    int32_t Module::GetScriptStructId(const std::string &name) const
    {
        const auto it=script_struct_index.find(name);
        if(it==script_struct_index.end())
            return -1;
        return it->second;
    }

    // C3：容器类型规范化键（kind + 各 TypeRef 的 kind/struct_id/container_id）。
    static std::string ContainerTypeKey(ContainerKind kind,TypeRef elem,TypeRef key,TypeRef value)
    {
        auto enc=[](TypeRef t)
        {
            return std::to_string(static_cast<int>(t.kind))+":"+std::to_string(t.struct_id)+":"+std::to_string(t.container_id);
        };
        return std::to_string(static_cast<int>(kind))+"|"+enc(elem)+"|"+enc(key)+"|"+enc(value);
    }

    int32_t Module::InternContainer(ContainerKind kind,TypeRef elem,TypeRef key,TypeRef value)
    {
        const std::string k=ContainerTypeKey(kind,elem,key,value);
        const auto it=script_container_index.find(k);
        if(it!=script_container_index.end())
            return it->second;
        const int32_t id=static_cast<int32_t>(script_containers.size());
        ContainerTypeDef def;
        def.kind=kind;
        def.elem=elem;
        def.key=key;
        def.value=value;
        script_containers.push_back(def);
        script_container_index.emplace(k,id);
        return id;
    }

    const ContainerTypeDef *Module::GetScriptContainer(int32_t id) const
    {
        if(id<0||static_cast<size_t>(id)>=script_containers.size())
            return nullptr;
        return &script_containers[id];
    }

    PropertyMap *Module::GetPropertyMap(const std::string &name)
    {
        const auto it=prop_map.find(name);
        if(it!=prop_map.end())
            return it->second;
        else
            return(nullptr);
    }

    /**
    * 注册已解析的脚本函数（接管所有权；仅登记，字节码由 BuildBytecode 统一生成）
    */
    bool Module::RegisterScriptFunc(Func *func)
    {
        if(!func)
            return(false);

        if(script_func.find(func->func_name)!=script_func.end())
        {
            LogError("%s",("脚本函数名称重复: "+func->func_name).c_str());
            delete func;
            return(false);
        }

        script_func.emplace(func->func_name,func);

        return(true);
    }

    // AddScript / BuildBytecode 属编译器侧，见 DevilModuleCompile.cpp（devil_compiler）。

    void Module::Clear()
    {
        script_func.clear();
        string_list.clear();
        bytecode_module.Clear();
        script_enums.clear();
        script_structs.clear();
        script_struct_index.clear();
        package_name.clear();
        imports.clear();
        native_decls.clear();
        global_decls.clear();
    }

#ifdef _DEBUG
    void Module::LogPropertyList()
    {
        int n=static_cast<int>(prop_map.size());

        LogInfo("%s",("\n映射属性列表数量:"+NumberToString(n)).c_str());

        int i=0;
        for(const auto &kv:prop_map)
        {
            const std::string &name=kv.first;
            const PropertyMap *dpm=kv.second;

            LogInfo("%s",
                ("\t"+NumberToString(i)
                 +"\t"+std::string(GetTokenName(dpm->type))
                 +"\t"+name).c_str());
            ++i;
        }
    }

    void Module::LogMapFuncList()
    {
        int n=static_cast<int>(func_map.size());

        LogInfo("%s",("\n映射函数列表数量:"+NumberToString(n)).c_str());

        int i=0;
        for(const auto &kv:func_map)
        {
            std::string str;
            const std::string &name=kv.first;
            const FuncMap *dfm=kv.second;

            //str.Sprintf(u"\t%d\t%8s %s(",i,GetTokenName(dfm->result),name.wc_str());
            str.push_back('\t');
            str+=NumberToString(i);
            str.push_back('\t');
            str+=GetTokenName(dfm->result);
            str.push_back(' ');
            str+=name;
            str.push_back('(');

            for(int j=0;j<static_cast<int>(dfm->param.size());j++)
            {
                str+=GetTokenName(dfm->param[j]);

                if(j<static_cast<int>(dfm->param.size())-1)
                        str.push_back(',');
            }

                    str.push_back(')');

                    LogInfo("%s",str.c_str());
            ++i;
        }
    }

    void Module::LogScriptFuncList()
    {
        int n=static_cast<int>(script_func.size());

        LogInfo("%s",("\n脚本函数列表数量:"+NumberToString(n)).c_str());

        int i=0;
        for(const auto &kv:script_func)
        {
            const std::string &name=kv.first;

            LogInfo("%s",
                ("\t"+NumberToString(i)+"\t"+name).c_str());
            ++i;
        }
    }
#endif//_DEBUG
}//namespace devil
}//namespace hgl


