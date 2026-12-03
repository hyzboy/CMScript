#include <hgl/devil/DevilStruct.h>

#include <cstdlib>   // malloc/free（CMScript STL-native）
#include <new>       // placement new
#include <functional>   // std::hash（DevilKey）
#include <utility>      // std::move
#include <vector>       // B4：延迟释放的暂存容器

namespace hgl::devil
{
    void *CrtStructAllocator::Alloc(size_t bytes){return std::malloc(bytes);}
    void CrtStructAllocator::Free(void *ptr){std::free(ptr);}

    StructHeap::~StructHeap()
    {
        ClearForRestore();
    }

    void StructHeap::ClearForRestore()
    {
        // 整体销毁：逐槽释放实例内存（不递归 Release，嵌套句柄指向同堆其它槽，各自独立回收）。
        for(uint32_t i=0;i<slots.size();++i)
        {
            Slot &s=slots[i];
            if(!s.live)continue;
            if(s.kind==SlotKind::Managed)
            {
                if(s.fields)
                {
                    for(int32_t f=0;f<s.field_count;++f)s.fields[f].~AstValue();
                    Allocator()->Free(s.fields);
                    s.fields=nullptr;
                }
            }
            else if(s.kind==SlotKind::Native)
            {
                if(s.native_ptr&&s.native_deleter)s.native_deleter(s.native_ptr);
                s.native_ptr=nullptr;
            }
            else if(s.kind==SlotKind::Array)
            {
                if(s.container){static_cast<ArrayData *>(s.container)->Destroy(false);Allocator()->Free(s.container);s.container=nullptr;}
            }
            else if(s.kind==SlotKind::Map||s.kind==SlotKind::Set)
            {
                if(s.container){static_cast<HashData *>(s.container)->Destroy(false);Allocator()->Free(s.container);s.container=nullptr;}
            }
            s.live=false;
        }
        slots.clear();
        free_list.clear();
        live_count=0;
    }

    bool StructHeap::RestoreManaged(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,
                                    int32_t field_count,const AstValue *fields)
    {
        if(field_count<0||generation==0)return false;
        if(refcount==0)return false;   // B6：refcount=0 的存档槽永不可再释放（敌意存档导致永久泄漏）
        if(index>=kMaxRestoreSlot)return false;   // D2：防恶意索引撑爆槽表
        if(live_count>=cap_slots)return false;
        if(index>=slots.size())slots.resize(static_cast<size_t>(index)+1);
        Slot &s=slots[index];
        if(s.live)return false;   // 槽须为空（ClearForRestore 后重建）
        s.type_id=type_id;
        s.kind=SlotKind::Managed;
        s.generation=generation;
        s.refcount=refcount;
        s.field_count=field_count;
        s.mark=0;
        s.native_deleter=nullptr;
        s.live=true;
        if(field_count>0)
        {
            void *mem=Allocator()->Alloc(sizeof(AstValue)*static_cast<size_t>(field_count));
            if(!mem)
            {
                s.fields=nullptr;
                s.live=false;
                s.refcount=0;
                s.field_count=0;
                return false;
            }
            s.fields=static_cast<AstValue *>(mem);
            for(int32_t f=0;f<field_count;++f)
            {
                new(&s.fields[f])AstValue();
                if(fields)s.fields[f]=fields[f];   // 深拷贝 string；句柄按整数拷贝，不 retain
            }
        }
        else
            s.fields=nullptr;
        ++live_count;
        return true;
    }

    void StructHeap::FinishRestore()
    {
        free_list.clear();
        for(uint32_t i=0;i<slots.size();++i)
            if(!slots[i].live)free_list.push_back(i);
    }

    void StructHeap::MoveFrom(StructHeap &&src)
    {
        // D3：事务化接管。调用方已在临时堆上完成全部 Restore*（任何失败都不会走到这里），
        // 此处销毁本堆旧实例并整体搬入新槽表；容器存储持 heap/alloc 回指针，必须逐槽修正。
        // 分配器语义：外部分配器取本堆 alloc（调用方保证临时堆用同一分配器构建实例）；
        // 双方均为内置 crt 时跨实例安全（CrtStructAllocator 统一走 malloc/free）。
        ClearForRestore();
        slots=std::move(src.slots);
        free_list=std::move(src.free_list);
        live_count=src.live_count;
        src.live_count=0;
        src.slots.clear();
        src.free_list.clear();
        for(uint32_t i=0;i<slots.size();++i)
        {
            Slot &s=slots[i];
            if(!s.live||!s.container)continue;
            if(s.kind==SlotKind::Array)
            {
                ArrayData *a=static_cast<ArrayData *>(s.container);
                a->heap=this;a->alloc=Allocator();
            }
            else   // Map/Set
            {
                HashData *h=static_cast<HashData *>(s.container);
                h->heap=this;h->alloc=Allocator();
            }
        }
    }

