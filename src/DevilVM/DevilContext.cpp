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

    bool Context::SaveState(std::vector<uint8_t> &out_data)
    {
        // 保存点不变量：仅 Pause/Stop（指令边界）可保存；Run 中途拒绝。
        if(State!=dvsPause && State!=dvsStop)
        {
            LogError("%s","SaveState requires Pause or Stop state");
            return false;
        }

        if(!bytecode_vm.SaveState(out_data))
        {
            LogError("%s","SaveState failed (no module or invalid save point)");
            return false;
        }
        return true;
    }

    bool Context::LoadState(const std::vector<uint8_t> &data)
    {
        if(!bytecode_vm.LoadState(data))
        {
            LogError("%s",("LoadState failed: "+bytecode_vm.GetError()).c_str());
            return false;
        }

        // 有未完成调用帧 → Pause（可续跑）；否则 Stop。
        // native 实现与宿主 MapProperty 全局由宿主在此之后另行重绑。
        State=bytecode_vm.HasPendingFrames()?dvsPause:dvsStop;
        return true;
    }
}

