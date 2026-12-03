#include <hgl/devil/DevilRuntime.h>

namespace hgl::devil
{
    namespace
    {
        bool HasGlobalDef(const BytecodeModule &m,const std::string &name)
        {
            for(const GlobalDef &g:m.GetGlobals())
                if(g.qualified_name==name)
                    return true;
            return false;
        }
    }

    bool VM::Load(const Program &prog)
    {
        // D12：事务性加载——先在临时模块组装并校验，成功后整体交换提交。
        // 任一步失败时 module_ 保持原状（不再先 Clear 后失败留下混合模块）。
        BytecodeModule tmp;

        for(const auto &kv:prog.bytecode.GetFunctions())
        {
            if(!tmp.AddFunction(kv.second))
            {
                LogError("%s",("VM.Load: duplicate bytecode function '"+kv.first+"'").c_str());
                return false;
            }
        }

        tmp.GetPackages()=prog.bytecode.GetPackages();
        tmp.GetSymbols()=prog.bytecode.GetSymbols();
        tmp.GetNativeImports()=prog.bytecode.GetNativeImports();
        tmp.GetGlobals()=prog.bytecode.GetGlobals();
        tmp.GetEnums()=prog.bytecode.GetEnums();
        tmp.GetStructs()=prog.bytecode.GetStructs();   // S1：结构体注册表（struct_id=下标），缺失会使 Verify 因悬空 struct_id 失败
        tmp.GetContainerTypes()=prog.bytecode.GetContainerTypes();   // C1/C4：容器注册表（container_id=下标），缺失会使 Verify 因悬空 container_id 失败

        std::string error;
        if(!tmp.Verify(error))
        {
            LogError("%s",("VM.Load: "+error).c_str());
            return false;
        }

        for(const auto &kv:host_globals_)   // 重新应用宿主全局绑定（支持先 MapProperty 后 Load）
        {
            if(!HasGlobalDef(tmp,kv.first))
            {
                LogError("%s",("VM.Load: host-bound global not in program: '"+kv.first+"'").c_str());
                return false;
            }
            tmp.BindGlobalAddress(kv.first,kv.second);
        }

        module_.SwapContents(tmp);   // tmp 携旧内容析构：释放旧 FuncMap，native 绑定/注册表随重载清空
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

        for(const auto &kv:host_globals_)   // 重新应用宿主全局绑定（Clear 已清表；支持先 MapProperty 后 Load）
        {
            if(!HasGlobalDef(module_,kv.first))
            {
                LogError("%s",("VM.Load: host-bound global not in program: '"+kv.first+"'").c_str());
                return false;
            }
            module_.BindGlobalAddress(kv.first,kv.second);
        }
        return true;
    }

    bool VM::MapProperty(const char *qualified_name,void *addr)
    {
        if(!qualified_name || !*qualified_name || !addr)
            return false;

        // 已加载程序时名字必须在全局表中；未加载（先 MapProperty 后 Load）延迟到 Load 校验。
        if(!module_.GetGlobals().empty() && !HasGlobalDef(module_,qualified_name))
        {
            LogError("%s",("VM.MapProperty: unknown global '"+std::string(qualified_name)+"'").c_str());
            return false;
        }

        if(host_globals_.find(qualified_name)!=host_globals_.end())
        {
            LogError("%s",("VM.MapProperty: duplicate global '"+std::string(qualified_name)+"'").c_str());
            return false;
        }

        host_globals_.emplace(qualified_name,addr);
        module_.BindGlobalAddress(qualified_name,addr);   // 阶段9：接入执行（LoadGlobal/StoreGlobal 经此读写宿主）
        return true;
    }

    Context *VM::CreateContext()
    {
        return new Context(&module_);
    }
}//namespace hgl::devil