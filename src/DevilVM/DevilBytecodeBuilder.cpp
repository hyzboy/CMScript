#include "DevilBytecodeBuilder.h"
#include "DevilNumber.h"
#include "DevilFastPath.h"
#include <hgl/devil/DevilModule.h>

namespace hgl::devil
{
    namespace
    {
        // C3：整数族（下标/长度/resize 实参检查）。
        bool IsIntegerType(TypeRef t)
        {
            switch(t.kind)
            {
                case TokenType::Int:    case TokenType::UInt:
                case TokenType::Int8:   case TokenType::UInt8:
                case TokenType::Int16:  case TokenType::UInt16:
                case TokenType::Int64:  case TokenType::UInt64:
                    return true;
                default: return false;
            }
        }
        bool IsNumericType(TypeRef t)
        {
            return IsIntegerType(t)||t.kind==TokenType::Float||t.kind==TokenType::Double;
        }
        bool IsUnknownType(TypeRef t){return t.kind==TokenType::Void;}
        // C3：编译期类型相容——未知→跳过（不误报）；数值/bool 族允许隐式转换；其余须精确相等。
        bool TypesCompatible(TypeRef expect,TypeRef actual)
        {
            if(IsUnknownType(expect)||IsUnknownType(actual)) return true;
            if(expect==actual) return true;
            if(IsNumericType(expect)&&IsNumericType(actual)) return true;
            const bool eb=expect.kind==TokenType::Bool,ab=actual.kind==TokenType::Bool;
            if((eb&&IsNumericType(actual))||(ab&&IsNumericType(expect))) return true;
            return false;
        }
        // C3：声明/赋值/return 的相容判定。复合类型（容器/结构）只按大类比较，
        // 避免跨包 container_id/struct_id 本地化差异造成误报；标量走 TypesCompatible。
        bool TypesAssignable(TypeRef want,TypeRef got)
        {
            if(IsUnknownType(want)||IsUnknownType(got)) return true;
            const bool wc=want.IsContainer()||want.IsStruct();
            const bool gc=got.IsContainer()||got.IsStruct();
            if(wc!=gc) return false;
            if(wc) return want.kind==got.kind;
            return TypesCompatible(want,got);
        }
        // C4：容器入元素数值收窄——实参与声明元素同为数值族且不同型时需要自动 Cast。
        bool NeedsNumericNarrow(TypeRef want,TypeRef got)
        {
            return IsNumericType(want)&&IsNumericType(got)&&!(want==got);
        }
        // C5：表达式树中是否引用了指定名字的标识符（含成员/字段基名与赋值名）。
        bool ExprRefsIdent(const Expr *e,const std::string &name)
        {
            if(!e) return false;
            if(const auto *id=dynamic_cast<const IdentifierExpr*>(e)) return id->GetName()==name;
            if(const auto *u=dynamic_cast<const UnaryExpr*>(e)) return ExprRefsIdent(u->GetExpr(),name);
            if(const auto *b=dynamic_cast<const BinaryExpr*>(e)) return ExprRefsIdent(b->GetLeft(),name)||ExprRefsIdent(b->GetRight(),name);
            if(const auto *a=dynamic_cast<const AssignExpr*>(e)) return a->GetName()==name||ExprRefsIdent(a->GetValue(),name);
            if(const auto *c=dynamic_cast<const CastExpr*>(e)) return ExprRefsIdent(c->GetValue(),name);
            if(const auto *cl=dynamic_cast<const CallExpr*>(e))
            {
                for(const auto &x:cl->GetArgs()) if(ExprRefsIdent(x.get(),name)) return true;
                return false;
            }
            if(const auto *m=dynamic_cast<const MemberExpr*>(e)) return m->GetBase()==name;
            if(const auto *fa=dynamic_cast<const FieldAssignExpr*>(e)) return fa->GetBase()==name||ExprRefsIdent(fa->GetValue(),name);
            if(const auto *si=dynamic_cast<const StructInitExpr*>(e))
            {
                for(const auto &x:si->GetArgs()) if(ExprRefsIdent(x.get(),name)) return true;
                return false;
            }
            if(const auto *ci=dynamic_cast<const ContainerInitExpr*>(e))
            {
                for(const auto &x:ci->GetArgs()) if(ExprRefsIdent(x.get(),name)) return true;
                return false;
            }
            if(const auto *bi=dynamic_cast<const BraceInitExpr*>(e))
            {
                for(const auto &p:bi->GetElems()) if(ExprRefsIdent(p.a.get(),name)||ExprRefsIdent(p.b.get(),name)) return true;
                return false;
            }
            if(const auto *ix=dynamic_cast<const IndexExpr*>(e)) return ExprRefsIdent(ix->GetBase(),name)||ExprRefsIdent(ix->GetIndex(),name);
            if(const auto *ia=dynamic_cast<const IndexAssignExpr*>(e)) return ExprRefsIdent(ia->GetBase(),name)||ExprRefsIdent(ia->GetIndex(),name)||ExprRefsIdent(ia->GetValue(),name);
            return false; // Literal/EnumValue 等叶子无子引用
        }
        TypeRef PromoteNumeric(TypeRef a,TypeRef b)
        {
            if(a.kind==TokenType::Double||b.kind==TokenType::Double) return TypeRef(TokenType::Double);
            if(a.kind==TokenType::Float||b.kind==TokenType::Float) return TypeRef(TokenType::Float);
            if(IsIntegerType(a)||IsIntegerType(b)) return TypeRef(TokenType::Int);
            return TypeRef();
        }

        void PeepholeFused(BytecodeFunction &func)
        {
            auto &code=func.code;
            if(code.size()<4)
                return;

            auto fuse_local_const=[&](size_t i,OpCode fused)
            {
                const Instruction &a=code[i];
                const Instruction &b=code[i+1];
                const Instruction &d=code[i+3];
                if(a.op==OpCode::LoadLocal && b.op==OpCode::PushConst
                    && d.op==OpCode::StoreLocal && a.a==d.a)
                {
                    code[i]=Instruction{fused,a.a,b.a,0};
                    code[i+1].op=OpCode::Nop;
                    code[i+2].op=OpCode::Nop;
                    code[i+3].op=OpCode::Nop;
                    return true;
                }
                return false;
            };

            auto fuse_local_cmp=[&](size_t i,OpCode fused)
            {
                const Instruction &a=code[i];
                const Instruction &b=code[i+1];
                const Instruction &d=code[i+3];
                if(a.op==OpCode::LoadLocal && b.op==OpCode::PushConst
                    && d.op==OpCode::JumpIfFalse)
                {
                    code[i]=Instruction{fused,a.a,b.a,d.a};
                    code[i+1].op=OpCode::Nop;
                    code[i+2].op=OpCode::Nop;
                    code[i+3].op=OpCode::Nop;
                    return true;
                }
                return false;
            };

            auto fuse_local_local=[&](size_t i,OpCode fused)
            {
                const Instruction &a=code[i];
                const Instruction &b=code[i+1];
                const Instruction &d=code[i+3];
                if(a.op==OpCode::LoadLocal && b.op==OpCode::LoadLocal
                    && d.op==OpCode::StoreLocal && a.a==d.a)
                {
                    code[i]=Instruction{fused,a.a,b.a,0};
                    code[i+1].op=OpCode::Nop;
                    code[i+2].op=OpCode::Nop;
                    code[i+3].op=OpCode::Nop;
                    return true;
                }
                return false;
            };

            auto fuse_local_cmp_local=[&](size_t i,OpCode fused)
            {
                const Instruction &a=code[i];
                const Instruction &b=code[i+1];
                const Instruction &d=code[i+3];
                if(a.op==OpCode::LoadLocal && b.op==OpCode::LoadLocal
                    && d.op==OpCode::JumpIfFalse)
                {
                    code[i]=Instruction{fused,a.a,b.a,d.a};
                    code[i+1].op=OpCode::Nop;
                    code[i+2].op=OpCode::Nop;
                    code[i+3].op=OpCode::Nop;
                    return true;
                }
                return false;
            };

            for(size_t i=0;i+3<code.size();++i)
            {
                const Instruction &a=code[i];
                const Instruction &b=code[i+1];
                const Instruction &c=code[i+2];
                const Instruction &d=code[i+3];

                if(c.op==OpCode::Add && fuse_local_const(i,OpCode::AddLocalConst)) continue;
                if(c.op==OpCode::Sub && fuse_local_const(i,OpCode::SubLocalConst)) continue;
                if(c.op==OpCode::Mul && fuse_local_const(i,OpCode::MulLocalConst)) continue;
                if(c.op==OpCode::Div && fuse_local_const(i,OpCode::DivLocalConst)) continue;
                if(c.op==OpCode::Mod && fuse_local_const(i,OpCode::ModLocalConst)) continue;
                if(c.op==OpCode::BitAnd && fuse_local_const(i,OpCode::BitAndLocalConst)) continue;
                if(c.op==OpCode::BitOr && fuse_local_const(i,OpCode::BitOrLocalConst)) continue;
                if(c.op==OpCode::BitXor && fuse_local_const(i,OpCode::BitXorLocalConst)) continue;
                if(c.op==OpCode::Shl && fuse_local_const(i,OpCode::ShlLocalConst)) continue;
                if(c.op==OpCode::Shr && fuse_local_const(i,OpCode::ShrLocalConst)) continue;

                if(c.op==OpCode::Add && fuse_local_local(i,OpCode::AddLocalLocal)) continue;
                if(c.op==OpCode::Sub && fuse_local_local(i,OpCode::SubLocalLocal)) continue;
                if(c.op==OpCode::Mul && fuse_local_local(i,OpCode::MulLocalLocal)) continue;
                if(c.op==OpCode::Div && fuse_local_local(i,OpCode::DivLocalLocal)) continue;
                if(c.op==OpCode::Mod && fuse_local_local(i,OpCode::ModLocalLocal)) continue;
                if(c.op==OpCode::BitAnd && fuse_local_local(i,OpCode::BitAndLocalLocal)) continue;
                if(c.op==OpCode::BitOr && fuse_local_local(i,OpCode::BitOrLocalLocal)) continue;
                if(c.op==OpCode::BitXor && fuse_local_local(i,OpCode::BitXorLocalLocal)) continue;
                if(c.op==OpCode::Shl && fuse_local_local(i,OpCode::ShlLocalLocal)) continue;
                if(c.op==OpCode::Shr && fuse_local_local(i,OpCode::ShrLocalLocal)) continue;

                if(c.op==OpCode::Lt && fuse_local_cmp(i,OpCode::JumpIfLocalGeConst)) continue;
                if(c.op==OpCode::Le && fuse_local_cmp(i,OpCode::JumpIfLocalGtConst)) continue;
                if(c.op==OpCode::Gt && fuse_local_cmp(i,OpCode::JumpIfLocalLeConst)) continue;
                if(c.op==OpCode::Ge && fuse_local_cmp(i,OpCode::JumpIfLocalLtConst)) continue;
                if(c.op==OpCode::Eq && fuse_local_cmp(i,OpCode::JumpIfLocalNeConst)) continue;
                if(c.op==OpCode::Ne && fuse_local_cmp(i,OpCode::JumpIfLocalEqConst)) continue;

                if(c.op==OpCode::Lt && fuse_local_cmp_local(i,OpCode::JumpIfLocalGeLocal)) continue;
                if(c.op==OpCode::Le && fuse_local_cmp_local(i,OpCode::JumpIfLocalGtLocal)) continue;
                if(c.op==OpCode::Gt && fuse_local_cmp_local(i,OpCode::JumpIfLocalLeLocal)) continue;
                if(c.op==OpCode::Ge && fuse_local_cmp_local(i,OpCode::JumpIfLocalLtLocal)) continue;
                if(c.op==OpCode::Eq && fuse_local_cmp_local(i,OpCode::JumpIfLocalNeLocal)) continue;
                if(c.op==OpCode::Ne && fuse_local_cmp_local(i,OpCode::JumpIfLocalEqLocal)) continue;
            }
        }
    }

