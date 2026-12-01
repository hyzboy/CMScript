#include <hgl/devil/DevilStruct.h>

#include <cstdlib>   // malloc/free（CMScript STL-native）
#include <new>       // placement new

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
            else
            {
                if(s.native_ptr&&s.native_deleter)s.native_deleter(s.native_ptr);
                s.native_ptr=nullptr;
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
                // 先递归释放嵌套 struct 句柄引用（string 由 ~AstValue 释放）。
                // 此时本槽 refcount 已为 0 且仍 live，嵌套回指本槽的 Release 会被 refcount==0 守卫挡住，无双重释放。
                for(int32_t f=0;f<s.field_count;++f)
                {
                    const AstValue &fv=s.fields[f];
                    if(fv.type==TokenType::Struct)
                    {
                        const uint64_t h=fv.ToStructHandle();
                        if(h!=0)Release(h);
                    }
                }
                for(int32_t f=0;f<s.field_count;++f)s.fields[f].~AstValue();
                Allocator()->Free(s.fields);
                s.fields=nullptr;
            }
        }
        else
        {
            if(s.native_ptr&&s.native_deleter)s.native_deleter(s.native_ptr);
            s.native_ptr=nullptr;
        }
        s.live=false;
        s.refcount=0;
        s.field_count=0;
        s.native_deleter=nullptr;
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
}