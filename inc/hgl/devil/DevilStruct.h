#pragma once

// Devil 统一实例堆（S2/C2）：句柄槽表 + 引用计数 + 宿主可注入 C++ 分配器。
// struct 实例（脚本 managed / 宿主 native）与容器实例（array/map/set）一律经此分配/管理，为将来 tracing GC 打地基。
// 句柄编码：index(低32) | generation(高32)，存于 AstValue.data.u64；0 为 null 实例。
// 引用计数即时回收；循环引用（A↔B）无法回收系 refcount 固有局限（文档明示，未来 mark-sweep 解决）。
// 容器存储（ArrayData/HashData）的元素/值句柄引用计数由堆统一 Retain/Release，与 struct 字段同契约。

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

    class StructHeap;   // 前置声明：容器存储持堆回指针仅用于 Release 元素句柄

    // ═══ C2：容器键（map/set 首版限标量与 string；struct/容器句柄键延后）═══
    struct DevilKey
    {
        TokenType tag=TokenType::Void;
        union { int64_t i64; uint64_t u64; double d; } scalar{0};
        std::string s;

        DevilKey()=default;
        static DevilKey FromValue(const AstValue &v);
        size_t Hash() const;
        bool operator==(const DevilKey &o) const;
        bool operator!=(const DevilKey &o) const {return !(*this==o);}
    };

    // ═══ C2：array<T> 存储——分配器背书变长 AstValue 缓冲 ═══
    // 所有权契约（与 struct 字段一致）：Push/Insert/Set 转移入参句柄引用（不内部 Retain）；
    // Remove/Clear/销毁内部 Release 元素句柄；Pop 转移末尾元素所有权给 out（不 Release）；Get 借用。
    struct ArrayData
    {
        IStructAllocator *alloc=nullptr;
        StructHeap *heap=nullptr;
        AstValue *data=nullptr;
        size_t count=0;
        size_t capacity=0;

        ArrayData()=default;
        ~ArrayData();
        ArrayData(const ArrayData &)=delete;
        ArrayData &operator=(const ArrayData &)=delete;

        void Init(IStructAllocator *a,StructHeap *h){alloc=a;heap=h;}
        bool Reserve(size_t n);
        bool Push(AstValue v);
        bool Pop(AstValue &out);
        bool Insert(size_t i,AstValue v);
        bool Remove(size_t i);
        bool Set(size_t i,AstValue v);
        const AstValue *Get(size_t i) const;
        size_t Length() const {return count;}
        void Resize(size_t n);
        void Clear();
        void Destroy(bool release_handles);

    private:
        void ReleaseElem(const AstValue &v);
        bool Grow(size_t need);
    };

    // ═══ C2：map<K,V>/set<T> 存储——分配器背书开放寻址哈希表（线性探测+墓碑）═══
    // 选手写而非 ankerl：完全掌控句柄 Retain/Release 站点、统一 IStructAllocator 契约
    // （计划明确许可的回退；键哈希/相等/增长/遍历可单测）。值所有权同 ArrayData。
    struct HashData
    {
        struct Bucket
        {
            uint8_t state=0;     // 0=空 1=占用 2=墓碑
            DevilKey key;
            AstValue value;      // map 用；set 恒 Void
        };

        IStructAllocator *alloc=nullptr;
        StructHeap *heap=nullptr;
        Bucket *buckets=nullptr;
        size_t capacity=0;       // 2 的幂
        size_t count=0;          // 占用数
        size_t used=0;           // 占用+墓碑（负载因子）
        bool has_value=false;    // map=true set=false

        HashData()=default;
        ~HashData();
        HashData(const HashData &)=delete;
        HashData &operator=(const HashData &)=delete;

        void Init(IStructAllocator *a,StructHeap *h,bool hv){alloc=a;heap=h;has_value=hv;}
        bool Set(const DevilKey &k,AstValue v);   // map：插入/覆盖（Release 旧值句柄，转移新）；返回是否新增
        bool Add(const DevilKey &k);              // set：去重插入；返回是否新增
        bool Has(const DevilKey &k) const;
        bool Get(const DevilKey &k,AstValue &out) const;   // 借用拷贝（不改计数）
        bool Remove(const DevilKey &k);           // Release 值句柄（map），置墓碑
        void Clear();                             // Release 全部值句柄，重置
        void Destroy(bool release_handles);
        size_t BucketCount() const{return capacity;}
        size_t Length() const{return count;}
        const Bucket *GetBucket(size_t i) const{return (buckets&&i<capacity)?&buckets[i]:nullptr;}

    private:
        bool FindSlot(const DevilKey &k,size_t &idx) const;
        bool Rehash(size_t newcap);
        void ReleaseValue(const AstValue &v);
    };

    class StructHeap
    {
    public:
        // 与 StructDef::Kind 同值（独立定义以避免与 DevilBytecode.h 循环包含）。
        // C2：统一实例堆——Managed/原生 struct 槽 + Array/Map/Set 容器槽共用同一句柄空间。
        enum class SlotKind : uint8_t { Managed=0, Native=1, Array=2, Map=3, Set=4 };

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
            void *container=nullptr;   // C2：ArrayData*（Array）或 HashData*（Map/Set）；其余槽为 null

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

        // ── C2：容器实例（统一句柄空间；type_id=容器注册表 id）──
        uint64_t AllocArray(int32_t type_id);   // 空数组；失败/超限 0
        uint64_t AllocMap(int32_t type_id);     // 空 map
        uint64_t AllocSet(int32_t type_id);     // 空 set
        ArrayData *GetArray(uint64_t handle);   // 仅 Array 槽；失效/null/异类 nullptr
        HashData *GetMap(uint64_t handle);      // 仅 Map 槽
        HashData *GetSet(uint64_t handle);      // 仅 Set 槽
        // C7 状态恢复原语（句柄值按整数拷贝、不 retain；refcount 由记录恢复）
        bool RestoreArray(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,size_t count,const AstValue *elems);
        bool RestoreMap(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,size_t n,const DevilKey *keys,const AstValue *vals);
        bool RestoreSet(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,size_t n,const DevilKey *keys);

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

    // C2：宿主侧容器访问器（句柄+堆）。写入句柄值元素须自行 Retain 新值 / Release 旧值
    // （与 VM 容器指令所有权语义一致）；标量元素直接传入即可。
    struct DevilArrayRef
    {
        uint64_t handle=0;
        StructHeap *heap=nullptr;
        DevilArrayRef()=default;
        DevilArrayRef(uint64_t h,StructHeap *hp):handle(h),heap(hp){}
        bool IsValid() const{return heap && heap->GetArray(handle)!=nullptr;}
        ArrayData *Data() const{return heap?heap->GetArray(handle):nullptr;}
        size_t Length() const{ArrayData *d=Data();return d?d->count:0;}
    };

    struct DevilMapRef
    {
        uint64_t handle=0;
        StructHeap *heap=nullptr;
        DevilMapRef()=default;
        DevilMapRef(uint64_t h,StructHeap *hp):handle(h),heap(hp){}
        bool IsValid() const{return heap && heap->GetMap(handle)!=nullptr;}
        HashData *Data() const{return heap?heap->GetMap(handle):nullptr;}
        size_t Length() const{HashData *d=Data();return d?d->count:0;}
    };

    struct DevilSetRef
    {
        uint64_t handle=0;
        StructHeap *heap=nullptr;
        DevilSetRef()=default;
        DevilSetRef(uint64_t h,StructHeap *hp):handle(h),heap(hp){}
        bool IsValid() const{return heap && heap->GetSet(handle)!=nullptr;}
        HashData *Data() const{return heap?heap->GetSet(handle):nullptr;}
        size_t Length() const{HashData *d=Data();return d?d->count:0;}
    };
}