    int32_t BytecodeBuilder::AddLocal(const std::string &name)
    {
        const auto it=locals.find(name);
        if(it!=locals.end())
            return it->second;

        const int32_t index=static_cast<int32_t>(locals.size());
        locals.emplace(name,index);
        return index;
    }

    int32_t BytecodeBuilder::GetLocal(const std::string &name) const
    {
        const auto it=locals.find(name);
        if(it==locals.end())
            return -1;
        return it->second;
    }

    int32_t BytecodeBuilder::AddLocal(const std::string &name,TypeRef type)
    {
        const int32_t index=AddLocal(name);
        local_types[name]=type;
        return index;
    }

    int32_t BytecodeBuilder::MapStructId(int32_t local_id) const
    {
        if(struct_remap && local_id>=0 && static_cast<size_t>(local_id)<struct_remap->size())
            return (*struct_remap)[static_cast<size_t>(local_id)];
        return local_id;
    }

    int32_t BytecodeBuilder::MapContainerId(int32_t local_id) const
    {
        if(container_remap && local_id>=0 && static_cast<size_t>(local_id)<container_remap->size())
            return (*container_remap)[static_cast<size_t>(local_id)];
        return local_id;
    }

    TypeRef BytecodeBuilder::ToLocalType(TypeRef t) const
    {
        if(t.IsStruct() && struct_remap)
            for(size_t i=0;i<struct_remap->size();++i)
                if((*struct_remap)[i]==t.struct_id){t.struct_id=static_cast<int32_t>(i);break;}
        if(t.IsContainer() && container_remap)
            for(size_t i=0;i<container_remap->size();++i)
                if((*container_remap)[i]==t.container_id){t.container_id=static_cast<int32_t>(i);break;}
        return t;
    }

    // C1：keys()/SetKeys 的结果数组类型在构建期才 intern，晚于编译器 0b 阶段冻结的 remap 表。
    // 此处沿用 0b 的结构去重语义（kind|enc(elem)|enc(key)|enc(value)，子类型先正向映射为全局）：
    // 命中既有全局项则复用，否则追加到全局表尾部；remap 表同步扩容（中间空洞以 -1 填充）。返回全局 id。
    int32_t BytecodeBuilder::EnsureContainerRemap(int32_t local_id)
    {
        if(local_id<0)return -1;
        if(container_remap&&static_cast<size_t>(local_id)<container_remap->size())
            return (*container_remap)[static_cast<size_t>(local_id)];
        if(!host_module||!bytecode_module||!container_remap)return local_id;   // 旧引擎路径无 remap，直传
        const ContainerTypeDef *d=host_module->GetScriptContainer(local_id);
        if(!d)return -1;
        ContainerTypeDef def=*d;
        auto rt=[&](TypeRef &t)->bool
        {
            if(t.IsStruct()&&struct_remap&&t.struct_id>=0
               &&static_cast<size_t>(t.struct_id)<struct_remap->size())
                t.struct_id=(*struct_remap)[static_cast<size_t>(t.struct_id)];
            if(t.IsContainer()&&t.container_id>=0)
            {
                const int32_t g=EnsureContainerRemap(t.container_id);   // 嵌套容器先补
                if(g<0)return false;
                t.container_id=g;
            }
            return true;
        };
        if(!rt(def.elem)||!rt(def.key)||!rt(def.value))return -1;
        auto enc=[](const TypeRef &t)
        {return std::to_string(static_cast<int>(t.kind))+":"+std::to_string(t.struct_id)+":"+std::to_string(t.container_id);};
        const std::string key=std::to_string(static_cast<int>(def.kind))+"|"+enc(def.elem)+"|"+enc(def.key)+"|"+enc(def.value);
        auto &bc=bytecode_module->GetContainerTypes();
        auto extend=[&](int32_t gid)
        {
            for(size_t j=container_remap->size();j<static_cast<size_t>(local_id);++j)container_remap->push_back(-1);
            container_remap->push_back(gid);
            return gid;
        };
        for(size_t i=0;i<bc.size();++i)
        {
            const ContainerTypeDef &c=bc[i];
            if(std::to_string(static_cast<int>(c.kind))+"|"+enc(c.elem)+"|"+enc(c.key)+"|"+enc(c.value)==key)
                return extend(static_cast<int32_t>(i));
        }
        bc.push_back(def);
        return extend(static_cast<int32_t>(bc.size())-1);
    }

    // C2：跨包类型引用（globals[].type 里的 container_id）属全局 id 空间，而本模块局部 id 空间独立编号，
    // 数值可撞车（ToLocalType 逆映射未命中会误命中同编号的局部类型）。此处保证全局容器类型在本模块
    // 局部表中存在对应项：先逆查 remap；未命中则把全局 def 克隆进宿主模块表（子类型为原语/字符串直传，
    // 嵌套容器递归本地化，跨包 struct 无映射时报明确错误）。返回局部 id。
    int32_t BytecodeBuilder::LocalizeContainer(int32_t global_id)
    {
        if(global_id<0||!bytecode_module||!host_module||!container_remap)return -1;
        for(size_t i=0;i<container_remap->size();++i)
            if((*container_remap)[i]==global_id)return static_cast<int32_t>(i);
        const ContainerTypeDef *gd=bytecode_module->GetContainerTypeById(global_id);
        if(!gd){error="unknown global container type id";return -1;}
        ContainerTypeDef def=*gd;
        auto back=[&](TypeRef &t)->bool
        {
            if(t.IsStruct()&&t.struct_id>=0)
            {
                bool found=false;
                if(struct_remap)
                    for(size_t i=0;i<struct_remap->size();++i)
                        if((*struct_remap)[i]==t.struct_id){t.struct_id=static_cast<int32_t>(i);found=true;break;}
                if(!found){error="cross-package struct container element unsupported";return false;}
            }
            if(t.IsContainer()&&t.container_id>=0)
            {
                const int32_t l=LocalizeContainer(t.container_id);
                if(l<0)return false;
                t.container_id=l;
            }
            return true;
        };
        if(!back(def.elem)||!back(def.key)||!back(def.value))return -1;
        const int32_t lid=host_module->InternContainer(def.kind,def.elem,def.key,def.value);
        if(lid<0){error="failed to intern localized container type";return -1;}
        EnsureContainerRemap(lid);   // 新建局部项时补映射；既有项应已指向 global_id
        return lid;
    }

    // C2：跨包 TypeRef 本地化统一入口。
    TypeRef BytecodeBuilder::LocalizeType(TypeRef t)
    {
        if(t.IsContainer()&&t.container_id>=0)
        {
            const int32_t l=LocalizeContainer(t.container_id);
            if(l>=0)t.container_id=l;
            return t;
        }
        return ToLocalType(t);
    }

    // F3：范围 for 的循环变量声明。局部是函数作用域的，同名变量复用既有槽位（新类型仅在旧类型未知时采纳），
    // 类型冲突则报错；形参槽位不允许被循环变量覆盖。
    bool BytecodeBuilder::DeclareLoopVar(const std::string &name,TypeRef type,int32_t &out_local)
    {
        const int32_t ex=GetLocal(name);
        if(ex<0)
        {
            out_local=AddLocal(name,type);
            return true;
        }
        if(ex<param_local_count){error="foreach variable shadows parameter: "+name;return false;}
        const auto it=local_types.find(name);
        const TypeRef old=(it!=local_types.end())?it->second:TypeRef();
        if(!IsUnknownType(old)&&!IsUnknownType(type)&&!(old==type))
        {
            error="foreach variable type conflict: "+name;
            return false;
        }
        if(IsUnknownType(old))local_types[name]=type;
        out_local=ex;
        return true;
    }