    uint32_t StructHeap::AcquireSlot()
    {
        if(live_count>=cap_slots)return UINT32_MAX;
        uint32_t idx;
        if(!free_list.empty())
        {
            idx=free_list.back();
            free_list.pop_back();
        }
        else
        {
            if(slots.size()>=static_cast<size_t>(UINT32_MAX))return UINT32_MAX;
            idx=static_cast<uint32_t>(slots.size());
            slots.emplace_back();
        }
        Slot &s=slots[idx];
        s.live=true;
        s.refcount=1;
        s.mark=0;
        // generation 保持：新槽默认 1，复用槽在 FreeSlot 时已 bump。
        ++live_count;
        return idx;
    }

    void StructHeap::FreeSlot(uint32_t index)
    {
        Slot &s=slots[index];
        if(!s.live)return;
        if(s.kind==SlotKind::Managed)
        {
            if(s.fields)
            {
                // 先递归释放嵌套句柄引用（struct/array/map/set；string 由 ~AstValue 释放）。
                // 此时本槽 refcount 已为 0 且仍 live，嵌套回指本槽的 Release 会被 refcount==0 守卫挡住，无双重释放。
                for(int32_t f=0;f<s.field_count;++f)
                {
                    const AstValue &fv=s.fields[f];
                    if(fv.data.u64!=0 && (fv.type==TokenType::Struct || fv.IsContainer()))
                        Release(fv.data.u64);
                }
                for(int32_t f=0;f<s.field_count;++f)s.fields[f].~AstValue();
                Allocator()->Free(s.fields);
                s.fields=nullptr;
            }
        }
        else if(s.kind==SlotKind::Native)
        {
            if(s.native_ptr&&s.native_deleter)s.native_deleter(s.native_ptr);
            s.native_ptr=nullptr;
        }
        else if(s.kind==SlotKind::Array)
        {
            if(s.container){static_cast<ArrayData *>(s.container)->Destroy(true);Allocator()->Free(s.container);s.container=nullptr;}
        }
        else if(s.kind==SlotKind::Map||s.kind==SlotKind::Set)
        {
            if(s.container){static_cast<HashData *>(s.container)->Destroy(true);Allocator()->Free(s.container);s.container=nullptr;}
        }
        s.live=false;
        s.refcount=0;
        s.field_count=0;
        s.native_deleter=nullptr;
        s.container=nullptr;
        ++s.generation;
        if(s.generation==0)s.generation=1;   // 恒 >=1
        --live_count;
        free_list.push_back(index);
    }

    uint64_t StructHeap::AllocManaged(int32_t type_id,int32_t field_count)
    {
        if(field_count<0)return 0;
        const uint32_t idx=AcquireSlot();
        if(idx==UINT32_MAX)return 0;
        Slot &s=slots[idx];
        s.type_id=static_cast<uint32_t>(type_id);
        s.kind=SlotKind::Managed;
        s.field_count=field_count;
        s.native_deleter=nullptr;
        if(field_count>0)
        {
            void *mem=Allocator()->Alloc(sizeof(AstValue)*static_cast<size_t>(field_count));
            if(!mem)
            {
                s.fields=nullptr;
                FreeSlot(idx);   // 分配失败回滚槽
                return 0;
            }
            s.fields=static_cast<AstValue *>(mem);
            for(int32_t f=0;f<field_count;++f)new(&s.fields[f])AstValue();   // 零初始化 Void
        }
        else
            s.fields=nullptr;
        return (static_cast<uint64_t>(s.generation)<<32)|static_cast<uint64_t>(idx);
    }

