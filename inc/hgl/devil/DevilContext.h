#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <hgl/log/Log.h>
#include <hgl/devil/DevilValue.h>
#include <hgl/devil/DevilBytecode.h>

namespace hgl::devil
{
    // VMState（dvsRun/dvsPause/dvsStop）定义于 DevilBytecode.h（阶段10：状态序列化需要）。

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

        // S2：struct 堆配置（宿主可注入 C++ 分配器/槽上限；实例由本 Context 的 BytecodeVM 独立持有）。
        void SetStructAllocator(IStructAllocator *a){bytecode_vm.GetStructHeap().SetAllocator(a);}
        void SetStructCapSlots(size_t cap){bytecode_vm.GetStructHeap().SetCapSlots(cap);}
        size_t GetStructLiveCount() const{return bytecode_vm.GetStructHeap().GetLiveCount();}
        StructHeap &GetStructHeap(){return bytecode_vm.GetStructHeap();}

        // A2 所有权契约：Call 以 StealLastResult 移交结果——返回值若为 struct/容器句柄，
        // 其引用归宿主所有，不再受后续 Execute/Resume 影响（修复此前悬垂问题）；
        // 宿主用毕必须调用 ReleaseValue() 归还（对非句柄值调用为空操作，可无脑调用）。
        AstValue Call(const char *qualified_name,const std::vector<AstValue> &args={});
        void ReleaseValue(const AstValue &v){bytecode_vm.ReleaseVal(v);}   ///<归还 Call 移交的句柄结果

        virtual bool Start(const char *qualified_entry);                     ///<开始运行虚拟机（同步执行至返回）
        virtual void Pause();                                                ///<暂停虚拟机，仅能从Run状态变为Pause，其它情况会失败
        virtual void Stop();                                                 ///<终止虚拟机，从任何状况变为Stop状态

        VMState GetState() const{return State;}                              ///<取得当前虚拟机状态

        // 阶段10：执行状态保存/恢复。仅 Pause/Stop 状态可保存（指令边界保存点）。
        // LoadState 只恢复执行状态（栈/帧/全局/结果）；native 实现与宿主 MapProperty
        // 全局由宿主在恢复后另行重绑（脚本侧全局值随状态快照恢复）。
        virtual bool SaveState(std::vector<uint8_t> &);                      ///<保存状态(字节)
        virtual bool LoadState(const std::vector<uint8_t> &);                ///<加载状态(字节)
    };//class Context
}//namespace hgl::devil