    bool BytecodeBuilder::LookupContainerBase(const std::string &base,const std::string &pkg,
                                              OpCode &load_op,int32_t &load_arg,TypeRef &ct)
    {
        const int32_t local=GetLocal(base);
        if(local>=0)
        {
            load_op=OpCode::LoadLocal; load_arg=local;
            const auto it=local_types.find(base);
            if(it==local_types.end()){error="container base has no type: "+base;return false;}
            ct=it->second;
        }
        else if(qualify_calls && bytecode_module)
        {
            std::string gpkg=pkg;
            if(gpkg.empty()&&host_module) gpkg=host_module->GetPackageName();
            const int32_t g=ResolveGlobal(gpkg,base);
            if(g<0){error="unknown container base: "+base;return false;}
            load_op=OpCode::LoadGlobal; load_arg=g;
            ct=LocalizeType(bytecode_module->GetGlobals()[static_cast<size_t>(g)].type);
        }
        else
        {
            error="unknown container base: "+base;
            return false;
        }
        if(!ct.IsContainer()){error="method/index on non-container: "+base;return false;}
        if(!host_module||!host_module->GetScriptContainer(ct.container_id))
        {error="unknown container type for base: "+base;return false;}
        return true;
    }

    TypeRef BytecodeBuilder::InferType(const Expr *expr)
    {
        const TypeRef unknown;
        if(!expr) return unknown;
        if(auto l=dynamic_cast<const LiteralExpr *>(expr)) return TypeRef(l->GetValue().type);
        if(auto ev=dynamic_cast<const EnumValueExpr *>(expr)) return TypeRef(ev->GetValue().type);
        if(auto id=dynamic_cast<const IdentifierExpr *>(expr))
        {
            const auto it=local_types.find(id->GetName());
            if(it!=local_types.end()) return it->second;
            if(qualify_calls && bytecode_module)
            {
                std::string gpkg=id->GetPackage();
                if(gpkg.empty()&&host_module) gpkg=host_module->GetPackageName();
                const int32_t g=ResolveGlobal(gpkg,id->GetName());
                if(g>=0) return LocalizeType(bytecode_module->GetGlobals()[static_cast<size_t>(g)].type);
            }
            return unknown;
        }
        if(auto c=dynamic_cast<const CastExpr *>(expr)) return c->GetTargetType();
        if(auto ci=dynamic_cast<const ContainerInitExpr *>(expr)) return ci->GetContainerType();
        if(auto si=dynamic_cast<const StructInitExpr *>(expr)) return TypeRef(TokenType::Struct,si->GetStructId());
        if(auto a=dynamic_cast<const AssignExpr *>(expr)) return InferType(a->GetValue());
        if(auto fa=dynamic_cast<const FieldAssignExpr *>(expr)) return InferType(fa->GetValue());
        if(auto u=dynamic_cast<const UnaryExpr *>(expr))
        {
            if(u->GetOp()==TokenType::Not) return TypeRef(TokenType::Bool);
            return InferType(u->GetExpr());
        }
        if(auto b=dynamic_cast<const BinaryExpr *>(expr))
        {
            switch(b->GetOp())
            {
                case TokenType::Equal: case TokenType::NotEqual:
                case TokenType::LessThan: case TokenType::LessThanOrEqual:
                case TokenType::GreaterThan: case TokenType::GreaterThanOrEqual:
                    return TypeRef(TokenType::Bool);
                case TokenType::And: case TokenType::Or:
                    // C7：短路结果值为尾表达式实值（bool 或 rhs 原值），静态不可判定 → 未知，跳过检查。
                    return unknown;
                case TokenType::Plus:
                {
                    const TypeRef lt=InferType(b->GetLeft()),rt=InferType(b->GetRight());
                    if(lt.kind==TokenType::String||rt.kind==TokenType::String) return TypeRef(TokenType::String);
                    return PromoteNumeric(lt,rt);
                }
                default:
                    return PromoteNumeric(InferType(b->GetLeft()),InferType(b->GetRight()));
            }
        }
        auto elem_of=[&](TypeRef ct)->TypeRef
        {
            if(!ct.IsContainer()||!host_module) return unknown;
            const ContainerTypeDef *d=host_module->GetScriptContainer(ct.container_id);
            if(!d) return unknown;
            if(d->kind==ContainerKind::Array) return d->elem;
            if(d->kind==ContainerKind::Map) return d->value;
            return unknown;
        };
        if(auto ix=dynamic_cast<const IndexExpr *>(expr)) return elem_of(InferType(ix->GetBase()));
        if(auto ia=dynamic_cast<const IndexAssignExpr *>(expr)) return elem_of(InferType(ia->GetBase()));
        if(auto call=dynamic_cast<const CallExpr *>(expr))
        {
            const std::string &nm=call->GetName();
            const auto dot=nm.find('.');
            if(dot==std::string::npos)
            {
                if(host_module)
                {
                    const auto &fs=host_module->GetScriptFuncs();
                    auto fi=fs.find(nm);
                    if(fi!=fs.end()) return fi->second->return_type;
                    const auto *nd=host_module->FindNativeDecl(nm);
                    if(nd) return nd->return_type;
                }
                return unknown;
            }
            const std::string base=nm.substr(0,dot),method=nm.substr(dot+1);
            TypeRef bt;
            const auto it=local_types.find(base);
            if(it!=local_types.end()) bt=it->second;
            else if(qualify_calls&&bytecode_module)
            {
                const int32_t g=ResolveGlobal(host_module?host_module->GetPackageName():"",base);
                if(g>=0) bt=LocalizeType(bytecode_module->GetGlobals()[static_cast<size_t>(g)].type);
            }
            if(!bt.IsContainer()||!host_module) return unknown;
            const ContainerTypeDef *d=host_module->GetScriptContainer(bt.container_id);
            if(!d) return unknown;
            if(method=="length") return TypeRef(TokenType::Int);
            if(method=="clear") return unknown;
            if(method=="keys")
            {
                const TypeRef et=(d->kind==ContainerKind::Map)?d->key:d->elem;
                return TypeRef::MakeArray(host_module->InternContainer(ContainerKind::Array,et));
            }
            if(d->kind==ContainerKind::Array)
            {
                if(method=="push") return TypeRef(TokenType::Int);
                if(method=="pop") return d->elem;
                if(method=="insert"||method=="remove"||method=="resize") return TypeRef(TokenType::Bool);
            }
            else if(d->kind==ContainerKind::Map)
            {
                if(method=="set"||method=="get") return d->value;
                if(method=="has"||method=="remove") return TypeRef(TokenType::Bool);
            }
            else
            {
                if(method=="add"||method=="has"||method=="remove") return TypeRef(TokenType::Bool);
            }
            return unknown;
        }
        return unknown;
    }

