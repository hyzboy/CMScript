#include <hgl/devil/DevilStruct.h>

#include <cstdlib>   // malloc/free（CMScript STL-native）
#include <new>       // placement new
#include <functional>   // std::hash（DevilKey）
#include <utility>      // std::move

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
            case TokenType::Float:  k.scalar.d=v.data.f;     break;   // 提升 double 统一哈希/相等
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
        ReleaseElem(data[i]);
        for(size_t j=i;j+1<count;++j)data[j]=std::move(data[j+1]);
        data[count-1].~AstValue();
        --count;
        return true;
    }

    bool ArrayData::Set(size_t i,AstValue v)
    {
        if(i>=count)return false;
        ReleaseElem(data[i]);        // Release 旧句柄
        data[i]=std::move(v);        // 转移新句柄引用
        return true;
    }

    const AstValue *ArrayData::Get(size_t i) const
    {
        return (i<count)?&data[i]:nullptr;
    }

    void ArrayData::Resize(size_t n)
    {
        if(n<count)
        {
            for(size_t i=n;i<count;++i){ReleaseElem(data[i]);data[i].~AstValue();}
            count=n;
        }
        else if(n>count)
        {
            if(!Grow(n))return;
            for(size_t i=count;i<n;++i)new(&data[i])AstValue();   // 零初始化 Void
            count=n;
        }
    }

    void ArrayData::Clear()
    {
        for(size_t i=0;i<count;++i){ReleaseElem(data[i]);data[i].~AstValue();}
        count=0;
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

    // ═══════════ C2：map<K,V>/set<T> 开放寻址存储 ═══════════

    HashData::~HashData(){Destroy(true);}

    void HashData::ReleaseValue(const AstValue &v)
    {
        if(heap && v.data.u64!=0 && (v.type==TokenType::Struct || v.IsContainer()))
            heap->Release(v.data.u64);
    }

    bool HashData::FindSlot(const DevilKey &k,size_t &idx) const
    {
        if(capacity==0)return false;
        const size_t mask=capacity-1;
        size_t i=k.Hash()&mask;
        for(size_t n=0;n<capacity;++n)
        {
            const Bucket &b=buckets[i];
            if(b.state==0)return false;
            if(b.state==1 && b.key==k){idx=i;return true;}
            i=(i+1)&mask;
        }
        return false;
    }

    bool HashData::Rehash(size_t newcap)
    {
        if(!alloc)return false;
        size_t nc=8;
        while(nc<newcap)nc*=2;
        Bucket *nb=static_cast<Bucket *>(alloc->Alloc(sizeof(Bucket)*nc));
        if(!nb)return false;
        for(size_t i=0;i<nc;++i)new(&nb[i])Bucket();
        const size_t mask=nc-1;
        for(size_t i=0;i<capacity;++i)
        {
            Bucket &ob=buckets[i];
            if(ob.state!=1)continue;
            size_t j=ob.key.Hash()&mask;
            while(nb[j].state==1)j=(j+1)&mask;
            nb[j].key=std::move(ob.key);
            nb[j].value=std::move(ob.value);   // 转移句柄引用，不 Retain/Release
            nb[j].state=1;
        }
        if(buckets)
        {
            for(size_t i=0;i<capacity;++i)buckets[i].~Bucket();   // 已移空，不 Release
            alloc->Free(buckets);
        }
        buckets=nb;
        capacity=nc;
        used=count;   // 墓碑清零
        return true;
    }

    bool HashData::Set(const DevilKey &k,AstValue v)
    {
        if(capacity==0){if(!Rehash(8)){ReleaseValue(v);return false;}}          // 失败释放入参值引用
        if((used+1)*10>=capacity*7){if(!Rehash(capacity*2)){ReleaseValue(v);return false;}}
        const size_t mask=capacity-1;
        size_t i=k.Hash()&mask;
        size_t tomb=SIZE_MAX;
        for(size_t n=0;n<capacity;++n)
        {
            Bucket &b=buckets[i];
            if(b.state==1 && b.key==k)
            {
                ReleaseValue(b.value);     // 覆盖：Release 旧值句柄
                b.value=std::move(v);      // 转移新值引用
                return false;              // 非新增
            }
            if(b.state==2 && tomb==SIZE_MAX)tomb=i;
            if(b.state==0)
            {
                const size_t pos=(tomb!=SIZE_MAX)?tomb:i;
                Bucket &pb=buckets[pos];
                const bool was_empty=(pb.state==0);
                pb.key=k;
                pb.value=std::move(v);
                pb.state=1;
                if(was_empty)++used;
                ++count;
                return true;
            }
            i=(i+1)&mask;
        }
        if(tomb!=SIZE_MAX)
        {
            Bucket &pb=buckets[tomb];
            pb.key=k;pb.value=std::move(v);pb.state=1;++count;
            return true;
        }
        ReleaseValue(v);   // 探测满且无墓碑（防御）：释放入参值引用
        return false;
    }

    bool HashData::Add(const DevilKey &k)
    {
        return Set(k,AstValue{});   // set 值恒 Void；已存在返回 false（去重）
    }

    bool HashData::Has(const DevilKey &k) const
    {
        size_t idx;
        return FindSlot(k,idx);
    }

    bool HashData::Get(const DevilKey &k,AstValue &out) const
    {
        size_t idx;
        if(!FindSlot(k,idx))return false;
        out=buckets[idx].value;   // 借用拷贝（句柄不 retain，由调用方 PushVal 维护）
        return true;
    }

    bool HashData::Remove(const DevilKey &k)
    {
        size_t idx;
        if(!FindSlot(k,idx))return false;
        Bucket &b=buckets[idx];
        ReleaseValue(b.value);
        b.key=DevilKey{};
        b.value=AstValue{};
        b.state=2;   // 墓碑（used 不变）
        --count;
        return true;
    }

    void HashData::Clear()
    {
        for(size_t i=0;i<capacity;++i)
        {
            Bucket &b=buckets[i];
            if(b.state==1)ReleaseValue(b.value);
            b.key=DevilKey{};
            b.value=AstValue{};
            b.state=0;
        }
        count=0;
        used=0;
    }

    void HashData::Destroy(bool release_handles)
    {
        if(buckets)
        {
            for(size_t i=0;i<capacity;++i)
            {
                if(release_handles && buckets[i].state==1)ReleaseValue(buckets[i].value);
                buckets[i].~Bucket();
            }
            if(alloc)alloc->Free(buckets);
            buckets=nullptr;
        }
        capacity=0;
        count=0;
        used=0;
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
        if(live_count>=cap_slots)return false;
        if(index>=slots.size())slots.resize(static_cast<size_t>(index)+1);
        Slot &s=slots[index];
        if(s.live)return false;
        void *mem=Allocator()->Alloc(sizeof(HashData));
        if(!mem)return false;
        HashData *hd=new(mem)HashData();
        hd->Init(Allocator(),this,true);
        for(size_t i=0;i<n;++i)hd->Set(keys[i],vals?vals[i]:AstValue{});   // 转移整数句柄，不 retain
        s.type_id=type_id;s.kind=SlotKind::Map;s.generation=generation;s.refcount=refcount;
        s.field_count=0;s.mark=0;s.native_deleter=nullptr;s.container=hd;s.live=true;
        ++live_count;
        return true;
    }

    bool StructHeap::RestoreSet(uint32_t index,uint32_t generation,uint32_t type_id,uint32_t refcount,size_t n,const DevilKey *keys)
    {
        if(generation==0)return false;
        if(live_count>=cap_slots)return false;
        if(index>=slots.size())slots.resize(static_cast<size_t>(index)+1);
        Slot &s=slots[index];
        if(s.live)return false;
        void *mem=Allocator()->Alloc(sizeof(HashData));
        if(!mem)return false;
        HashData *hd=new(mem)HashData();
        hd->Init(Allocator(),this,false);
        for(size_t i=0;i<n;++i)hd->Add(keys[i]);
        s.type_id=type_id;s.kind=SlotKind::Set;s.generation=generation;s.refcount=refcount;
        s.field_count=0;s.mark=0;s.native_deleter=nullptr;s.container=hd;s.live=true;
        ++live_count;
        return true;
    }
}