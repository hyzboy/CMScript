#include <hgl/devil/DevilContext.h>

namespace hgl::devil
{
    AstValue Context::Call(const char *qualified_name,const std::vector<AstValue> &args)
    {
        if(!module || !qualified_name || !*qualified_name)
        {
            LogError("%s","Call missing bytecode module or function name");
            return AstValue::MakeVoid();
        }

        current_func=qualified_name;
        State=dvsRun;

        if(bytecode_vm.Execute(qualified_name,args))
        {
            State=dvsStop;
            return bytecode_vm.GetLastResult();
        }

        LogError("%s",("bytecode execute failed: "+bytecode_vm.GetError()).c_str());
        State=dvsStop;
        return AstValue::MakeVoid();
    }

    bool Context::Start(const char *qualified_entry)
    {
        if(!module || !qualified_entry || !*qualified_entry)
            return false;
        if(!module->GetFunction(qualified_entry))
            return false;
        Call(qualified_entry);
        return true;
    }

    void Context::Pause()
    {
        State=dvsPause;
    }

    void Context::Stop()
    {
        State=dvsStop;
    }

    bool Context::SaveState(std::vector<uint8_t> &)
    {
        LogError("%s","SaveState is not supported yet");
        return false;
    }

    bool Context::LoadState(const std::vector<uint8_t> &)
    {
        LogError("%s","LoadState is not supported yet");
        return false;
    }
}