    bool BytecodeBuilder::BuildContainerMethod(BytecodeFunction &func,OpCode load_op,int32_t load_arg,
                                               TypeRef ct,const ContainerTypeDef &def,const std::string &method,
                                               const std::vector<std::unique_ptr<Expr>> &args)
    {
        const ContainerKind kind=def.kind;
        const size_t n=args.size();
        auto need=[&](size_t k)->bool
        {
            if(n!=k){error="container method '"+method+"' expects "+std::to_string(k)+" argument(s)";return false;}
            return true;
        };
        auto argtype=[&](size_t i)->TypeRef{return InferType(args[i].get());};
        auto check_int=[&](size_t i)->bool
        {
            const TypeRef t=argtype(i);
            if(!IsUnknownType(t)&&!IsIntegerType(t)){error="container index/size must be an integer";return false;}
            return true;
        };
        auto check_key=[&](size_t i)->bool
        {
            const TypeRef kt=(kind==ContainerKind::Map)?def.key:def.elem;
            if(!TypesCompatible(kt,argtype(i))){error="container key/element type mismatch";return false;}
            return true;
        };
        auto check_val=[&](size_t i)->bool
        {
            const TypeRef vt=(kind==ContainerKind::Map)?def.value:def.elem;
            if(!TypesCompatible(vt,argtype(i))){error="container value/element type mismatch";return false;}
            return true;
        };
        auto build_arg=[&](size_t i)->bool{return BuildExpr(func,args[i].get());};
        // C4：实参已压栈后，按声明类型发射数值收窄 Cast（bool→bool 不转换，保持原值）。
        auto cast_num=[&](TypeRef want,size_t i)
        {
            if(NeedsNumericNarrow(want,argtype(i)))
                Emit(func,OpCode::Cast,static_cast<int32_t>(want.kind));
        };

        // 无参方法：length / clear / keys / array.pop
        if(method=="length"||method=="clear"||method=="keys"||(kind==ContainerKind::Array&&method=="pop"))
        {
            if(!need(0)) return false;
            Emit(func,load_op,load_arg);
            if(method=="length")
                Emit(func,kind==ContainerKind::Array?OpCode::ArrayLen:kind==ContainerKind::Map?OpCode::MapLen:OpCode::SetLen);
            else if(method=="clear")
                Emit(func,kind==ContainerKind::Array?OpCode::ArrayClear:kind==ContainerKind::Map?OpCode::MapClear:OpCode::SetClear);
            else if(method=="pop")
                Emit(func,OpCode::ArrayPop);
            else
            {
                if(kind==ContainerKind::Array){error="array has no keys() method";return false;}
                const TypeRef et=(kind==ContainerKind::Map)?def.key:def.elem;
                const int32_t acid=EnsureContainerRemap(host_module->InternContainer(ContainerKind::Array,et));
                Emit(func,kind==ContainerKind::Map?OpCode::MapKeys:OpCode::SetKeys,acid);
            }
            return true;
        }

        if(kind==ContainerKind::Array)
        {
            if(method=="push")
            {
                if(!need(1)||!check_val(0)) return false;
                Emit(func,load_op,load_arg);
                if(!build_arg(0)) return false;
                cast_num(def.elem,0);   // C4
                Emit(func,OpCode::ArrayPush);
                return true;
            }
            if(method=="remove"||method=="resize")
            {
                if(!need(1)||!check_int(0)) return false;
                Emit(func,load_op,load_arg);
                if(!build_arg(0)) return false;
                Emit(func,method=="remove"?OpCode::ArrayRemove:OpCode::ArrayResize);
                return true;
            }
            if(method=="insert")
            {
                if(!need(2)||!check_int(0)||!check_val(1)) return false;
                Emit(func,load_op,load_arg);
                if(!build_arg(0)) return false;
                if(!build_arg(1)) return false;
                cast_num(def.elem,1);   // C4
                Emit(func,OpCode::ArrayInsert);
                return true;
            }
            error="unknown array method '"+method+"'";
            return false;
        }
        if(kind==ContainerKind::Map)
        {
            if(method=="set")
            {
                if(!need(2)||!check_key(0)||!check_val(1)) return false;
                Emit(func,load_op,load_arg);
                if(!build_arg(0)) return false;
                if(!build_arg(1)) return false;
                cast_num(def.value,1);   // C4：仅值侧收窄，键侧保持原值（哈希一致性）
                Emit(func,OpCode::MapSet);
                return true;
            }
            if(method=="get")
            {
                if(n==1)
                {
                    if(!check_key(0)) return false;
                    Emit(func,load_op,load_arg);
                    if(!build_arg(0)) return false;
                    Emit(func,OpCode::MapGet);
                    return true;
                }
                if(n==2)
                {
                    if(!check_key(0)||!check_val(1)) return false;
                    Emit(func,load_op,load_arg);
                    if(!build_arg(0)) return false;
                    if(!build_arg(1)) return false;
                    cast_num(def.value,1);   // C4：默认值按 V 收窄
                    Emit(func,OpCode::MapGetDefault);
                    return true;
                }
                error="map get() expects 1 or 2 arguments";
                return false;
            }
            if(method=="has"||method=="remove")
            {
                if(!need(1)||!check_key(0)) return false;
                Emit(func,load_op,load_arg);
                if(!build_arg(0)) return false;
                Emit(func,method=="has"?OpCode::MapHas:OpCode::MapRemove);
                return true;
            }
            error="unknown map method '"+method+"'";
            return false;
        }
        // set
        if(method=="add"||method=="has"||method=="remove")
        {
            if(!need(1)||!check_key(0)) return false;
            Emit(func,load_op,load_arg);
            if(!build_arg(0)) return false;
            if(method=="add") cast_num(def.elem,0);   // C4：仅入集时收窄
            Emit(func,method=="add"?OpCode::SetAdd:method=="has"?OpCode::SetHas:OpCode::SetRemove);
            return true;
        }
        error="unknown set method '"+method+"'";
        return false;
    }

    bool BytecodeBuilder::LookupMemberBase(const std::string &base,const std::string &member,const std::string &pkg,
                                           OpCode &load_op,int32_t &load_arg,int32_t &sid,int32_t &fidx)
    {
        TypeRef bt;
        const int32_t local=GetLocal(base);
        if(local>=0)
        {
            load_op=OpCode::LoadLocal; load_arg=local;
            const auto it=local_types.find(base);
            if(it==local_types.end()){error="member base has no type: "+base;return false;}
            bt=it->second;
            if(!bt.IsStruct()){error="member access on non-struct: "+base;return false;}
            sid=MapStructId(bt.struct_id);   // 局部类型携带局部 struct_id
        }
        else if(qualify_calls && bytecode_module)
        {
            std::string gpkg=pkg;
            if(gpkg.empty() && host_module) gpkg=host_module->GetPackageName();
            const int32_t g=ResolveGlobal(gpkg,base);
            if(g<0){error="unknown member base: "+base;return false;}
            load_op=OpCode::LoadGlobal; load_arg=g;
            bt=bytecode_module->GetGlobals()[static_cast<size_t>(g)].type;
            if(!bt.IsStruct()){error="member access on non-struct: "+base;return false;}
            sid=bt.struct_id;   // 全局类型已在收集期重映射为全局 struct_id
        }
        else
        {
            error="unknown member base: "+base;
            return false;
        }

        const StructDef *sd=bytecode_module?bytecode_module->GetStructById(sid):nullptr;
        if(!sd){error="unknown struct type for member: "+base;return false;}
        fidx=-1;
        for(size_t i=0;i<sd->fields.size();++i)
            if(sd->fields[i].name==member){fidx=static_cast<int32_t>(i);break;}
        if(fidx<0){error="unknown field '"+member+"' on struct "+base;return false;}
        return true;
    }

    int32_t BytecodeBuilder::ResolveGlobal(const std::string &pkg,const std::string &name) const
    {
        if(!bytecode_module)
            return -1;
        const std::string qn=pkg+"::"+name;
        const auto &globals=bytecode_module->GetGlobals();
        for(size_t i=0;i<globals.size();++i)
            if(globals[i].qualified_name==qn)
                return static_cast<int32_t>(i);
        return -1;
    }

    int32_t BytecodeBuilder::AddConst(BytecodeFunction &func,AstValue value)
    {
        func.constants.push_back(std::move(value));
        return static_cast<int32_t>(func.constants.size()-1);
    }

    size_t BytecodeBuilder::Emit(BytecodeFunction &func,OpCode op,int32_t a,int32_t b,int32_t c)
    {
        func.code.push_back(Instruction{op,a,b,c});
        return func.code.size()-1;
    }