    uint64_t StructHeap::WrapNative(int32_t type_id,void *host_ptr,void(*deleter)(void *))
    {
        if(!host_ptr)return 0;
        const uint32_t idx=AcquireSlot();
        if(idx==UINT32_MAX)return 0;
        Slot &s=slots[idx];
        s.type_id=static_cast<uint32_t>(type_id);
        s.kind=SlotKind::Native;
        s.field_count=0;
        s.native_ptr=host_ptr;
        s.native_deleter=deleter;
        return (static_cast<uint64_t>(s.generation)<<32)|static_cast<uint64_t>(idx);
    }

    StructHeap::Slot *StructHeap::Resolve(uint64_t handle)
    {
        if(handle==0)return nullptr;
        const uint32_t idx=static_cast<uint32_t>(handle&0xFFFFFFFFu);
        const uint32_t gen=static_cast<uint32_t>(handle>>32);
        if(idx>=slots.size())return nullptr;
        Slot &s=slots[idx];
        if(!s.live||s.generation!=gen)return nullptr;
        return &s;
    }

    void StructHeap::Retain(uint64_t handle)
    {
        Slot *s=Resolve(handle);
        if(s)++s->refcount;
    }

    void StructHeap::Release(uint64_t handle)
    {
        Slot *s=Resolve(handle);
        if(!s||s->refcount==0)return;
        if(--s->refcount==0)
            FreeSlot(static_cast<uint32_t>(handle&0xFFFFFFFFu));
    }

    AstValue *StructHeap::GetFields(uint64_t handle)
    {
        Slot *s=Resolve(handle);
        if(!s||s->kind!=SlotKind::Managed)return nullptr;
        return s->fields;
    }

    // ═══════════ C2：容器键 ═══════════

    DevilKey DevilKey::FromValue(const AstValue &v)
    {
        DevilKey k;
        k.tag=v.type;
        switch(v.type)
        {
            case TokenType::Bool:   k.scalar.u64=v.data.b?1u:0u; break;
            case TokenType::Int:    k.scalar.i64=v.data.i;   break;
            case TokenType::UInt:   k.scalar.u64=v.data.u;   break;
            case TokenType::Int64:  k.scalar.i64=v.data.i64; break;
            case TokenType::UInt64: k.scalar.u64=v.data.u64; break;
            case TokenType::Float:  k.scalar.d=v.data.f;     break;   // B7：提升 double 使两者各自哈希/相等稳定；但 tag 参与判等，Float 与 Double 键互不相等（跨类型键需显式转换）
            case TokenType::Double: k.scalar.d=v.data.d;     break;
            case TokenType::String: k.s=v.s;                 break;
            default: break;   // 首版不支持的键类型（编译期已拒绝）→ Void 键
        }
        return k;
    }

    size_t DevilKey::Hash() const
    {
        size_t h=std::hash<int>()(static_cast<int>(tag));
        if(tag==TokenType::String)
            h=h*31+std::hash<std::string>()(s);
        else if(tag==TokenType::Float||tag==TokenType::Double)
        {
            double d=scalar.d;
            if(d==0.0)d=0.0;   // 归一 -0.0，与 operator== 的数值相等一致
            h=h*31+std::hash<double>()(d);
        }
        else
            h=h*31+std::hash<uint64_t>()(scalar.u64);
        return h;
    }

    bool DevilKey::operator==(const DevilKey &o) const
    {
        if(tag!=o.tag)return false;
        if(tag==TokenType::String)return s==o.s;
        if(tag==TokenType::Float||tag==TokenType::Double)return scalar.d==o.scalar.d;
        return scalar.u64==o.scalar.u64;
    }

    // ═══════════ C2：array<T> 存储 ═══════════

    ArrayData::~ArrayData(){Destroy(true);}

    void ArrayData::ReleaseElem(const AstValue &v)
    {
        if(heap && v.data.u64!=0 && (v.type==TokenType::Struct || v.IsContainer()))
            heap->Release(v.data.u64);
    }

    bool ArrayData::Reserve(size_t n)
    {
        if(n<=capacity)return true;
        if(!alloc)return false;
        AstValue *nd=static_cast<AstValue *>(alloc->Alloc(sizeof(AstValue)*n));
        if(!nd)return false;
        for(size_t i=0;i<count;++i)new(&nd[i])AstValue(std::move(data[i]));   // 仅迁移已构造元素
        if(data)
        {
            for(size_t i=0;i<count;++i)data[i].~AstValue();
            alloc->Free(data);
        }
        data=nd;
        capacity=n;   // [count,capacity) 为未构造原始存储
        return true;
    }

