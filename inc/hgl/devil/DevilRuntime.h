#pragma once

// DevilScript 运行时（阶段6：纯字节码 Context + 新公共 API）。
//   Compiler.AddSource → BuildProgram → Program
//   VM.Load(program / 序列化字节) → BindNative(限定名) → CreateContext → Call/Start("pkg::func")
// VM 持有独立的 BytecodeModule 副本；Context 仅经 BytecodeVM 执行。

#include <cstdint>
#include <string>
#include <vector>
#include <ankerl/unordered_dense.h>
#include <hgl/log/Log.h>
#include <hgl/devil/DevilCompiler.h>
#include <hgl/devil/DevilModule.h>
#include <hgl/devil/DevilContext.h>

namespace hgl::devil
{
    /**
     * 字节码虚拟机：加载 Program/DBCM 制品，绑定宿主 native，创建执行上下文。
     */
    class VM
    {
        OBJECT_LOGGER

        BytecodeModule module_;
        ankerl::unordered_dense::map<std::string,void *> host_globals_;   //宿主全局映射（阶段9 接入执行）

    public:

        VM()=default;
        ~VM()=default;

        VM(const VM &)=delete;
        VM &operator=(const VM &)=delete;

        bool Load(const Program &prog);                                      ///<复制编译产物的字节码与段表（native 绑定为空，惰性绑定）
        bool Load(const std::vector<uint8_t> &bytes);                        ///<反序列化 DBCM v6 制品（兼容 v3/v4/v5）

        template<typename R,typename... Args>
        bool BindNative(const char *qualified_name,R (*fn)(Args...))
        {
            return ::hgl::devil::BindNative(module_,qualified_name,fn);
        }

        bool MapProperty(const char *qualified_name,void *addr);             ///<映射宿主全局变量（按限定名）

        bool VerifyBindings(std::string &error){return module_.VerifyBindings(error);}

        // 生命周期契约：Context 持有本 VM module_ 的裸指针；调用方接管所有权（负责 delete），
        // 且必须先于本 VM 析构销毁全部 Context；VM 不可拷贝。
        Context *CreateContext();                                            ///<创建绑定本 VM 字节码的执行上下文（调用方接管所有权）

        BytecodeModule *GetBytecodeModule(){return &module_;}
    };//class VM
}//namespace hgl::devil