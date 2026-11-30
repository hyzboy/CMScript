#include <hgl/devil/DevilModule.h>
#include "DevilCommand.h"
#include "DevilNumber.h"
#include "DevilParse.h"
#include "DevilBytecodeBuilder.h"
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
                case detail::BindType::UInt:   return TokenType::UInt;
                case detail::BindType::UInt8:  return TokenType::UInt8;
                case detail::BindType::UInt16: return TokenType::UInt16;
                case detail::BindType::Float:  return TokenType::Float;
                case detail::BindType::String: return TokenType::String;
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
        Parse parse(this,intro);
        TokenType type;
        std::string name;

        type=parse.GetToken(name);

        parse.GetToken(name);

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

        FuncMap *dfm=new FuncMap;

        dfm->base=this_pointer;
        dfm->func=func_pointer;
        dfm->result=ToToken(result);

        dfm->param.reserve(params.size());
        for(const detail::BindType type:params)
            dfm->param.push_back(ToToken(type));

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

    PropertyMap *Module::GetPropertyMap(const std::string &name)
    {
        const auto it=prop_map.find(name);
        if(it!=prop_map.end())
            return it->second;
        else
            return(nullptr);
    }

    /**
    * 添加脚本并编译
    * @param source 脚本
    * @param source_length 脚本长度，-1表示自动检测
    * @return 是否添加并编译成功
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

        if(use_bytecode)
        {
            bytecode_module.SetHostModule(this);
            BytecodeBuilder builder(this,&bytecode_module);
            if(!builder.BuildAndAdd(func))
            {
                LogError("%s",("编译字节码失败: "+builder.GetError()).c_str());
                script_func.erase(func->func_name);
                delete func;
                return(false);
            }
        }

        return(true);
    }

    bool Module::AddScript(const char *source,int source_length)
    {
        if(!source)return(false);

        if(source_length==-1)
            source_length=strlen(source);

        if(source_length<1)
            return(false);

        Parse parse(this,source,source_length);
        std::string name;

        bytecode_module.SetHostModule(this);

        auto is_type_token=[this](TokenType type,const std::string &name)
        {
            if(type==TokenType::Bool || type==TokenType::String
                || type==TokenType::Int || type==TokenType::UInt
                || type==TokenType::Int8 || type==TokenType::UInt8
                || type==TokenType::Int16 || type==TokenType::UInt16
                || type==TokenType::Float || type==TokenType::Void)
                return true;

            if(type==TokenType::Identifier)
                return GetScriptEnum(name)!=nullptr;

            return false;
        };

        auto resolve_type=[this](TokenType type,const std::string &name)
        {
            if(type!=TokenType::Identifier)
                return type;
            if(const ScriptEnum *enum_def=GetScriptEnum(name))
                return enum_def->underlying;
            return type;
        };

        while(true)
        {
            TokenType type=parse.GetToken(name);

            if(type==TokenType::Func)
            {
                LogError("%s","'func' keyword is not supported. Use 'return_type name()' syntax.");
                return(false);
            }

            if(is_type_token(type,name))
            {
                std::string func_name;
                if(parse.GetToken(func_name)!=TokenType::Identifier)
                {
                    LogError("%s","function name expected after return type");
                    return(false);
                }

                if(script_func.find(func_name)==script_func.end())   //查找是否有同样的函数名存在
                {
                    Func *func=new Func(this,func_name);
                    func->SetReturnType(resolve_type(type,name));

                    LogInfo("%s",("function "+func_name+"()\n{").c_str());

                    if(parse.ParseFunc(func))                   //解析函数
                    {
                        script_func.emplace(func_name,func);

                        if(use_bytecode)
                        {
                            BytecodeBuilder builder(this,&bytecode_module);
                            if(!builder.BuildAndAdd(func))
                            {
                                LogError("%s",("编译字节码失败: "+builder.GetError()).c_str());
                                return(false);
                            }
                        }

                        LogInfo("%s","}\n");
                    }
                    else
                    {
                        delete func;

                        LogError("%s",("解晰函数失败: "+func_name).c_str());
                        return(false);
                    }
                }
                else
                {
                    LogError("%s",("脚本函数名称重复: "+func_name).c_str());
                    return(false);
                }

                continue;
            }//if type == TokenType::Func
            else
            if(type==TokenType::Enum)
            {
                if(!parse.ParseEnum())
                    return false;
            }//if type == TokenType::Enum
            else
            if(type==TokenType::Const)
            {
            }
            else
                break;
        }//while

        return(true);
    }

    bool Module::BuildBytecode()
    {
        bytecode_module.SetHostModule(this);
        bytecode_module.Clear();

        BytecodeBuilder builder(this,&bytecode_module);
        for(const auto &kv:script_func)
        {
            if(!builder.BuildAndAdd(kv.second))
            {
                LogError("%s",("编译字节码失败: "+builder.GetError()).c_str());
                return false;
            }
        }

        return true;
    }

    void Module::Clear()
    {
        script_func.clear();
        string_list.clear();
        bytecode_module.Clear();
        script_enums.clear();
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