    bool ArrayData::Grow(size_t need)
    {
        if(need<=capacity)return true;
        size_t nc=capacity?capacity:4;
        while(nc<need)nc*=2;
        return Reserve(nc);
    }

    bool ArrayData::Push(AstValue v)
    {
        if(!Grow(count+1)){ReleaseElem(v);return false;}   // 失败亦释放已取得的入参句柄引用
        new(&data[count])AstValue(std::move(v));   // 转移入参句柄引用
        ++count;
        return true;
    }

    bool ArrayData::Pop(AstValue &out)
    {
        if(count==0)return false;
        out=std::move(data[count-1]);   // 转移末尾元素所有权（含句柄 ref），不 Release
        data[count-1].~AstValue();
        --count;
        return true;
    }

    bool ArrayData::Insert(size_t i,AstValue v)
    {
        if(i>count){ReleaseElem(v);return false;}
        if(!Grow(count+1)){ReleaseElem(v);return false;}
        if(i==count)
            new(&data[count])AstValue(std::move(v));
        else
        {
            new(&data[count])AstValue(std::move(data[count-1]));   // 末元素移入新原始槽
            for(size_t j=count-1;j>i;--j)data[j]=std::move(data[j-1]);
            data[i]=std::move(v);
        }
        ++count;
        return true;
    }

    bool ArrayData::Remove(size_t i)
    {
        if(i>=count)return false;
        const AstValue victim=data[i];   // B4：先拷出待删句柄（不 retain），存储定形后再释放
        for(size_t j=i;j+1<count;++j)data[j]=std::move(data[j+1]);
        data[count-1].~AstValue();
        --count;
        // B4：若 victim 恰持本容器最后一个外部引用（宿主自引用场景），释放会销毁 this 并
        // 归还 data 缓冲——必须放在所有存储改写之后，且此后不得再触碰任何成员（防 UAF）。
        ReleaseElem(victim);
        return true;
    }

    bool ArrayData::Set(size_t i,AstValue v)
    {
        if(i>=count)return false;
        const AstValue old=data[i];      // B4：先覆盖旧槽，再 Release 旧句柄
        data[i]=std::move(v);            // 转移新句柄引用
        ReleaseElem(old);                // 同上：释放可能销毁 this，置于末尾且之后不触碰成员
        return true;
    }

    const AstValue *ArrayData::Get(size_t i) const
    {
        return (i<count)?&data[i]:nullptr;
    }

    bool ArrayData::Resize(size_t n)   // A7：扩容 OOM 时返回 false（旧实现静默失败）
    {
        if(n<count)
        {
            // B4：两段式——先把被截断元素全部移出并析构槽位、收敛 count，再统一释放句柄；
            // 任一释放都可能因自引用最后一个外部引用而销毁 this，存储必须先定形。
            std::vector<AstValue> victims;
            victims.reserve(count-n);
            for(size_t i=n;i<count;++i){victims.push_back(data[i]);data[i].~AstValue();}
            count=n;
            for(const AstValue &v:victims)ReleaseElem(v);
        }
        else if(n>count)
        {
            if(!Grow(n))return false;
            for(size_t i=count;i<n;++i)new(&data[i])AstValue();   // 零初始化 Void
            count=n;
        }
        return true;
    }

    void ArrayData::Clear()
    {
        std::vector<AstValue> victims;   // B4：同 Resize，先清空存储再统一释放
        victims.reserve(count);
        for(size_t i=0;i<count;++i){victims.push_back(data[i]);data[i].~AstValue();}
        count=0;
        for(const AstValue &v:victims)ReleaseElem(v);
    }

    void ArrayData::Destroy(bool release_handles)
    {
        if(data)
        {
            for(size_t i=0;i<count;++i)
            {
                if(release_handles)ReleaseElem(data[i]);
                data[i].~AstValue();
            }
            if(alloc)alloc->Free(data);
            data=nullptr;
        }
        count=0;
        capacity=0;
    }

    // ═══════════ C2/F2：map<K,V>/set<T> 哈希 + 插入序链存储 ═══════════

    HashData::~HashData(){Destroy(true);}

    void HashData::ReleaseValue(const AstValue &v)
    {
        if(heap && v.data.u64!=0 && (v.type==TokenType::Struct || v.IsContainer()))
            heap->Release(v.data.u64);
    }

