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
        bool Resize(size_t n);   // A7：false=扩容 OOM，数组保持不变
        void Clear();
        void Destroy(bool release_handles);

    private:
        void ReleaseElem(const AstValue &v);
        bool Grow(size_t need);
    };

    // ═══ C2/F2：map<K,V>/set<T> 存储——分配器背书哈希 + 插入序链 ═══
    // 选手写而非 ankerl：完全掌控句柄 Retain/Release 站点、统一 IStructAllocator 契约
    // （计划明确许可的回退；键哈希/相等/增长/遍历可单测）。值所有权同 ArrayData。
    // F2 重构（取代原"线性探测+墓碑"布局）：
    //   ① 条目按页常驻，永不搬移；重哈希只重建稀疏桶索引（用缓存哈希），条目位置与游标保持稳定；
    //   ② 存活条目串成插入序双向链，MapKeys/SetKeys/DBCS 存档按插入序输出（覆盖键不移动位置）；
    //   ③ 删除的条目进空闲链复用，槽位回收由分配器统一管理，便于后续 GC。
    struct HashData
    {
        static constexpr size_t NIL=~static_cast<size_t>(0);   // 链尾/无链接标记
        static constexpr size_t PageEntries=16;                // 每页条目数（2 的幂）
        static constexpr size_t PageShift=4;

        struct Entry
        {
            DevilKey key;
            AstValue value;       // map 用；set 恒 Void
            size_t hash=0;        // 缓存键哈希（重哈希与相等判定免重算）
            size_t hash_next=NIL; // 同桶链（值为条目下标）
            size_t order_prev=NIL;// 插入序双向链
            size_t order_next=NIL;
            size_t free_next=NIL; // 空闲槽单链
            bool live=false;      // false=在空闲链上（或尚未使用）
            uint32_t gen=0;       // B5：每次槽重新启用 +1，令旧的 foreach 游标代际失配
        };

        IStructAllocator *alloc=nullptr;
        StructHeap *heap=nullptr;
        Entry **pages=nullptr;   // 条目页指针数组（数组本身可重分配；条目永不搬移）
        size_t *buckets=nullptr; // 稀疏桶索引：0=空，否则 条目下标+1
        size_t page_count=0;     // 已分配页数
        size_t bucket_cap=0;     // 桶数（2 的幂）
        size_t size=0;           // 已构造条目数（<= page_count*PageEntries）
        size_t count=0;          // 存活条目数
        size_t free_head=NIL;    // 空闲槽链头
        size_t order_head=NIL;   // 插入序链头（最早插入）
        size_t order_tail=NIL;   // 插入序链尾（最近插入）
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
        bool Remove(const DevilKey &k);           // Release 值句柄（map），槽位进空闲链
        void Clear();                             // Release 全部值句柄，条目全部回收进空闲链
        void Destroy(bool release_handles);

        size_t Length() const{return count;}               // 存活条目数
        size_t BucketCount() const{return bucket_cap;}     // 稀疏桶数（>= 存活数）
        size_t EntryCount() const{return size;}            // 条目槽数（含空闲链）

        // F2：按插入序游标遍历（下标/指针只在遍历期间容器不被改写时有效；到链尾返回 nullptr/NIL）。
        // 覆盖已有键不会移动其插入序位置（与 PHP/TS 的 Map 语义一致）。
        const Entry *EntryAt(size_t i) const;
        size_t FirstIndex() const{return order_head;}
        size_t NextIndex(size_t i) const{const Entry *e=EntryAt(i);return e?e->order_next:NIL;}
        // B5：foreach 对外游标改为 gen(高32)|index(低32) 打包的 int64（-1=结束/无效）。
        // 槽位被回收后重新启用会 ++gen，持有旧游标的迭代会代际失配而"提前结束"，
        // 不会再复活到复用的槽位上（旧实现可造成每轮插入的 for 循环永不终止）。
        int64_t FirstCursor() const;
        int64_t NextCursor(int64_t c) const;
        const Entry *FirstEntry() const{return EntryAt(order_head);}
        const Entry *NextEntry(const Entry *e) const;

    private:
        Entry *Slot(size_t i);
        const Entry *Slot(size_t i) const;
        size_t Lookup(const DevilKey &k) const;    // 返回条目下标或 NIL
        bool Acquire(size_t &idx);                 // 空闲链或新页取一个已构造条目槽
        bool AddPage();
        bool RebuildBuckets(size_t newcap);        // 只重建桶索引，条目不搬移
        void Unlink(Entry *e,size_t idx,AstValue &victim);  // 摘双链 + 值移出到 victim + 入空闲链（调用方存储定形后 Release）
        void ReleaseValue(const AstValue &v);
    };

    class StructHeap
    {
    public:
        // 与 StructDef::Kind 同值（独立定义以避免与 DevilBytecode.h 循环包含）。
        // C2：统一实例堆——Managed/原生 struct 槽 + Array/Map/Set 容器槽共用同一句柄空间。
        enum class SlotKind : uint8_t { Managed=0, Native=1, Array=2, Map=3, Set=4 };

        // D2：DBCS blob 恢复的槽索引上限（防恶意 blob 触发 slots 无界 resize）。
        // 槽表由 AcquireSlot 稠密增长（空闲链复用），合法存档的 index 恒 <= 历史峰值槽数，
        // 4M 对脚本实例规模已是极大余量；超过即视为损坏数据。
        static constexpr uint32_t kMaxRestoreSlot=1u<<22;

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
        IStructAllocator *GetAllocator() const{return alloc;}   // 外部分配器（null=内置 crt）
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
        // D3（事务化恢复）：接管另一临时堆的全部槽。先销毁本堆旧实例，再搬移槽表/空闲表，
        // 并把容器回指针（ArrayData/HashData 的 heap/alloc）修正到本堆。src 之后为空堆。
        // 用法：LoadState 先把 blob 全部 Restore* 到临时堆，全部成功后一次性 MoveFrom，
        // 中途任何失败都不影响本堆原有状态。
        void MoveFrom(StructHeap &&src);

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

    // C2：宿主侧容器访问器（句柄+堆）。写入句柄值元素须以"持有一个引用"的形态传入：
    // 若自己还要保留新句柄，写入前须自行 Retain（Set/Insert/Push 内部不再 Retain，直接转移入参）；
    // 被覆盖/删除的旧值容器内部已 Release，宿主**不得**再对旧值 Release（否则双重释放——
    // 此处与 DevilStructRef 裸字段写入不同，字段数组写入无容器托管）。标量元素直接传入即可。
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
        // F2：宿主侧按插入序枚举（nullptr 表示结束；遍历期间不得改写容器）
        const HashData::Entry *First() const{HashData *d=Data();return d?d->FirstEntry():nullptr;}
        const HashData::Entry *Next(const HashData::Entry *e) const{HashData *d=Data();return d?d->NextEntry(e):nullptr;}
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
        // F2：宿主侧按插入序枚举（nullptr 表示结束；遍历期间不得改写容器）
        const HashData::Entry *First() const{HashData *d=Data();return d?d->FirstEntry():nullptr;}
        const HashData::Entry *Next(const HashData::Entry *e) const{HashData *d=Data();return d?d->NextEntry(e):nullptr;}
    };
}