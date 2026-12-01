#pragma once

// Devil struct 实例堆（S2）：句柄槽表 + 引用计数 + 宿主可注入 C++ 分配器。
// 所有 struct 实例（脚本 managed / 宿主 native）一律经此分配/管理，为将来 tracing GC 打地基。
// 句柄编码：index(低32) | generation(高32)，存于 AstValue.data.u64；0 为 null 结构体。
// 引用计数即时回收；循环引用（A↔B）无法回收系 refcount 固有局限（文档明示，未来 mark-sweep 解决）。

#include <cstdint>
#include <cstddef>
#include <vector>
#include <hgl/devil/DevilValue.h>

namespace hgl::devil
{
    // 结构体实例分配器接口：宿主可注入引擎分配器；不注入时用内置 CRT。
    struct IStructAllocator
    {
        virtual void *Alloc(size_t bytes)=0;
        virtual void Free(void *ptr)=0;
        virtual ~IStructAllocator()=default;
    };

    // 默认 CRT 分配器（CMScript 为 STL-native，malloc/free 合规）。
    class CrtStructAllocator final : public IStructAllocator
    {
    public:
        void *Alloc(size_t bytes) override;
        void Free(void *ptr) override;
    };

    class StructHeap
    {
    public:
        // 与 StructDef::Kind 同值（独立定义以避免与 DevilBytecode.h 循环包含）。
        enum class SlotKind : uint8_t { Managed=0, Native=1 };

        struct Slot
        {
            uint32_t type_id=0;
            uint32_t refcount=0;
            uint32_t generation=1;       // 恒 >=1，避免与 null 句柄(0)冲突
            SlotKind kind=SlotKind::Managed;
            int32_t field_count=0;       // Managed 字段数
            bool live=false;
            uint8_t mark=0;              // 预留 tracing GC 标记位
            union { AstValue *fields; void *native_ptr; };
            void (*native_deleter)(void *)=nullptr;   // Native 槽宿主释放回调（S5 设置；null 则不动宿主内存）

            Slot():fields(nullptr){}
        };

    private:
        std::vector<Slot> slots;
        std::vector<uint32_t> free_list;
        IStructAllocator *alloc=nullptr;   // 不拥有；nullptr 时用内置 crt
        CrtStructAllocator crt;
        size_t live_count=0;
        size_t cap_slots=SIZE_MAX;         // 默认无上限；宿主可设（沙箱地基）

        IStructAllocator *Allocator(){return alloc?alloc:&crt;}
        uint32_t AcquireSlot();            // 取空闲槽或新增；超上限/越界返回 UINT32_MAX
        void FreeSlot(uint32_t index);     // refcount→0 时回收（managed 递归释放嵌套句柄）

    public:
        StructHeap()=default;
        ~StructHeap();
        StructHeap(const StructHeap &)=delete;
        StructHeap &operator=(const StructHeap &)=delete;

        void SetAllocator(IStructAllocator *a){alloc=a;}   // 不接管所有权
        void SetCapSlots(size_t cap){cap_slots=cap;}
        size_t GetCapSlots() const{return cap_slots;}
        size_t GetLiveCount() const{return live_count;}
        size_t GetSlotCount() const{return slots.size();}

        // 分配 managed 零初始化实例（field_count 个 AstValue 字段，refcount=1）；失败/超上限返回 0。
        uint64_t AllocManaged(int32_t type_id,int32_t field_count);
        // 包装宿主 native 对象（不分配宿主内存，refcount=1）；host_ptr 为空/超上限返回 0。
        uint64_t WrapNative(int32_t type_id,void *host_ptr,void(*deleter)(void *)=nullptr);

        void Retain(uint64_t handle);      // ++refcount（null/stale 无操作）
        void Release(uint64_t handle);     // --refcount，→0 回收（null/stale 无操作）
        Slot *Resolve(uint64_t handle);    // 校验 index+generation；null/越界/stale→nullptr
        AstValue *GetFields(uint64_t handle);   // managed 字段数组；非 managed/stale→nullptr

        // S6：状态保存/恢复支持。
        const Slot *PeekSlot(uint32_t index) const{return index<slots.size()?&slots[index]:nullptr;}
        // 清空堆（销毁所有存活实例，复位槽表/空闲表/计数），供 LoadState 重建前调用。
        void ClearForRestore();
        // 按保存的 index/generation 精确重建一个 managed 槽（句柄保持不变，无需重映射）。
        // fields 为 field_count 个已解码字段值（按值深拷贝；句柄为普通整数拷贝，不 retain——
        // 各槽 refcount 由记录单独恢复）。须先 ClearForRestore；index 槽须为空。失败返回 false。
        bool RestoreManaged(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,
                            int32_t field_count,const AstValue *fields);
        // 重建空闲表（所有非存活槽），供恢复后继续分配复用。
        void FinishRestore();

        // 预留 tracing GC 钩子（本轮不实现）：未来 Mark/Sweep/EnumerateRoots/TraceSlot
        // 将复用 Slot.mark 与槽表遍历；当前回收完全由 Retain/Release 引用计数驱动。
    };

    // S5：宿主侧 managed 结构体访问器。managed 实例无宿主内存布局，不能按 NativeT* 编组；
    // 宿主改用本访问器按句柄读写字段数组。写入 struct 值字段时须自行 Retain 新值 / Release 旧值
    // （与 VM SetField 所有权语义一致）；标量字段直接赋值即可。
    struct DevilStructRef
    {
        uint64_t handle=0;
        StructHeap *heap=nullptr;

        DevilStructRef()=default;
        DevilStructRef(uint64_t h,StructHeap *hp):handle(h),heap(hp){}

        bool IsValid() const{return heap && heap->Resolve(handle)!=nullptr;}
        int32_t FieldCount() const
        {
            StructHeap::Slot *s=heap?heap->Resolve(handle):nullptr;
            return s?s->field_count:0;
        }
        AstValue *Fields() const{return heap?heap->GetFields(handle):nullptr;}
    };
}