    HashData::Entry *HashData::Slot(size_t i)
    {
        if(!pages||i>=size||i>=page_count*PageEntries)return nullptr;   // 含 NIL 防御
        return pages[i>>PageShift]+(i&(PageEntries-1));
    }

    const HashData::Entry *HashData::Slot(size_t i) const
    {
        if(!pages||i>=size||i>=page_count*PageEntries)return nullptr;
        return pages[i>>PageShift]+(i&(PageEntries-1));
    }

    const HashData::Entry *HashData::EntryAt(size_t i) const{return Slot(i);}

    const HashData::Entry *HashData::NextEntry(const Entry *e) const{return e?Slot(e->order_next):nullptr;}

    int64_t HashData::FirstCursor() const
    {
        const Entry *e=(order_head==NIL)?nullptr:Slot(order_head);
        if(!e||!e->live)return -1;
        return (static_cast<int64_t>(static_cast<uint64_t>(e->gen)<<32))|static_cast<int64_t>(static_cast<uint32_t>(order_head));
    }

    int64_t HashData::NextCursor(int64_t c) const
    {
        if(c<0)return -1;
        const size_t i=static_cast<uint32_t>(static_cast<uint64_t>(c));
        const uint32_t g=static_cast<uint32_t>(static_cast<uint64_t>(c)>>32);
        const Entry *e=Slot(i);
        if(!e||!e->live||e->gen!=g)return -1;   // B5：代际失配=槽已回收复用，游标失效
        const size_t n=e->order_next;
        if(n==NIL)return -1;
        const Entry *ne=Slot(n);
        if(!ne||!ne->live)return -1;
        return (static_cast<int64_t>(static_cast<uint64_t>(ne->gen)<<32))|static_cast<int64_t>(static_cast<uint32_t>(n));
    }

    bool HashData::AddPage()
    {
        if(!alloc)return false;
        void *pm=alloc->Alloc(sizeof(Entry)*PageEntries);
        if(!pm)return false;
        Entry *pe=new(pm)Entry[PageEntries];   // 全部默认构造（live=false，链字段=NIL）
        void *pp=alloc->Alloc(sizeof(Entry*)*(page_count+1));
        if(!pp)
        {
            for(size_t i=0;i<PageEntries;++i)pe[i].~Entry();
            alloc->Free(pm);
            return false;
        }
        Entry **np=static_cast<Entry **>(pp);
        for(size_t i=0;i<page_count;++i)np[i]=pages[i];
        np[page_count]=pe;
        if(pages)alloc->Free(pages);
        pages=np;
        ++page_count;
        return true;
    }

    bool HashData::Acquire(size_t &idx)
    {
        if(free_head!=NIL)
        {
            Entry *e=Slot(free_head);
            if(!e)return false;                 // 内部损坏防御
            idx=free_head;
            free_head=e->free_next;             // 槽位已由 Unlink 复位
            return true;
        }
        if(size>=page_count*PageEntries&&!AddPage())return false;
        idx=size++;                             // 新页槽已构造且为初值
        return true;
    }

    size_t HashData::Lookup(const DevilKey &k) const
    {
        if(bucket_cap==0)return NIL;
        const size_t h=k.Hash();
        size_t j=buckets[h&(bucket_cap-1)];
        // D10：桶链合法长度不超过存活条目数；以 count+1 为遍历上限，
        // 一旦链成环/超长即截断返回未命中，防止损坏状态导致死循环。
        size_t guard=count+1;
        while(j!=0&&guard!=0)
        {
            --guard;
            const Entry *e=Slot(j-1);
            if(!e)return NIL;                   // 内部损坏防御
            if(e->live&&e->hash==h&&e->key==k)return j-1;
            j=e->hash_next;
        }
        return NIL;
    }

    bool HashData::RebuildBuckets(size_t newcap)
    {
        if(!alloc)return false;
        size_t nc=8;
        while(nc<newcap)nc*=2;
        void *bm=alloc->Alloc(sizeof(size_t)*nc);
        if(!bm)return false;
        size_t *nb=static_cast<size_t *>(bm);
        for(size_t i=0;i<nc;++i)nb[i]=0;
        // 条目永不搬移：沿插入序链重建桶索引，重哈希时顺带保持链内 hash_next 一致
        for(size_t i=order_head;i!=NIL;)
        {
            Entry *e=Slot(i);
            if(!e)break;                        // 内部损坏防御
            const size_t nxt=e->order_next;
            const size_t b=e->hash&(nc-1);
            e->hash_next=nb[b];
            nb[b]=i+1;
            i=nxt;
        }
        if(buckets)alloc->Free(buckets);
        buckets=nb;
        bucket_cap=nc;
        return true;
    }