    bool BytecodeBuilder::BuildExpr(BytecodeFunction &func,const Expr *expr)
    {
        if(!expr)
        {
            error="bytecode build missing expr";
            return false;
        }

        if(const auto *lit=dynamic_cast<const LiteralExpr *>(expr))
        {
            const int32_t idx=AddConst(func,lit->GetValue());
            Emit(func,OpCode::PushConst,idx);
            return true;
        }

        if(const auto *enum_value=dynamic_cast<const EnumValueExpr *>(expr))
        {
            const int32_t idx=AddConst(func,enum_value->GetValue());
            Emit(func,OpCode::PushConst,idx);
            return true;
        }

        if(const auto *ident=dynamic_cast<const IdentifierExpr *>(expr))
        {
            const int32_t local=GetLocal(ident->GetName());
            if(local>=0)
            {
                Emit(func,OpCode::LoadLocal,local);
                return true;
            }
            // 阶段9：非局部 → 本包/限定包全局（仅编译器产物路径；旧低层路径保持裸名诊断）。
            if(qualify_calls && bytecode_module)
            {
                std::string gpkg=ident->GetPackage();
                if(gpkg.empty() && host_module) gpkg=host_module->GetPackageName();
                const int32_t g=ResolveGlobal(gpkg,ident->GetName());
                if(g>=0)
                {
                    Emit(func,OpCode::LoadGlobal,g);
                    return true;
                }
                error="unknown local or global: "+ident->GetName();
                return false;
            }
            error="unknown local: "+ident->GetName();
            return false;
        }

        if(const auto *unary=dynamic_cast<const UnaryExpr *>(expr))
        {
            if(!BuildExpr(func,unary->GetExpr()))
                return false;

            switch(unary->GetOp())
            {
                case TokenType::Minus: Emit(func,OpCode::Neg); return true;
                case TokenType::Not: Emit(func,OpCode::Not); return true;
                case TokenType::BitNot: Emit(func,OpCode::BitNot); return true;
                case TokenType::Plus: return true;
                default: break;
            }

            error="bytecode build unsupported unary op";
            return false;
        }

        if(const auto *binary=dynamic_cast<const BinaryExpr *>(expr))
        {
            if(binary->GetOp()==TokenType::And)
            {
                if(!BuildExpr(func,binary->GetLeft()))
                    return false;
                const size_t jmp_false=Emit(func,OpCode::JumpIfFalse,-1);
                if(!BuildExpr(func,binary->GetRight()))
                    return false;
                const size_t jmp_end=Emit(func,OpCode::Jump,-1);

                const size_t false_pos=func.code.size();
                func.code[jmp_false].a=static_cast<int32_t>(false_pos);
                const int32_t false_idx=AddConst(func,AstValue::MakeBool(false));
                Emit(func,OpCode::PushConst,false_idx);

                const size_t end_pos=func.code.size();
                func.code[jmp_end].a=static_cast<int32_t>(end_pos);
                return true;
            }

            if(binary->GetOp()==TokenType::Or)
            {
                if(!BuildExpr(func,binary->GetLeft()))
                    return false;
                const size_t jmp_false=Emit(func,OpCode::JumpIfFalse,-1);
                const int32_t true_idx=AddConst(func,AstValue::MakeBool(true));
                Emit(func,OpCode::PushConst,true_idx);
                const size_t jmp_end=Emit(func,OpCode::Jump,-1);

                const size_t rhs_pos=func.code.size();
                func.code[jmp_false].a=static_cast<int32_t>(rhs_pos);
                if(!BuildExpr(func,binary->GetRight()))
                    return false;

                const size_t end_pos=func.code.size();
                func.code[jmp_end].a=static_cast<int32_t>(end_pos);
                return true;
            }

            if(!BuildExpr(func,binary->GetLeft()))
                return false;
            if(!BuildExpr(func,binary->GetRight()))
                return false;

            switch(binary->GetOp())
            {
                case TokenType::Plus: Emit(func,OpCode::Add); return true;
                case TokenType::Minus: Emit(func,OpCode::Sub); return true;
                case TokenType::Star: Emit(func,OpCode::Mul); return true;
                case TokenType::Slash: Emit(func,OpCode::Div); return true;
                case TokenType::Percent: Emit(func,OpCode::Mod); return true;
                case TokenType::Equal: Emit(func,OpCode::Eq); return true;
                case TokenType::NotEqual: Emit(func,OpCode::Ne); return true;
                case TokenType::LessThan: Emit(func,OpCode::Lt); return true;
                case TokenType::LessThanOrEqual: Emit(func,OpCode::Le); return true;
                case TokenType::GreaterThan: Emit(func,OpCode::Gt); return true;
                case TokenType::GreaterThanOrEqual: Emit(func,OpCode::Ge); return true;
                case TokenType::BitOr: Emit(func,OpCode::BitOr); return true;
                case TokenType::BitXor: Emit(func,OpCode::BitXor); return true;
                case TokenType::Amp: Emit(func,OpCode::BitAnd); return true;
                case TokenType::BitShiftLeft: Emit(func,OpCode::Shl); return true;
                case TokenType::BitShiftRight:
                case TokenType::BitShiftRightArith:
                    Emit(func,OpCode::Shr);
                    return true;
                default: break;
            }

            error="bytecode build unsupported binary op";
            return false;
        }

        if(const auto *assign=dynamic_cast<const AssignExpr *>(expr))
        {
            const int32_t local=GetLocal(assign->GetName());
            if(local>=0)
            {
                // C3：与 AssignStmt 同标准的局部赋值检查。
                const auto lt=local_types.find(assign->GetName());
                if(lt!=local_types.end()
                    &&!TypesAssignable(lt->second,InferType(assign->GetValue())))
                {
                    error="assignment type mismatch: "+assign->GetName();
                    return false;
                }
                if(!BuildExpr(func,assign->GetValue()))
                    return false;
                Emit(func,OpCode::StoreLocal,local);
                Emit(func,OpCode::LoadLocal,local);
                return true;
            }
            // 阶段9：赋值目标为裸名 → 仅本包全局；StoreGlobal 后 LoadGlobal 保留表达式值语义。
            if(qualify_calls && bytecode_module)
            {
                const std::string gpkg=host_module?host_module->GetPackageName():"";
                const int32_t g=ResolveGlobal(gpkg,assign->GetName());
                if(g>=0)
                {
                    // C3：全局赋值类型检查（同 AssignStmt）。
                    const TypeRef gt=LocalizeType(bytecode_module->GetGlobals()[static_cast<size_t>(g)].type);
                    if(!TypesAssignable(gt,InferType(assign->GetValue())))
                    {
                        error="assignment type mismatch: "+assign->GetName();
                        return false;
                    }
                    if(!BuildExpr(func,assign->GetValue()))
                        return false;
                    Emit(func,OpCode::StoreGlobal,g);
                    Emit(func,OpCode::LoadGlobal,g);
                    return true;
                }
                error="unknown local or global: "+assign->GetName();
                return false;
            }
            error="unknown local: "+assign->GetName();
            return false;
        }

        if(const auto *cast=dynamic_cast<const CastExpr *>(expr))
        {
            if(!BuildExpr(func,cast->GetValue()))
                return false;
            Emit(func,OpCode::Cast,static_cast<int32_t>(cast->GetTargetType().kind));
            return true;
        }

        if(const auto *call=dynamic_cast<const CallExpr *>(expr))
        {
            // C3：容器方法调用（base.method）脱糖为容器 opcode；须先压基址句柄再压实参。
            const std::string &cnm=call->GetName();
            const auto mdot=cnm.find('.');
            if(mdot!=std::string::npos)
            {
                const std::string base=cnm.substr(0,mdot);
                const std::string method=cnm.substr(mdot+1);
                OpCode load_op=OpCode::LoadLocal; int32_t load_arg=0; TypeRef ct;
                if(!LookupContainerBase(base,call->GetPackage(),load_op,load_arg,ct))
                    return false;
                const ContainerTypeDef *def=host_module->GetScriptContainer(ct.container_id);
                return BuildContainerMethod(func,load_op,load_arg,ct,*def,method,call->GetArgs());
            }
            const auto &args=call->GetArgs();
            for(const auto &arg:args)
            {
                if(!BuildExpr(func,arg.get()))
                    return false;
            }

            std::string call_name=call->GetName();
            if(qualify_calls)
            {
                std::string pkg=call->GetPackage();
                if(pkg.empty() && host_module)
                    pkg=host_module->GetPackageName();
                call_name=pkg+"::"+call->GetName();
            }

            const int32_t name_index=AddConst(func,AstValue::MakeString(call_name));
            const int32_t argc=static_cast<int32_t>(args.size());

            bool is_native=host_module && host_module->GetFuncMap(call->GetName());
            if(qualify_calls && host_module && !is_native)
                is_native=host_module->FindNativeDecl(call->GetName())!=nullptr;
            // 跨包 native：按全程序限定名集合判定（call_name 已为 pkg::name）。
            if(!is_native && native_names)
                is_native=native_names->count(call_name)!=0;

            if(is_native)
                Emit(func,OpCode::CallNative,name_index,argc);
            else
                Emit(func,OpCode::CallFunc,name_index,argc);

            return true;
        }

        if(const auto *mem=dynamic_cast<const MemberExpr *>(expr))
        {
            if(mem->IsEnum())
            {
                const int32_t idx=AddConst(func,mem->GetEnumValue());
                Emit(func,OpCode::PushConst,idx);
                return true;
            }
            OpCode load_op; int32_t load_arg,sid,fidx;
            if(!LookupMemberBase(mem->GetBase(),mem->GetMember(),mem->GetPackage(),load_op,load_arg,sid,fidx))
                return false;
            Emit(func,load_op,load_arg);
            Emit(func,OpCode::GetField,fidx,sid);
            return true;
        }

        if(const auto *fa=dynamic_cast<const FieldAssignExpr *>(expr))
        {
            OpCode load_op; int32_t load_arg,sid,fidx;
            if(!LookupMemberBase(fa->GetBase(),fa->GetMember(),"",load_op,load_arg,sid,fidx))
                return false;
            // 字段赋值须产出值（ExprStmt 随后 Pop）：值存临时量→写字段→再加载临时量。
            const int32_t tmp=AddLocal("$fassign_"+std::to_string(locals.size()));
            if(!BuildExpr(func,fa->GetValue()))
                return false;
            Emit(func,OpCode::StoreLocal,tmp);
            Emit(func,load_op,load_arg);
            Emit(func,OpCode::LoadLocal,tmp);
            Emit(func,OpCode::SetField,fidx,sid);
            Emit(func,OpCode::LoadLocal,tmp);
            return true;
        }

        if(const auto *si=dynamic_cast<const StructInitExpr *>(expr))
        {
            const int32_t sid=MapStructId(si->GetStructId());
            const StructDef *sd=bytecode_module?bytecode_module->GetStructById(sid):nullptr;
            if(!sd){error="unknown struct type: "+si->GetStructName();return false;}
            const auto &args=si->GetArgs();
            if(args.size()>sd->fields.size()){error="too many initializers for struct "+si->GetStructName();return false;}
            const int32_t tmp=AddLocal("$sinit_"+std::to_string(locals.size()));
            Emit(func,OpCode::NewStruct,sid);
            Emit(func,OpCode::StoreLocal,tmp);
            for(size_t i=0;i<args.size();++i)
            {
                Emit(func,OpCode::LoadLocal,tmp);
                if(!BuildExpr(func,args[i].get()))
                    return false;
                Emit(func,OpCode::SetField,static_cast<int32_t>(i),sid);
            }
            Emit(func,OpCode::LoadLocal,tmp);
            return true;
        }

        if(const auto *ci=dynamic_cast<const ContainerInitExpr *>(expr))
        {
            const TypeRef ct=ci->GetContainerType();
            const ContainerTypeDef *def=host_module?host_module->GetScriptContainer(ct.container_id):nullptr;
            if(!def){error="unknown container type in construction";return false;}
            const int32_t cid=MapContainerId(ct.container_id);
            const auto &args=ci->GetArgs();
            const int32_t tmp=AddLocal("$cinit_"+std::to_string(locals.size()));
            if(!ci->IsAggregate())
            {
                if(def->kind!=ContainerKind::Array){error="only array<T>(n) takes a size constructor";return false;}
                if(args.size()!=1){error="array<T>(n) expects exactly one size argument";return false;}
                const TypeRef nt=InferType(args[0].get());
                if(!IsUnknownType(nt)&&!IsIntegerType(nt)){error="array size must be an integer";return false;}
                Emit(func,OpCode::NewArray,cid);
                Emit(func,OpCode::StoreLocal,tmp);
                Emit(func,OpCode::LoadLocal,tmp);
                if(!BuildExpr(func,args[0].get())) return false;
                Emit(func,OpCode::ArrayResize);
                Emit(func,OpCode::Pop);   // 丢弃 resize 的 bool 结果，保留句柄
                Emit(func,OpCode::LoadLocal,tmp);
                return true;
            }
            if(def->kind==ContainerKind::Map)
            {
                // F1：args 为交错的 [k0,v0,k1,v1,…]（花括号配对在前端已摊平）。
                if((args.size()%2)!=0){error="map<K,V> initializer requires {key,value} pairs";return false;}
                Emit(func,OpCode::NewMap,cid);
                Emit(func,OpCode::StoreLocal,tmp);
                for(size_t i=0;i+1<args.size();i+=2)
                {
                    const TypeRef kt=InferType(args[i].get());
                    if(!IsUnknownType(kt)&&!TypesCompatible(def->key,kt)){error="map key type mismatch";return false;}
                    const TypeRef vt=InferType(args[i+1].get());
                    if(!IsUnknownType(vt)&&!TypesCompatible(def->value,vt)){error="map value type mismatch";return false;}
                    Emit(func,OpCode::LoadLocal,tmp);
                    if(!BuildExpr(func,args[i].get())) return false;
                    if(!BuildExpr(func,args[i+1].get())) return false;
                    if(NeedsNumericNarrow(def->value,vt))
                        Emit(func,OpCode::Cast,static_cast<int32_t>(def->value.kind));   // C4
                    Emit(func,OpCode::MapSet);
                    Emit(func,OpCode::Pop);   // 丢弃 set 返回的值，保留句柄
                }
                Emit(func,OpCode::LoadLocal,tmp);
                return true;
            }
            if(def->kind==ContainerKind::Set)
            {
                // F1：set<T>{a,b,c} → 逐项 SetAdd（重复项由运行时静默去重）。
                Emit(func,OpCode::NewSet,cid);
                Emit(func,OpCode::StoreLocal,tmp);
                for(size_t i=0;i<args.size();++i)
                {
                    const TypeRef et=InferType(args[i].get());
                    if(!IsUnknownType(et)&&!TypesCompatible(def->elem,et)){error="set element type mismatch";return false;}
                    Emit(func,OpCode::LoadLocal,tmp);
                    if(!BuildExpr(func,args[i].get())) return false;
                    if(NeedsNumericNarrow(def->elem,et))
                        Emit(func,OpCode::Cast,static_cast<int32_t>(def->elem.kind));   // C4
                    Emit(func,OpCode::SetAdd);
                    Emit(func,OpCode::Pop);   // 丢弃 add 的 bool 结果，保留句柄
                }
                Emit(func,OpCode::LoadLocal,tmp);
                return true;
            }
            Emit(func,OpCode::NewArray,cid);
            Emit(func,OpCode::StoreLocal,tmp);
            for(size_t i=0;i<args.size();++i)
            {
                const TypeRef et=InferType(args[i].get());
                if(!TypesCompatible(def->elem,et))
                {error="array element type mismatch";return false;}
                Emit(func,OpCode::LoadLocal,tmp);
                if(!BuildExpr(func,args[i].get())) return false;
                if(NeedsNumericNarrow(def->elem,et))
                    Emit(func,OpCode::Cast,static_cast<int32_t>(def->elem.kind));   // C4
                Emit(func,OpCode::ArrayPush);
                Emit(func,OpCode::Pop);   // 丢弃 push 的新长度
            }
            Emit(func,OpCode::LoadLocal,tmp);
            return true;
        }

        if(const auto *ix=dynamic_cast<const IndexExpr *>(expr))
        {
            const TypeRef bt=InferType(ix->GetBase());
            if(!bt.IsContainer()){error="index on non-container";return false;}
            const ContainerTypeDef *def=host_module?host_module->GetScriptContainer(bt.container_id):nullptr;
            if(!def){error="unknown container type for index";return false;}
            if(def->kind==ContainerKind::Set){error="set does not support indexing";return false;}
            if(!BuildExpr(func,ix->GetBase())) return false;
            if(def->kind==ContainerKind::Array)
            {
                const TypeRef it=InferType(ix->GetIndex());
                if(!IsUnknownType(it)&&!IsIntegerType(it)){error="array index must be an integer";return false;}
                if(!BuildExpr(func,ix->GetIndex())) return false;
                Emit(func,OpCode::ArrayGet);
            }
            else
            {
                if(!TypesCompatible(def->key,InferType(ix->GetIndex()))){error="map key type mismatch";return false;}
                if(!BuildExpr(func,ix->GetIndex())) return false;
                Emit(func,OpCode::MapGet);
            }
            return true;
        }

        if(const auto *ia=dynamic_cast<const IndexAssignExpr *>(expr))
        {
            const TypeRef bt=InferType(ia->GetBase());
            if(!bt.IsContainer()){error="index assignment on non-container";return false;}
            const ContainerTypeDef *def=host_module?host_module->GetScriptContainer(bt.container_id):nullptr;
            if(!def){error="unknown container type for index assignment";return false;}
            if(def->kind==ContainerKind::Set){error="set does not support indexing";return false;}
            const TypeRef it=InferType(ia->GetIndex());
            const TypeRef vt=InferType(ia->GetValue());
            if(def->kind==ContainerKind::Array)
            {
                if(!IsUnknownType(it)&&!IsIntegerType(it)){error="array index must be an integer";return false;}
                if(!TypesCompatible(def->elem,vt)){error="array element type mismatch";return false;}
            }
            else
            {
                if(!TypesCompatible(def->key,it)){error="map key type mismatch";return false;}
                if(!TypesCompatible(def->value,vt)){error="map value type mismatch";return false;}
            }
            if(!BuildExpr(func,ia->GetBase())) return false;
            if(!BuildExpr(func,ia->GetIndex())) return false;
            if(!BuildExpr(func,ia->GetValue())) return false;
            // C4：值侧数值收窄（ArraySet/MapSet 保留原值语义，故栈顶被替换为收窄值后结果一致）。
            {
                const TypeRef want=(def->kind==ContainerKind::Array)?def->elem:def->value;
                if(NeedsNumericNarrow(want,vt))
                    Emit(func,OpCode::Cast,static_cast<int32_t>(want.kind));
            }
            // ArraySet/MapSet 栈效果 (h,i/k,v)→v，赋值表达式值保留，无需临时局部。
            Emit(func,def->kind==ContainerKind::Array?OpCode::ArraySet:OpCode::MapSet);
            return true;
        }

        error="bytecode build unsupported expr";
        return false;
    }

