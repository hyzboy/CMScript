#include <hgl/devil/DevilRuntime.h>

namespace hgl::devil
{
    bool VM::Load(const Program &prog)
    {
        module_.Clear();

        for(const auto &kv:prog.bytecode.GetFunctions())
        {
            if(!module_.AddFunction(kv.second))
            {
                LogError("%s",("VM.Load: duplicate bytecode function '"+kv.first+"'").c_str());
                return false;
            }
        }

        module_.GetPackages()=prog.bytecode.GetPackages();
        module_.GetSymbols()=prog.bytecode.GetSymbols();
        module_.GetNativeImports()=prog.bytecode.GetNativeImports();
        module_.GetGlobals()=prog.bytecode.GetGlobals();
        module_.GetEnums()=prog.bytecode.GetEnums();

        std::string error;
        if(!module_.Verify(error))
        {
            LogError("%s",("VM.Load: "+error).c_str());
            return false;
        }

        return true;
    }

    bool VM::Load(const std::vector<uint8_t> &bytes)
    {
        if(!module_.Deserialize(bytes))
        {
            LogError("%s","VM.Load: deserialize failed");
            return false;
        }

        std::string error;
        if(!module_.Verify(error))
        {
            LogError("%s",("VM.Load: "+error).c_str());
            return false;
        }

        return true;
    }

    bool VM::MapProperty(const char *qualified_name,void *addr)
    {
        if(!qualified_name || !*qualified_name || !addr)
            return false;

        if(host_globals_.find(qualified_name)!=host_globals_.end())
        {
            LogError("%s",("VM.MapProperty: duplicate global '"+std::string(qualified_name)+"'").c_str());
            return false;
        }

        host_globals_.emplace(qualified_name,addr);
        return true;
    }

    Context *VM::CreateContext()
    {
        return new Context(&module_);
    }
}//namespace hgl::devil