    bool HashData::Set(const DevilKey &k,AstValue v)
    {
        const size_t h=k.Hash();
        const size_t old=Lookup(k);
        if(old!=NIL)
        {
            Entry *e=Slot(old);
            const AstValue previous=e->value;   // B4：覆盖路径先移旧、写新，最后释放旧句柄
            e->value=std::move(v);    // 转移新值引用；插入序位置保持不变
            ReleaseValue(previous);   // 自引用末外部引用场景下释放可能销毁 this，置于末尾
            return false;             // 非新增
        }
        if(bucket_cap==0){if(!RebuildBuckets(8)){ReleaseValue(v);return false;}}       // 失败释放入参值引用
        else if((count+1)*10>=bucket_cap*7){if(!RebuildBuckets(bucket_cap*2)){ReleaseValue(v);return false;}}
        size_t at;
        if(!Acquire(at)){ReleaseValue(v);return false;}
        Entry *e=Slot(at);
        if(!e){ReleaseValue(v);return false;}   // 防御
        e->key=k;
        e->value=std::move(v);
        e->hash=h;
        e->live=true;
        ++e->gen;   // B5：启用即升代际，使指向本槽旧状态的游标全部失效
        e->free_next=NIL;
        const size_t b=h&(bucket_cap-1);
        e->hash_next=buckets[b];
        buckets[b]=at+1;
        e->order_prev=order_tail;
        e->order_next=NIL;
        if(order_tail!=NIL){Entry *t=Slot(order_tail);if(t)t->order_next=at;}else order_head=at;
        order_tail=at;
        ++count;
        return true;
    }

    bool HashData::Add(const DevilKey &k)
    {
        return Set(k,AstValue{});   // set 值恒 Void；已存在返回 false（去重）
    }

    bool HashData::Has(const DevilKey &k) const
    {
        return Lookup(k)!=NIL;
    }

    bool HashData::Get(const DevilKey &k,AstValue &out) const
    {
        const Entry *e=Slot(Lookup(k));
        if(!e)return false;
        out=e->value;   // 借用拷贝（句柄不 retain，由调用方 PushVal 维护）
        return true;
    }

    void HashData::Unlink(Entry *e,size_t idx,AstValue &victim)
    {
        // 摘桶链（头插链，可能命中桶头，否则沿链找前驱）
        // B1：前驱判据必须是"节点->hash_next==idx+1"（指向目标），而非"节点==目标"。
        // 旧写法令循环停在目标自身，前驱指针从未改写，死槽残留链中，
        // 后续 Lookup 走到该槽即断链，桶内其后的键全部漏检。
        // D10：链上成环时以 count+1 上限截断，防死循环。
        const size_t b=e->hash&(bucket_cap-1);
        if(buckets[b]==idx+1)buckets[b]=e->hash_next;
        else
        {
            size_t j=buckets[b];
            size_t guard=count+1;
            while(j!=0&&guard!=0)
            {
                --guard;
                Entry *p=Slot(j-1);
                if(!p)break;
                if(p->hash_next==idx+1){p->hash_next=e->hash_next;break;}
                j=p->hash_next;
            }
        }
        // 摘插入序链
        if(e->order_prev!=NIL){Entry *p=Slot(e->order_prev);if(p)p->order_next=e->order_next;}else order_head=e->order_next;
        if(e->order_next!=NIL){Entry *n=Slot(e->order_next);if(n)n->order_prev=e->order_prev;}else order_tail=e->order_prev;
        // 复位并入空闲链。B4：值句柄移出交调用方——释放可能销毁容器自身（自引用末外部
        // 句柄场景），必须等 Unlink 内部与调用方簿记（count-- 等）全部完成后统一释放。
        victim=e->value;
        e->key=DevilKey{};
        e->value=AstValue{};
        e->hash=0;
        e->hash_next=NIL;
        e->order_prev=NIL;
        e->order_next=NIL;
        e->live=false;
        e->free_next=free_head;
        free_head=idx;
    }