    bool BytecodeBuilder::BuildBlock(BytecodeFunction &func,const BlockStmt *block)
    {
        if(!block)
            return true;

        for(const auto &stmt:block->GetStatements())
        {
            if(!BuildStmt(func,stmt.get()))
                return false;
        }
        return true;
    }

    bool BytecodeBuilder::BuildStmt(BytecodeFunction &func,const Stmt *stmt)
    {
        if(!stmt)
            return true;

        if(const auto *block=dynamic_cast<const BlockStmt *>(stmt))
            return BuildBlock(func,block);

        if(dynamic_cast<const EnumDeclStmt *>(stmt))
            return true;

        if(dynamic_cast<const StructDeclStmt *>(stmt))
            return true;

        if(const auto *var=dynamic_cast<const VarDeclStmt *>(stmt))
        {
            if(GetLocal(var->GetName())>=0)
            {
                error="duplicate local: "+var->GetName();
                return false;
            }
            // C5：自初始化禁止——初始化式引用了尚未绑定的同名标识符即自引用；
            // 若存在同名全局绑定则按合法读取（遮蔽全局）放行。
            if(var->HasInit())
            {
                bool gbound=false;
                if(bytecode_module)
                {
                    std::string gpkg;
                    if(host_module) gpkg=host_module->GetPackageName();
                    gbound=ResolveGlobal(gpkg,var->GetName())>=0;
                }
                if(!gbound && ExprRefsIdent(var->GetInit(),var->GetName()))
                {
                    error="self-reference in initializer: "+var->GetName();
                    return false;
                }
            }
            const TypeRef vt=var->GetType();
            if(var->HasInit()&&!TypesAssignable(vt,InferType(var->GetInit())))
            {
                error="declaration type mismatch: "+var->GetName();
                return false;
            }
            const int32_t local=AddLocal(var->GetName(),vt);
            if(var->HasInit())
            {
                if(!BuildExpr(func,var->GetInit()))
                    return false;
            }
            else if(vt.IsStruct())
            {
                // 结构体局部声明零初始化：分配 managed 槽（句柄）。
                Emit(func,OpCode::NewStruct,MapStructId(vt.struct_id));
            }
            else if(vt.IsContainer())
            {
                // C3：容器局部声明默认构造空容器（句柄）。
                Emit(func,vt.kind==TokenType::Array?OpCode::NewArray
                         :vt.kind==TokenType::Map?OpCode::NewMap:OpCode::NewSet,
                     MapContainerId(vt.container_id));
            }
            else
            {
                const int32_t idx=AddConst(func,AstValue::MakeVoid());
                Emit(func,OpCode::PushConst,idx);
            }
            Emit(func,OpCode::StoreLocal,local);
            return true;
        }

        if(const auto *assign=dynamic_cast<const AssignStmt *>(stmt))
        {
            const int32_t local=GetLocal(assign->GetName());
            if(local>=0)
            {
                // C3：局部赋值须与声明类型相容（未知类型跳过；复合类型仅比大类）。
                const auto lt=local_types.find(assign->GetName());
                if(lt!=local_types.end()
                    &&!TypesAssignable(lt->second,InferType(assign->GetValue())))
                {
                    error="assignment type mismatch: "+assign->GetName();
                    return false;
                }
                if(!BuildExpr(func,assign->GetValue()))
                    return false;
                Emit(func,OpCode::StoreLocal,local);
                return true;
            }
            if(qualify_calls && bytecode_module)
            {
                const std::string gpkg=host_module?host_module->GetPackageName():"";
                const int32_t g=ResolveGlobal(gpkg,assign->GetName());
                if(g>=0)
                {
                    // C3：全局赋值与声明类型比较（输出表类型先本地化，RHS 推断本处于局部 id 空间）。
                    const TypeRef gt=LocalizeType(bytecode_module->GetGlobals()[static_cast<size_t>(g)].type);
                    if(!TypesAssignable(gt,InferType(assign->GetValue())))
                    {
                        error="assignment type mismatch: "+assign->GetName();
                        return false;
                    }
                    if(!BuildExpr(func,assign->GetValue()))
                        return false;
                    Emit(func,OpCode::StoreGlobal,g);
                    return true;
                }
                error="unknown local or global: "+assign->GetName();
                return false;
            }
            error="unknown local: "+assign->GetName();
            return false;
        }

        if(const auto *expr_stmt=dynamic_cast<const ExprStmt *>(stmt))
        {
            if(!BuildExpr(func,expr_stmt->GetExpr()))
                return false;
            Emit(func,OpCode::Pop);
            return true;
        }

        if(const auto *ret=dynamic_cast<const ReturnStmt *>(stmt))
        {
            if(ret->HasExpr())
            {
                // C3：返回值须与函数声明返回类型相容（void/未知跳过；复合类型仅比大类）。
                if(!TypesAssignable(cur_return_type,InferType(ret->GetExpr())))
                {
                    error="return type mismatch in function";
                    return false;
                }
                if(!BuildExpr(func,ret->GetExpr()))
                    return false;
            }
            else
            {
                const int32_t idx=AddConst(func,AstValue::MakeVoid());
                Emit(func,OpCode::PushConst,idx);
            }
            Emit(func,OpCode::Ret);
            return true;
        }

        if(const auto *label=dynamic_cast<const LabelStmt *>(stmt))
        {
            labels[label->GetLabel()]=func.code.size();
            return true;
        }

        if(const auto *g=dynamic_cast<const GotoStmt *>(stmt))
        {
            const size_t jump_index=Emit(func,OpCode::Jump,-1);
            pending_gotos.push_back(PendingJump{jump_index,g->GetLabel()});
            return true;
        }

        if(const auto *brk=dynamic_cast<const BreakStmt *>(stmt))
        {
            if(loop_stack.empty())
            {
                error="break used outside loop/switch";
                return false;
            }
            const size_t jump_index=Emit(func,OpCode::Jump,-1);
            loop_stack.back().breaks.push_back(jump_index);
            return true;
        }

        if(const auto *cont=dynamic_cast<const ContinueStmt *>(stmt))
        {
            // C6：continue 跳出最近的循环——switch 上下文（allow_continue=false）
            // 只是屏障而非目标，须向更外层查找首个允许 continue 的循环。
            int target=-1;
            for(int i=static_cast<int>(loop_stack.size())-1;i>=0;--i)
            {
                if(loop_stack[static_cast<size_t>(i)].allow_continue)
                {
                    target=i;
                    break;
                }
            }
            if(target<0)
            {
                error="continue used outside loop";
                return false;
            }
            const size_t jump_index=Emit(func,OpCode::Jump,-1);
            loop_stack[static_cast<size_t>(target)].continues.push_back(jump_index);
            return true;
        }

        if(const auto *ifs=dynamic_cast<const IfStmt *>(stmt))
        {
            if(!BuildExpr(func,ifs->GetCond()))
                return false;
            const size_t jmp_false=Emit(func,OpCode::JumpIfFalse,-1);
            if(!BuildBlock(func,ifs->GetThen()))
                return false;

            if(const auto *else_block=ifs->GetElse())
            {
                const size_t jmp_end=Emit(func,OpCode::Jump,-1);
                func.code[jmp_false].a=static_cast<int32_t>(func.code.size());
                if(!BuildBlock(func,else_block))
                    return false;
                func.code[jmp_end].a=static_cast<int32_t>(func.code.size());
            }
            else
            {
                func.code[jmp_false].a=static_cast<int32_t>(func.code.size());
            }
            return true;
        }

        if(const auto *ws=dynamic_cast<const WhileStmt *>(stmt))
        {
            const size_t loop_start=func.code.size();
            if(!BuildExpr(func,ws->GetCond()))
                return false;
            const size_t jmp_out=Emit(func,OpCode::JumpIfFalse,-1);

            LoopContext loop_ctx;
            loop_ctx.allow_continue=true;
            loop_ctx.continue_target=loop_start;
            loop_stack.push_back(loop_ctx);

            if(!BuildBlock(func,ws->GetBody()))
            {
                loop_stack.pop_back();
                return false;
            }
            Emit(func,OpCode::Jump,static_cast<int32_t>(loop_start));

            const size_t end_index=func.code.size();
            func.code[jmp_out].a=static_cast<int32_t>(end_index);

            LoopContext &ctx=loop_stack.back();
            for(const size_t idx:ctx.continues)
                func.code[idx].a=static_cast<int32_t>(ctx.continue_target);
            for(const size_t idx:ctx.breaks)
                func.code[idx].a=static_cast<int32_t>(end_index);
            loop_stack.pop_back();
            return true;
        }

        if(const auto *dw=dynamic_cast<const DoWhileStmt *>(stmt))
        {
            const size_t loop_start=func.code.size();

            LoopContext loop_ctx;
            loop_ctx.allow_continue=true;
            loop_ctx.continue_target=loop_start;
            loop_stack.push_back(loop_ctx);

            if(!BuildBlock(func,dw->GetBody()))
            {
                loop_stack.pop_back();
                return false;
            }

            const size_t cond_pos=func.code.size();
            loop_stack.back().continue_target=cond_pos;

            if(!BuildExpr(func,dw->GetCond()))
            {
                loop_stack.pop_back();
                return false;
            }

            const size_t jmp_out=Emit(func,OpCode::JumpIfFalse,-1);
            Emit(func,OpCode::Jump,static_cast<int32_t>(loop_start));

            const size_t end_index=func.code.size();
            func.code[jmp_out].a=static_cast<int32_t>(end_index);

            LoopContext &ctx=loop_stack.back();
            for(const size_t idx:ctx.continues)
                func.code[idx].a=static_cast<int32_t>(ctx.continue_target);
            for(const size_t idx:ctx.breaks)
                func.code[idx].a=static_cast<int32_t>(end_index);
            loop_stack.pop_back();
            return true;
        }

        if(const auto *fs=dynamic_cast<const ForStmt *>(stmt))
        {
            if(const Stmt *init=fs->GetInit())
            {
                if(!BuildStmt(func,init))
                    return false;
            }

            const size_t loop_start=func.code.size();
            size_t jmp_out=static_cast<size_t>(-1);
            if(const Expr *cond=fs->GetCond())
            {
                if(!BuildExpr(func,cond))
                    return false;
                jmp_out=Emit(func,OpCode::JumpIfFalse,-1);
            }

            LoopContext loop_ctx;
            loop_ctx.allow_continue=true;
            loop_ctx.continue_target=loop_start;
            loop_stack.push_back(loop_ctx);

            if(!BuildBlock(func,fs->GetBody()))
            {
                loop_stack.pop_back();
                return false;
            }

            const size_t post_start=func.code.size();
            loop_stack.back().continue_target=post_start;

            if(const Expr *post=fs->GetPost())
            {
                if(!BuildExpr(func,post))
                {
                    loop_stack.pop_back();
                    return false;
                }
                Emit(func,OpCode::Pop);
            }

            Emit(func,OpCode::Jump,static_cast<int32_t>(loop_start));

            const size_t end_index=func.code.size();
            if(jmp_out!=static_cast<size_t>(-1))
                func.code[jmp_out].a=static_cast<int32_t>(end_index);

            LoopContext &ctx=loop_stack.back();
            for(const size_t idx:ctx.continues)
                func.code[idx].a=static_cast<int32_t>(ctx.continue_target);
            for(const size_t idx:ctx.breaks)
                func.code[idx].a=static_cast<int32_t>(end_index);
            loop_stack.pop_back();
            return true;
        }

        // F3：范围 for 脱糖。可遍历对象只求值一次并存入隐藏局部；游标是 Int32 隐藏局部（-1=未开始），
        // 由 IterNext 前移、IterKey 取键（帧 Ret 统一释放这些局部，无需手工回收）。
        //   head: IterNext(it,cur,val) / JumpIfFalse end
        //         [双变量: map→IterKey→StoreLocal k；array/未知→LoadLocal cur(下标)→StoreLocal k]
        //         body / Jump head
        //   end:  break→end，continue→head
        // 元数规则：map 必须 2 变量（键,值）；set 必须 1 变量（元素）；array 1=元素、2=下标+元素。
        if(const auto *fr=dynamic_cast<const ForRangeStmt *>(stmt))
        {
            const std::string &v1=fr->GetVar1();
            const std::string &v2=fr->GetVar2();
            const bool two=!v2.empty();
            if(two&&v1==v2){error="duplicate loop variable: "+v1;return false;}

            const TypeRef ct=InferType(fr->GetIterable());
            // 类型可知却非容器 → 构建期报错（未知类型仍放行，由运行时按句柄种类处理）。
            if(ct.kind!=TokenType::Void&&!ct.IsContainer())
            {error="foreach iterable is not a container: "+v1;return false;}
            const ContainerTypeDef *cd=(ct.IsContainer()&&host_module)
                ?host_module->GetScriptContainer(ct.container_id):nullptr;
            TypeRef t1,t2;   // Void=未知（类型不可推断时放宽校验，运行时按句柄种类取值）
            if(cd)
            {
                if(cd->kind==ContainerKind::Map)
                {
                    if(!two){error="map foreach needs two variables: for(k,v:m)";return false;}
                    t1=cd->key;t2=cd->value;
                }
                else if(cd->kind==ContainerKind::Set)
                {
                    if(two){error="set foreach needs one variable: for(v:s)";return false;}
                    t1=cd->elem;
                }
                else
                {
                    if(two){t1=TypeRef(TokenType::Int);t2=cd->elem;}
                    else t1=cd->elem;
                }
            }

            int32_t l1=-1,l2=-1;
            if(!DeclareLoopVar(v1,t1,l1))return false;
            if(two&&!DeclareLoopVar(v2,t2,l2))return false;

            const int32_t it_local=AddLocal("$forit_"+std::to_string(locals.size()));
            const int32_t cur_local=AddLocal("$forcur_"+std::to_string(locals.size()));
            if(!BuildExpr(func,fr->GetIterable()))return false;
            Emit(func,OpCode::StoreLocal,it_local);
            const int32_t neg=AddConst(func,AstValue::MakeInt(-1));
            Emit(func,OpCode::PushConst,neg);
            Emit(func,OpCode::StoreLocal,cur_local);

            const size_t head=func.code.size();
            Emit(func,OpCode::IterNext,it_local,cur_local,two?l2:l1);
            const size_t jmp_out=Emit(func,OpCode::JumpIfFalse,-1);
            if(two)
            {
                if(!cd||cd->kind==ContainerKind::Map)
                {
                    Emit(func,OpCode::IterKey,it_local,cur_local);
                }
                else
                {
                    Emit(func,OpCode::LoadLocal,cur_local);   // 数组的"键"就是下标，即游标本身
                }
                Emit(func,OpCode::StoreLocal,l1);
            }

            LoopContext loop_ctx;
            loop_ctx.allow_continue=true;
            loop_ctx.continue_target=static_cast<size_t>(head);
            loop_stack.push_back(loop_ctx);

            if(!BuildBlock(func,fr->GetBody()))
            {
                loop_stack.pop_back();
                return false;
            }

            Emit(func,OpCode::Jump,static_cast<int32_t>(head));

            const size_t end_index=func.code.size();
            func.code[jmp_out].a=static_cast<int32_t>(end_index);

            LoopContext &ctx=loop_stack.back();
            for(const size_t idx:ctx.continues)
                func.code[idx].a=static_cast<int32_t>(ctx.continue_target);
            for(const size_t idx:ctx.breaks)
                func.code[idx].a=static_cast<int32_t>(end_index);
            loop_stack.pop_back();
            return true;
        }

        if(const auto *sw=dynamic_cast<const SwitchStmt *>(stmt))
        {
            if(!BuildExpr(func,sw->GetExpr()))
                return false;

            const std::string temp_name="$switch_tmp_"+NumberToString(locals.size());
            const int32_t temp_local=AddLocal(temp_name);
            Emit(func,OpCode::StoreLocal,temp_local);

            size_t pending_not=static_cast<size_t>(-1);
            std::vector<size_t> case_jumps;
            const auto &cases=sw->GetCases();
            for(const auto &case_item:cases)
            {
                const size_t compare_pos=func.code.size();
                if(pending_not!=static_cast<size_t>(-1))
                    func.code[pending_not].a=static_cast<int32_t>(compare_pos);

                Emit(func,OpCode::LoadLocal,temp_local);
                if(!BuildExpr(func,case_item.expr.get()))
                    return false;
                Emit(func,OpCode::Eq);
                pending_not=Emit(func,OpCode::JumpIfFalse,-1);
                const size_t jmp_case=Emit(func,OpCode::Jump,-1);
                case_jumps.push_back(jmp_case);
            }

            const size_t after_compares=func.code.size();
            if(pending_not!=static_cast<size_t>(-1))
                func.code[pending_not].a=static_cast<int32_t>(after_compares);

            const size_t default_jump=Emit(func,OpCode::Jump,-1);

            LoopContext loop_ctx;
            loop_ctx.allow_continue=false;
            loop_stack.push_back(loop_ctx);

            for(size_t i=0;i<cases.size();++i)
            {
                const size_t case_pos=func.code.size();
                func.code[case_jumps[i]].a=static_cast<int32_t>(case_pos);
                if(!BuildBlock(func,cases[i].block.get()))
                {
                    loop_stack.pop_back();
                    return false;
                }

                if(switch_auto_break)
                {
                    const auto &stmts=cases[i].block->GetStatements();
                    const Stmt *last=stmts.empty()?nullptr:stmts.back().get();
                    if(!dynamic_cast<const BreakStmt *>(last)
                        && !dynamic_cast<const ReturnStmt *>(last)
                        && !dynamic_cast<const GotoStmt *>(last))
                    {
                        const size_t auto_break=Emit(func,OpCode::Jump,-1);
                        loop_stack.back().breaks.push_back(auto_break);
                    }
                }
            }

            const size_t default_pos=func.code.size();
            if(const BlockStmt *def_block=sw->GetDefault())
            {
                func.code[default_jump].a=static_cast<int32_t>(default_pos);
                if(!BuildBlock(func,def_block))
                {
                    loop_stack.pop_back();
                    return false;
                }
            }
            else
            {
                func.code[default_jump].a=static_cast<int32_t>(default_pos);
            }

            const size_t end_index=func.code.size();
            LoopContext &ctx=loop_stack.back();
            for(const size_t idx:ctx.breaks)
                func.code[idx].a=static_cast<int32_t>(end_index);
            loop_stack.pop_back();
            return true;
        }

        error="bytecode build unsupported stmt";
        return false;
    }

