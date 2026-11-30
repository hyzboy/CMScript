#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <hgl/log/Log.h>
#include <hgl/devil/DevilValue.h>
#include <hgl/devil/DevilBytecode.h>

namespace hgl::devil
{
    /**
    * 虚拟机状态
    */
    enum VMState
    {
        dvsRun,     //运行
        dvsPause,   //暂停
        dvsStop,    //停止
    };//enum VMState

    /**
     * 虚拟机执行控制上下文（纯字节码）。
     * 函数名一律使用限定名 pkg::name；由 VM::CreateContext() 创建并绑定其 BytecodeModule。
     */
    class Context
    {
        OBJECT_LOGGER

        BytecodeModule *module=nullptr;
        BytecodeVM bytecode_vm;
        std::string current_func;

    protected:

        VMState State=dvsStop;                                               ///<虚拟机状态

    public:

        explicit Context(BytecodeModule *bm=nullptr)
            : module(bm),bytecode_vm(bm)
        {
        }

        virtual ~Context()=default;

        void SetBytecodeModule(BytecodeModule *bm)
        {
            module=bm;
            bytecode_vm.SetModule(bm);
        }

        BytecodeModule *GetBytecodeModule() const{return module;}

        AstValue Call(const char *qualified_name,const std::vector<AstValue> &args={});

        virtual bool Start(const char *qualified_entry);                     ///<开始运行虚拟机（同步执行至返回）
        virtual void Pause();                                                ///<暂停虚拟机，仅能从Run状态变为Pause，其它情况会失败
        virtual void Stop();                                                 ///<终止虚拟机，从任何状况变为Stop状态

        VMState GetState() const{return State;}                              ///<取得当前虚拟机状态

        virtual bool SaveState(std::vector<uint8_t> &);                      ///<保存状态(字节)（阶段10 实现）
        virtual bool LoadState(const std::vector<uint8_t> &);                ///<加载状态(字节)（阶段10 实现）
    };//class Context
}//namespace hgl::devil