    bool HashData::Remove(const DevilKey &k)
    {
        const size_t idx=Lookup(k);
        if(idx==NIL)return false;
        Entry *e=Slot(idx);
        if(!e)return false;   // 防御
        AstValue victim;
        Unlink(e,idx,victim);
        --count;
        ReleaseValue(victim);   // B4：存储簿记定形后再释放
        return true;
    }

    void HashData::Clear()
    {
        std::vector<AstValue> victims;   // B4：先移出全部值句柄、存储定形，再统一释放
        size_t i=order_head;
        while(i!=NIL)
        {
            Entry *e=Slot(i);
            if(!e)break;
            const size_t nxt=e->order_next;
            victims.push_back(e->value);
            e->key=DevilKey{};
            e->value=AstValue{};
            e->hash=0;
            e->hash_next=NIL;
            e->order_prev=NIL;
            e->order_next=NIL;
            e->live=false;
            e->free_next=free_head;
            free_head=i;
            i=nxt;
        }
        order_head=NIL;
        order_tail=NIL;
        count=0;
        for(size_t b=0;b<bucket_cap;++b)buckets[b]=0;
        for(const AstValue &v:victims)ReleaseValue(v);
    }

    void HashData::Destroy(bool release_handles)
    {
        if(pages)
        {
            for(size_t p=0;p<page_count;++p)
            {
                Entry *pe=pages[p];
                if(!pe)continue;
                // 末段之后未使用的槽位也已构造（AddPage 整页构造），逐元素析构
                for(size_t e=0;e<PageEntries;++e)
                {
                    if(release_handles && pe[e].live)ReleaseValue(pe[e].value);
                    pe[e].~Entry();
                }
                if(alloc)alloc->Free(pe);
            }
            if(alloc)alloc->Free(pages);
            pages=nullptr;
        }
        if(buckets)
        {
            if(alloc)alloc->Free(buckets);
            buckets=nullptr;
        }
        page_count=0;
        bucket_cap=0;
        size=0;
        count=0;
        free_head=NIL;
        order_head=NIL;
        order_tail=NIL;
    }

    // ═══════════ C2：统一堆容器分配/访问/恢复 ═══════════

    uint64_t StructHeap::AllocArray(int32_t type_id)
    {
        const uint32_t idx=AcquireSlot();
        if(idx==UINT32_MAX)return 0;
        Slot &s=slots[idx];
        s.type_id=static_cast<uint32_t>(type_id);
        s.kind=SlotKind::Array;
        s.field_count=0;
        s.native_deleter=nullptr;
        void *mem=Allocator()->Alloc(sizeof(ArrayData));
        if(!mem){s.container=nullptr;FreeSlot(idx);return 0;}
        ArrayData *ad=new(mem)ArrayData();
        ad->Init(Allocator(),this);
        s.container=ad;
        return (static_cast<uint64_t>(s.generation)<<32)|static_cast<uint64_t>(idx);
    }

    uint64_t StructHeap::AllocMap(int32_t type_id)
    {
        const uint32_t idx=AcquireSlot();
        if(idx==UINT32_MAX)return 0;
        Slot &s=slots[idx];
        s.type_id=static_cast<uint32_t>(type_id);
        s.kind=SlotKind::Map;
        s.field_count=0;
        s.native_deleter=nullptr;
        void *mem=Allocator()->Alloc(sizeof(HashData));
        if(!mem){s.container=nullptr;FreeSlot(idx);return 0;}
        HashData *hd=new(mem)HashData();
        hd->Init(Allocator(),this,true);
        s.container=hd;
        return (static_cast<uint64_t>(s.generation)<<32)|static_cast<uint64_t>(idx);
    }

    uint64_t StructHeap::AllocSet(int32_t type_id)
    {
        const uint32_t idx=AcquireSlot();
        if(idx==UINT32_MAX)return 0;
        Slot &s=slots[idx];
        s.type_id=static_cast<uint32_t>(type_id);
        s.kind=SlotKind::Set;
        s.field_count=0;
        s.native_deleter=nullptr;
        void *mem=Allocator()->Alloc(sizeof(HashData));
        if(!mem){s.container=nullptr;FreeSlot(idx);return 0;}
        HashData *hd=new(mem)HashData();
        hd->Init(Allocator(),this,false);
        s.container=hd;
        return (static_cast<uint64_t>(s.generation)<<32)|static_cast<uint64_t>(idx);
    }