    bool BytecodeBuilder::BuildFunction(const Func *func,BytecodeFunction &out_func)
    {
        if(!func)
        {
            error="bytecode build missing func";
            return false;
        }

        locals.clear();
        local_types.clear();
        labels.clear();
        pending_gotos.clear();
        param_local_count=0;
        cur_return_type=func->GetReturnType();   // C3：return 类型检查依据
        error.clear();

        out_func=BytecodeFunction{};
        out_func.name=func->func_name;

        const auto &params=func->GetParams();
        for(const auto &param:params)
        {
            if(GetLocal(param.name)>=0)
            {
                error="duplicate param name: "+param.name;
                return false;
            }
            AddLocal(param.name,param.type);
        }
        param_local_count=static_cast<int32_t>(params.size());

        if(!BuildBlock(out_func,func->GetBody()))
            return false;

        PeepholeFused(out_func);

        if(out_func.code.empty() || out_func.code.back().op!=OpCode::Ret)
        {
            const int32_t idx=AddConst(out_func,AstValue::MakeVoid());
            Emit(out_func,OpCode::PushConst,idx);
            Emit(out_func,OpCode::Ret);
        }

        for(const PendingJump &p:pending_gotos)
        {
            const auto it=labels.find(p.label);
            if(it==labels.end())
            {
                std::string label_list;
                label_list.reserve(labels.size()*8);
                for(const auto &kv:labels)
                {
                    if(!label_list.empty())
                        label_list.append(",");
                    label_list.append(kv.first);
                }

                error="bytecode label not found: "+p.label+" (known: "+label_list+")";
                return false;
            }
            out_func.code[p.index].a=static_cast<int32_t>(it->second);
        }

        // X1：若 if/else 两分支都以 return 收尾（或 goto 标签恰在函数末尾），合并 Jump 的
        // 目标会停在 code.size() 处；而上方末尾守卫因末条已是 Ret 不再补落点，序列化自检
        // 判定 "jump target out of range"（运行时因该跳转不可达而不暴露）。
        // 修复：存在指向末尾锚点的跳转时，补 PushConst(void)+Ret 落点，
        // 语义与"落到函数末尾隐式返回"完全一致。
        {
            const int32_t end_anchor=static_cast<int32_t>(out_func.code.size());
            bool anchor_referenced=false;
            for(const Instruction &ins:out_func.code)
            {
                switch(ins.op)
                {
                    case OpCode::Jump:
                    case OpCode::JumpIfFalse:
                        if(ins.a==end_anchor) anchor_referenced=true;
                        break;
                    case OpCode::JumpIfLocalGeConst:
                    case OpCode::JumpIfLocalGtConst:
                    case OpCode::JumpIfLocalLeConst:
                    case OpCode::JumpIfLocalLtConst:
                    case OpCode::JumpIfLocalEqConst:
                    case OpCode::JumpIfLocalNeConst:
                    case OpCode::JumpIfLocalGeLocal:
                    case OpCode::JumpIfLocalGtLocal:
                    case OpCode::JumpIfLocalLeLocal:
                    case OpCode::JumpIfLocalLtLocal:
                    case OpCode::JumpIfLocalEqLocal:
                    case OpCode::JumpIfLocalNeLocal:
                        if(ins.c==end_anchor) anchor_referenced=true;
                        break;
                    default: break;
                }
                if(anchor_referenced) break;
            }
            if(anchor_referenced)
            {
                const int32_t idx=AddConst(out_func,AstValue::MakeVoid());
                Emit(out_func,OpCode::PushConst,idx);
                Emit(out_func,OpCode::Ret);
            }
        }

        out_func.local_count=static_cast<int32_t>(locals.size());
        out_func.param_count=static_cast<int32_t>(params.size());

        // S4/C3：签名/局部含 struct 或容器即禁 fast 路径——fast 执行器无法维护句柄引用计数。
        auto handle_sig=[](TypeRef t){return t.IsStruct()||t.IsContainer();};
        if(handle_sig(func->GetReturnType()))
            out_func.struct_signature=true;
        for(const auto &param:params)
            if(handle_sig(param.type)){out_func.struct_signature=true;break;}
        if(!out_func.struct_signature)
            for(const auto &kv:local_types)
                if(handle_sig(kv.second)){out_func.struct_signature=true;break;}

        out_func.fast_int=ComputeFastInt(out_func);
        out_func.fast_float=ComputeFastFloat(out_func);
        return true;
    }

    bool BytecodeBuilder::BuildAndAdd(const Func *func)
    {
        if(!bytecode_module)
        {
            error="bytecode output module not set";
            return false;
        }

        BytecodeFunction out_func;
        if(!BuildFunction(func,out_func))
            return false;

        return bytecode_module->AddFunction(std::move(out_func));
    }
}