    ArrayData *StructHeap::GetArray(uint64_t handle)
    {
        Slot *s=Resolve(handle);
        if(!s||s->kind!=SlotKind::Array)return nullptr;
        return static_cast<ArrayData *>(s->container);
    }

    HashData *StructHeap::GetMap(uint64_t handle)
    {
        Slot *s=Resolve(handle);
        if(!s||s->kind!=SlotKind::Map)return nullptr;
        return static_cast<HashData *>(s->container);
    }

    HashData *StructHeap::GetSet(uint64_t handle)
    {
        Slot *s=Resolve(handle);
        if(!s||s->kind!=SlotKind::Set)return nullptr;
        return static_cast<HashData *>(s->container);
    }

    bool StructHeap::RestoreArray(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,size_t count,const AstValue *elems)
    {
        if(generation==0)return false;
        if(refcount==0)return false;   // B6
        if(index>=kMaxRestoreSlot)return false;   // D2
        if(live_count>=cap_slots)return false;
        if(index>=slots.size())slots.resize(static_cast<size_t>(index)+1);
        Slot &s=slots[index];
        if(s.live)return false;
        void *mem=Allocator()->Alloc(sizeof(ArrayData));
        if(!mem)return false;
        ArrayData *ad=new(mem)ArrayData();
        ad->Init(Allocator(),this);
        if(count>0)
        {
            if(!ad->Reserve(count))
            {
                ad->Destroy(false);
                Allocator()->Free(mem);
                return false;
            }
            for(size_t i=0;i<count;++i)new(&ad->data[i])AstValue(elems?elems[i]:AstValue{});   // 句柄按整数拷贝，不 retain
            ad->count=count;
        }
        s.type_id=type_id;s.kind=SlotKind::Array;s.generation=generation;s.refcount=refcount;
        s.field_count=0;s.mark=0;s.native_deleter=nullptr;s.container=ad;s.live=true;
        ++live_count;
        return true;
    }

    bool StructHeap::RestoreMap(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,size_t n,const DevilKey *keys,const AstValue *vals)
    {
        if(generation==0)return false;
        if(refcount==0)return false;   // B6
        if(index>=kMaxRestoreSlot)return false;   // D2
        if(live_count>=cap_slots)return false;
        if(index>=slots.size())slots.resize(static_cast<size_t>(index)+1);
        Slot &s=slots[index];
        if(s.live)return false;
        void *mem=Allocator()->Alloc(sizeof(HashData));
        if(!mem)return false;
        HashData *hd=new(mem)HashData();
        hd->Init(Allocator(),this,true);
        for(size_t i=0;i<n;++i)
        {
            if(!hd->Set(keys[i],vals?vals[i]:AstValue{}))   // 转移整数句柄，不 retain
            {
                // B6：OOM 半途不再返回 true。已插入条目持的是未 retain 的整数句柄，
                // 必须用 Destroy(false)（不释放句柄），与 RestoreArray 失败路径一致
                hd->Destroy(false);
                Allocator()->Free(mem);
                return false;
            }
        }
        s.type_id=type_id;s.kind=SlotKind::Map;s.generation=generation;s.refcount=refcount;
        s.field_count=0;s.mark=0;s.native_deleter=nullptr;s.container=hd;s.live=true;
        ++live_count;
        return true;
    }

    bool StructHeap::RestoreSet(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,size_t n,const DevilKey *keys)
    {
        if(generation==0)return false;
        if(refcount==0)return false;   // B6
        if(index>=kMaxRestoreSlot)return false;   // D2
        if(live_count>=cap_slots)return false;
        if(index>=slots.size())slots.resize(static_cast<size_t>(index)+1);
        Slot &s=slots[index];
        if(s.live)return false;
        void *mem=Allocator()->Alloc(sizeof(HashData));
        if(!mem)return false;
        HashData *hd=new(mem)HashData();
        hd->Init(Allocator(),this,false);
        for(size_t i=0;i<n;++i)
        {
            if(!hd->Add(keys[i]))
            {
                hd->Destroy(false);   // B6：同 RestoreMap，半途失败返回 false
                Allocator()->Free(mem);
                return false;
            }
        }
        s.type_id=type_id;s.kind=SlotKind::Set;s.generation=generation;s.refcount=refcount;
        s.field_count=0;s.mark=0;s.native_deleter=nullptr;s.container=hd;s.live=true;
        ++live_count;
        return true;
    }
}