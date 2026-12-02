#include <hgl/devil/DevilCompiler.h>
#include <hgl/devil/DevilModule.h>
#include "DevilFrontend.h"
#include "DevilFunc.h"
#include "DevilAst.h"
#include "DevilBytecodeBuilder.h"
#include <algorithm>

namespace hgl::devil
{
    namespace
    {
        // ── AST 引用收集：遍历函数体，取出调用与枚举成员引用（阶段 3 跨包解析）──
        // 编译器持有模块的可变所有权，链接期需回写限定名/枚举成员值，故用 const_cast 取可变节点。
        struct Refs
        {
            std::vector<CallExpr *> calls;
            std::vector<EnumValueExpr *> enums;
            std::vector<IdentifierExpr *> idents;   // 阶段9：限定名全局引用（跨包门禁）
            std::vector<MemberExpr *> members;      // S3：成员节点（枚举/struct 字段歧义消解）
            ankerl::unordered_dense::set<std::string> local_names;   // S3：局部/参数名（区分 struct 字段访问与未知裸引用）
        };

        void CollectRefs(Expr *e,Refs &out)
        {
            if(!e) return;
            if(auto c=dynamic_cast<CallExpr *>(e))
            {
                out.calls.push_back(c);
                for(const auto &a:c->GetArgs()) CollectRefs(const_cast<Expr *>(a.get()),out);
                return;
            }
            if(auto ev=dynamic_cast<EnumValueExpr *>(e)){ out.enums.push_back(ev); return; }
            if(auto u=dynamic_cast<UnaryExpr *>(e)){ CollectRefs(const_cast<Expr *>(u->GetExpr()),out); return; }
            if(auto b=dynamic_cast<BinaryExpr *>(e)){ CollectRefs(const_cast<Expr *>(b->GetLeft()),out); CollectRefs(const_cast<Expr *>(b->GetRight()),out); return; }
            if(auto a=dynamic_cast<AssignExpr *>(e)){ CollectRefs(const_cast<Expr *>(a->GetValue()),out); return; }
            if(auto c=dynamic_cast<CastExpr *>(e)){ CollectRefs(const_cast<Expr *>(c->GetValue()),out); return; }
            if(auto id=dynamic_cast<IdentifierExpr *>(e)){ out.idents.push_back(id); return; }
            if(auto m=dynamic_cast<MemberExpr *>(e)){ out.members.push_back(m); return; }
            if(auto fa=dynamic_cast<FieldAssignExpr *>(e)){ CollectRefs(const_cast<Expr *>(fa->GetValue()),out); return; }
            if(auto si=dynamic_cast<StructInitExpr *>(e)){ for(const auto &a:si->GetArgs()) CollectRefs(const_cast<Expr *>(a.get()),out); return; }
            if(auto ci=dynamic_cast<ContainerInitExpr *>(e)){ for(const auto &a:ci->GetArgs()) CollectRefs(const_cast<Expr *>(a.get()),out); return; }
            if(auto ix=dynamic_cast<IndexExpr *>(e)){ CollectRefs(const_cast<Expr *>(ix->GetBase()),out); CollectRefs(const_cast<Expr *>(ix->GetIndex()),out); return; }
            if(auto ia=dynamic_cast<IndexAssignExpr *>(e)){ CollectRefs(const_cast<Expr *>(ia->GetBase()),out); CollectRefs(const_cast<Expr *>(ia->GetIndex()),out); CollectRefs(const_cast<Expr *>(ia->GetValue()),out); return; }
            // Literal：无跨包引用子节点
        }

        void CollectRefs(Stmt *s,Refs &out)
        {
            if(!s) return;
            if(auto b=dynamic_cast<BlockStmt *>(s)){ for(const auto &st:b->GetStatements()) CollectRefs(st.get(),out); return; }
            if(auto v=dynamic_cast<VarDeclStmt *>(s)){ out.local_names.insert(v->GetName()); if(v->HasInit()) CollectRefs(const_cast<Expr *>(v->GetInit()),out); return; }
            if(auto a=dynamic_cast<AssignStmt *>(s)){ CollectRefs(const_cast<Expr *>(a->GetValue()),out); return; }
            if(auto e=dynamic_cast<ExprStmt *>(s)){ CollectRefs(const_cast<Expr *>(e->GetExpr()),out); return; }
            if(auto r=dynamic_cast<ReturnStmt *>(s)){ if(r->HasExpr()) CollectRefs(const_cast<Expr *>(r->GetExpr()),out); return; }
            if(auto i=dynamic_cast<IfStmt *>(s)){ CollectRefs(const_cast<Expr *>(i->GetCond()),out); CollectRefs(const_cast<BlockStmt *>(i->GetThen()),out); CollectRefs(const_cast<BlockStmt *>(i->GetElse()),out); return; }
            if(auto w=dynamic_cast<WhileStmt *>(s)){ CollectRefs(const_cast<Expr *>(w->GetCond()),out); CollectRefs(const_cast<BlockStmt *>(w->GetBody()),out); return; }
            if(auto d=dynamic_cast<DoWhileStmt *>(s)){ CollectRefs(const_cast<BlockStmt *>(d->GetBody()),out); CollectRefs(const_cast<Expr *>(d->GetCond()),out); return; }
            if(auto f=dynamic_cast<ForStmt *>(s)){ CollectRefs(const_cast<Stmt *>(f->GetInit()),out); CollectRefs(const_cast<Expr *>(f->GetCond()),out); CollectRefs(const_cast<Expr *>(f->GetPost()),out); CollectRefs(const_cast<BlockStmt *>(f->GetBody()),out); return; }
            // F3：范围 for（foreach）。循环变量视作本函数局部名（局部为函数作用域），迭代源与循环体均须参与引用解析。
            if(auto fr=dynamic_cast<ForRangeStmt *>(s))
            {
                out.local_names.insert(fr->GetVar1());
                if(!fr->GetVar2().empty()) out.local_names.insert(fr->GetVar2());
                CollectRefs(const_cast<Expr *>(fr->GetIterable()),out);
                CollectRefs(const_cast<BlockStmt *>(fr->GetBody()),out);
                return;
            }
            if(auto sw=dynamic_cast<SwitchStmt *>(s))
            {
                CollectRefs(const_cast<Expr *>(sw->GetExpr()),out);
                for(const auto &c:sw->GetCases()){ CollectRefs(const_cast<Expr *>(c.expr.get()),out); CollectRefs(c.block.get(),out); }
                CollectRefs(const_cast<BlockStmt *>(sw->GetDefault()),out);
                return;
            }
            // Goto / Label / Break / Continue / EnumDecl：无引用子节点
        }

        bool HasImport(const Package *p,const std::string &pkg)
        {
            for(const auto &i:p->imports)
                if(i==pkg) return true;
            return false;
        }

        const char *KindName(Symbol::Kind k)
        {
            switch(k)
            {
                case Symbol::Kind::Func:   return "function";
                case Symbol::Kind::Native: return "native";
                case Symbol::Kind::Enum:   return "enum";
                case Symbol::Kind::Global: return "global";
                case Symbol::Kind::Struct: return "struct";
            }
            return "symbol";
        }

        //内建数值→字符串转换名（每个包无需 import/native 声明即可裸名调用）。
        bool IsBuiltinConversion(const std::string &name)
        {
            return name=="itos" || name=="utos" || name=="ftos" || name=="dtos";
        }
    }//namespace

    const Symbol *Package::FindCallable(const std::string &name) const
    {
        auto it=callables.find(name);
        return it==callables.end()?nullptr:&it->second;
    }

    const Symbol *Package::FindEnum(const std::string &name) const
    {
        auto it=enums.find(name);
        return it==enums.end()?nullptr:&it->second;
    }

    const Symbol *Package::FindStruct(const std::string &name) const
    {
        auto it=structs.find(name);
        return it==structs.end()?nullptr:&it->second;
    }

    const Package *Program::FindPackage(const std::string &name) const
    {
        for(const auto &p:packages)
            if(p.name==name) return &p;
        return nullptr;
    }

    const Symbol *Program::FindSymbol(const std::string &pkg,const std::string &name) const
    {
        const Package *p=FindPackage(pkg);
        if(!p) return nullptr;
        if(const Symbol *s=p->FindCallable(name)) return s;
        if(const Symbol *s=p->FindEnum(name)) return s;
        if(const Symbol *s=p->FindStruct(name)) return s;
        auto it=p->globals.find(name);
        return it==p->globals.end()?nullptr:&it->second;
    }

    void Program::Clear()
    {
        packages.clear();
        bytecode.Clear();
    }

    // 制品序列化即 v4 字节码（段表已在 BuildProgram 组装；含 TypeRef 与结构体类型段）。
    bool Program::Serialize(std::vector<uint8_t> &out) const
    {
        return bytecode.Serialize(out);
    }

    // 反序列化为运行时制品：填充 bytecode 段表与函数表。
    // 编译器侧 packages 不重建（运行期派发/可见性走 bytecode 符号表）。
    bool Program::Deserialize(const std::vector<uint8_t> &data)
    {
        Clear();
        return bytecode.Deserialize(data);
    }

    Compiler::Compiler()=default;
    Compiler::~Compiler()=default;

    void Compiler::Clear()
    {
        sources_.clear();
        filenames_.clear();
        diagnostics_.clear();
    }

    bool Compiler::AddSource(const char *src,int len,const char *filename)
    {
        const std::string fname=filename?filename:"<source>";
        if(!src)
        {
            Diagnostic d; d.message="null source: "+fname; diagnostics_.push_back(std::move(d));
            return false;
        }

        auto module=std::make_unique<Module>();

        std::string parse_error;
        if(!ParseScript(module.get(),src,len,&parse_error))
        {
            Diagnostic d;
            d.message=parse_error.empty()?("syntax error in "+fname):(parse_error+" in "+fname);
            d.package=module->GetPackageName();
            diagnostics_.push_back(std::move(d));
            return false;
        }

        sources_.push_back(std::move(module));
        filenames_.push_back(fname);
        return true;
    }

    bool Compiler::BuildProgram(Program &out)
    {
        out.Clear();
        diagnostics_.clear();   // 每次构建的诊断从零开始，不残留上次失败

        if(sources_.empty())
        {
            Diagnostic d; d.message="BuildProgram requires at least one source"; diagnostics_.push_back(std::move(d));
            return false;
        }

        // ── 0. 结构体全局表 + 每模块局部→全局 struct_id 重映射（先于符号合并与发射）──
        // 全局 id 按「包首次出现序 + 包内按名排序」确定，与段表布局一致；Managed 布局即字段下标。
        auto &bstructs=out.bytecode.GetStructs();
        std::vector<std::vector<int32_t>> struct_remaps(sources_.size());
        {
            ankerl::unordered_dense::map<std::string,int32_t> pkg_rank;
            for(const auto &m:sources_)
            {
                const std::string p=m->GetPackageName();
                if(pkg_rank.find(p)==pkg_rank.end())
                    pkg_rank.emplace(p,static_cast<int32_t>(pkg_rank.size()));
            }
            struct SC{int32_t rank;std::string name;std::string qn;size_t mi;int32_t lid;};
            std::vector<SC> scs;
            for(size_t mi=0;mi<sources_.size();++mi)
            {
                Module *m=sources_[mi].get();
                const std::string p=m->GetPackageName();
                struct_remaps[mi].assign(m->GetScriptStructs().size(),-1);
                for(const auto &kv:m->GetScriptStructIndex())
                    scs.push_back(SC{pkg_rank.at(p),kv.first,p+"::"+kv.first,mi,kv.second});
            }
            std::sort(scs.begin(),scs.end(),[](const SC &a,const SC &b)
            {
                if(a.rank!=b.rank) return a.rank<b.rank;
                return a.name<b.name;
            });
            bstructs.resize(scs.size());
            // 先完整建立「局部→全局」重映射表，再重映射字段类型：
            // 否则按名排序后靠前的结构体引用靠后的结构体时，后者映射尚未写入会得到 -1（悬空 struct_id）。
            for(size_t i=0;i<scs.size();++i)
                struct_remaps[scs[i].mi][scs[i].lid]=static_cast<int32_t>(i);
            for(size_t i=0;i<scs.size();++i)
            {
                const SC &sc=scs[i];
                Module *m=sources_[sc.mi].get();
                const ScriptStruct *ss=m->GetScriptStruct(sc.name);
                StructDef &sd=bstructs[i];
                sd.qualified_name=sc.qn;
                sd.package_idx=static_cast<uint32_t>(sc.rank);
                sd.is_public=ss->is_public;
                sd.kind=StructDef::Kind::Managed;
                sd.fields=ss->fields;
                for(size_t fi=0;fi<sd.fields.size();++fi)
                {
                    FieldDef &fd=sd.fields[fi];
                    if(fd.type.IsStruct() && fd.type.struct_id>=0
                       && static_cast<size_t>(fd.type.struct_id)<struct_remaps[sc.mi].size())
                        fd.type.struct_id=struct_remaps[sc.mi][fd.type.struct_id];
                    fd.offset=static_cast<int32_t>(fi*sizeof(AstValue));
                    fd.size=static_cast<int32_t>(sizeof(AstValue));
                }
                sd.size=static_cast<int32_t>(sd.fields.size()*sizeof(AstValue));
                sd.align=static_cast<int32_t>(alignof(AstValue));
            }
        }
        // ── 0b. 容器全局表 + 每模块局部→全局 container_id 重映射（C3）──
        // 容器是匿名结构类型：按「kind + 重映射后的 elem/key/value」结构去重，合并到全程序容器表。
        // 不变量：ResolveType 先解析类型实参再 InternContainer，故模块内嵌套容器的局部 id 必小于外层；
        // 按局部下标升序处理即可保证嵌套引用（struct_id / container_id）的重映射已写入，无需两遍。
        auto &bcontainers=out.bytecode.GetContainerTypes();
        std::vector<std::vector<int32_t>> container_remaps(sources_.size());
        {
            ankerl::unordered_dense::map<std::string,int32_t> container_index;
            auto enc=[](TypeRef t)
            {
                return std::to_string(static_cast<int>(t.kind))+":"+std::to_string(t.struct_id)+":"+std::to_string(t.container_id);
            };
            for(size_t mi=0;mi<sources_.size();++mi)
            {
                Module *m=sources_[mi].get();
                const auto &cs=m->GetScriptContainers();
                container_remaps[mi].assign(cs.size(),-1);
                for(size_t lid=0;lid<cs.size();++lid)
                {
                    ContainerTypeDef def=cs[lid];
                    auto rt=[&](TypeRef t)->TypeRef
                    {
                        if(t.IsStruct() && t.struct_id>=0 && static_cast<size_t>(t.struct_id)<struct_remaps[mi].size())
                            t.struct_id=struct_remaps[mi][t.struct_id];
                        if(t.IsContainer() && t.container_id>=0 && static_cast<size_t>(t.container_id)<container_remaps[mi].size())
                            t.container_id=container_remaps[mi][t.container_id];
                        return t;
                    };
                    def.elem=rt(def.elem); def.key=rt(def.key); def.value=rt(def.value);
                    const std::string k=std::to_string(static_cast<int>(def.kind))+"|"+enc(def.elem)+"|"+enc(def.key)+"|"+enc(def.value);
                    auto it=container_index.find(k);
                    int32_t gid;
                    if(it!=container_index.end())
                        gid=it->second;
                    else
                    {
                        gid=static_cast<int32_t>(bcontainers.size());
                        bcontainers.push_back(def);
                        container_index.emplace(k,gid);
                    }
                    container_remaps[mi][static_cast<int32_t>(lid)]=gid;
                }
            }
        }
        auto remap_type=[&](TypeRef t,size_t mi)->TypeRef
        {
            if(t.IsStruct() && t.struct_id>=0 && static_cast<size_t>(t.struct_id)<struct_remaps[mi].size())
                t.struct_id=struct_remaps[mi][t.struct_id];
            if(t.IsContainer() && t.container_id>=0 && static_cast<size_t>(t.container_id)<container_remaps[mi].size())
                t.container_id=container_remaps[mi][t.container_id];
            return t;
        };

        bool ok=true;
        auto add_diag=[&](const std::string &msg,const std::string &pkg,const std::string &sym,const SourceLocation &loc)
        {
            Diagnostic d; d.message=msg; d.package=pkg; d.symbol=sym; d.loc=loc;
            diagnostics_.push_back(std::move(d));
            ok=false;
        };

        // 同命名空间查重：插入失败即重名，附两处定义位置。
        auto add_symbol=[&](ankerl::unordered_dense::map<std::string,Symbol> &ns,Symbol s)
        {
            auto it=ns.find(s.name);
            if(it!=ns.end())
            {
                const Symbol &prev=it->second;
                std::string msg=std::string("duplicate ")+KindName(s.kind)+" '"+s.qualified_name+"'";
                if(prev.loc.line>0)
                    msg+=" (previous definition at line "+std::to_string(prev.loc.line)+")";
                add_diag(msg,s.package,s.qualified_name,s.loc);
                return;
            }
            ns.emplace(s.name,std::move(s));
        };

        // ── 1. 合并各包符号 + import 门禁（自导入错误）──
        for(size_t si=0;si<sources_.size();++si)
        {
            Module *m=sources_[si].get();
            const std::string pkg=m->GetPackageName();

            size_t pi=SIZE_MAX;
            for(size_t k=0;k<out.packages.size();++k)
                if(out.packages[k].name==pkg){ pi=k; break; }
            if(pi==SIZE_MAX)
            {
                out.packages.emplace_back();
                pi=out.packages.size()-1;
                out.packages[pi].name=pkg;
            }
            Package &P=out.packages[pi];

            for(const auto &imp:m->GetImports())
            {
                if(imp==pkg)
                {
                    add_diag("redundant self-import '"+pkg+"'",pkg,"",SourceLocation{});
                    continue;
                }
                if(std::find(P.imports.begin(),P.imports.end(),imp)==P.imports.end())
                    P.imports.push_back(imp);
            }

            for(const auto &kv:m->GetScriptFuncs())
            {
                Func *f=kv.second;
                Symbol s;
                s.kind=Symbol::Kind::Func;
                s.name=f->func_name;
                s.package=pkg;
                s.qualified_name=pkg+"::"+f->func_name;
                s.is_public=f->is_public;
                s.result_type=remap_type(f->return_type,si);
                s.loc=f->loc;
                for(const auto &p:f->params) s.param_types.push_back(remap_type(p.type,si));
                add_symbol(P.callables,std::move(s));
            }

            for(const auto &nd:m->GetNativeDecls())
            {
                Symbol s;
                s.kind=Symbol::Kind::Native;
                s.name=nd.name;
                s.package=pkg;
                s.qualified_name=pkg+"::"+nd.name;
                s.is_public=nd.is_public;
                s.result_type=remap_type(nd.return_type,si);
                s.loc=nd.loc;
                for(const auto &p:nd.params) s.param_types.push_back(remap_type(p.first,si));
                add_symbol(P.callables,std::move(s));
            }

            for(const auto &kv:m->GetScriptEnums())
            {
                const ScriptEnum &e=kv.second;
                Symbol s;
                s.kind=Symbol::Kind::Enum;
                s.name=kv.first;
                s.package=pkg;
                s.qualified_name=pkg+"::"+kv.first;
                s.is_public=e.is_public;
                s.result_type=e.underlying;
                s.loc=e.loc;
                for(const auto &mv:e.values) s.enum_members.emplace(mv.first,mv.second);
                add_symbol(P.enums,std::move(s));
            }

            for(const auto &gd:m->GetGlobalDecls())
            {
                Symbol s;
                s.kind=Symbol::Kind::Global;
                s.name=gd.name;
                s.package=pkg;
                s.qualified_name=pkg+"::"+gd.name;
                s.is_public=gd.is_public;
                s.result_type=remap_type(gd.type,si);
                s.loc=gd.loc;
                s.global_init=gd.init_value;
                add_symbol(P.globals,std::move(s));
            }

            for(const auto &kv:m->GetScriptStructIndex())
            {
                const int32_t gid=struct_remaps[si][kv.second];
                const ScriptStruct *ss=m->GetScriptStruct(kv.first);
                Symbol s;
                s.kind=Symbol::Kind::Struct;
                s.name=kv.first;
                s.package=pkg;
                s.qualified_name=pkg+"::"+kv.first;
                s.is_public=ss->is_public;
                s.result_type=TypeRef(TokenType::Struct,gid);
                s.loc=ss->loc;
                s.struct_fields=bstructs[static_cast<size_t>(gid)].fields;
                add_symbol(P.structs,std::move(s));
            }
        }

        // ── 2. 引用解析 + 跨包门禁：裸名补全为本包；跨包要求 import + public + 存在 ──
        // 解析顺序无关（先合并全部符号），故支持多包前向引用与循环 import。
        auto resolve_pkg=[&](const Package *P,const std::string &pkg,const std::string &sym,
                             const SourceLocation &loc)->const Package *
        {
            const Package *target=out.FindPackage(pkg);
            if(!target)
            {
                add_diag("unknown package '"+pkg+"'",P->name,sym,loc);
                return nullptr;
            }
            if(pkg!=P->name && !HasImport(P,pkg))
            {
                add_diag("package '"+pkg+"' is not imported by '"+P->name+"'",P->name,sym,loc);
                return nullptr;
            }
            return target;
        };

        for(size_t si=0;si<sources_.size();++si)
        {
            Module *m=sources_[si].get();
            const std::string pkg=m->GetPackageName();
            const Package *P=out.FindPackage(pkg);
            if(!P) continue;

            for(const auto &kv:m->GetScriptFuncs())
            {
                Func *f=kv.second;
                Refs refs;
                CollectRefs(f->body.get(),refs);
                for(const auto &p:f->params) refs.local_names.insert(p.name);

                for(CallExpr *c:refs.calls)
                {
                    // C3：容器方法调用（base.method）发射期脱糖为容器 opcode，不参与函数符号解析。
                    if(c->GetName().find('.')!=std::string::npos)
                        continue;
                    //裸名 itos/utos/ftos/dtos 且本包无同名可调用者 → 保留包 "$builtin"（用户定义优先）。
                    if(c->GetPackage().empty() && IsBuiltinConversion(c->GetName()) && !P->FindCallable(c->GetName()))
                    {
                        c->SetPackage("$builtin");
                        continue;
                    }
                    std::string tpkg=c->GetPackage().empty()?pkg:c->GetPackage();
                    const std::string qn=tpkg+"::"+c->GetName();
                    const Package *target=resolve_pkg(P,tpkg,qn,f->loc);
                    if(!target) continue;
                    const Symbol *s=target->FindCallable(c->GetName());
                    if(!s)
                    {
                        add_diag("unresolved reference '"+qn+"'",pkg,qn,f->loc);
                        continue;
                    }
                    if(tpkg!=pkg && !s->is_public)
                    {
                        add_diag("'"+qn+"' is not public",pkg,qn,f->loc);
                        continue;
                    }
                    c->SetPackage(tpkg);   // 限定名补全，供发射
                }

                for(EnumValueExpr *e:refs.enums)
                {
                    std::string tpkg=e->GetPackage().empty()?pkg:e->GetPackage();
                    const std::string qn=tpkg+"::"+e->GetEnumName();
                    const Package *target=resolve_pkg(P,tpkg,qn,f->loc);
                    if(!target) continue;
                    const Symbol *s=target->FindEnum(e->GetEnumName());
                    if(!s)
                    {
                        add_diag("unresolved enum '"+qn+"'",pkg,qn,f->loc);
                        continue;
                    }
                    if(tpkg!=pkg && !s->is_public)
                    {
                        add_diag("'"+qn+"' is not public",pkg,qn,f->loc);
                        continue;
                    }
                    auto mv=s->enum_members.find(e->GetValueName());
                    if(mv==s->enum_members.end())
                    {
                        add_diag("unknown enum member '"+qn+"."+e->GetValueName()+"'",pkg,qn,f->loc);
                        continue;
                    }
                    e->SetPackage(tpkg);
                    e->SetValue(mv->second);   // 链接期定值（含本包，幂等）
                }

                // 阶段9：限定名标识符必为跨包全局引用（局部变量不可限定），门禁 import + public + 存在。
                // 裸名标识符（本包全局/局部）留给发射期解析，无需门禁。
                for(IdentifierExpr *id:refs.idents)
                {
                    if(id->GetPackage().empty()) continue;
                    const std::string tpkg=id->GetPackage();
                    const std::string qn=tpkg+"::"+id->GetName();
                    const Package *target=resolve_pkg(P,tpkg,qn,f->loc);
                    if(!target) continue;
                    auto gs=target->globals.find(id->GetName());
                    if(gs==target->globals.end())
                    {
                        add_diag("unresolved reference '"+qn+"'",pkg,qn,f->loc);
                        continue;
                    }
                    if(tpkg!=pkg && !gs->second.is_public)
                    {
                        add_diag("'"+qn+"' is not public",pkg,qn,f->loc);
                        continue;
                    }
                }

                // S3：成员节点歧义消解——base 为枚举名则定值（含跨包门禁）；否则留作 struct 字段访问，发射期按 base 类型解析。
                for(MemberExpr *mem:refs.members)
                {
                    if(mem->IsEnum()) continue;
                    const std::string tpkg=mem->GetPackage().empty()?pkg:mem->GetPackage();
                    const Package *target=out.FindPackage(tpkg);
                    if(!target || (tpkg!=pkg && !HasImport(P,tpkg))) continue;
                    const Symbol *es=target->FindEnum(mem->GetBase());
                    if(!es)
                    {
                        // 非枚举：若基址是已知局部/参数、全局或 struct 类型 → struct 字段访问，发射期解析；
                        // 否则为未知裸引用，沿用 legacy「unresolved enum」受控诊断。
                        const bool base_known=refs.local_names.count(mem->GetBase())>0
                            || P->globals.find(mem->GetBase())!=P->globals.end()
                            || target->FindStruct(mem->GetBase())!=nullptr;
                        if(!base_known)
                        {
                            const std::string qn=tpkg+"::"+mem->GetBase();
                            add_diag("unresolved enum '"+qn+"'",pkg,qn,f->loc);
                        }
                        continue;
                    }
                    const std::string qn=tpkg+"::"+mem->GetBase();
                    if(tpkg!=pkg && !es->is_public)
                    {
                        add_diag("'"+qn+"' is not public",pkg,qn,f->loc);
                        continue;
                    }
                    auto mv=es->enum_members.find(mem->GetMember());
                    if(mv==es->enum_members.end())
                    {
                        add_diag("unknown enum member '"+qn+"."+mem->GetMember()+"'",pkg,qn,f->loc);
                        continue;
                    }
                    mem->SetPackage(tpkg);
                    mem->SetEnumValue(mv->second);   // 置 is_enum=true 并定值
                }
            }
        }

        if(!ok)
            return false;   // 语义错误：不发射字节码

        // ── 3a. 全局表预填充（阶段9）：按包序 + 包内按名排序，确定 global 槽位。──
        // 槽位先于函数发射分配，供发射期 LoadGlobal/StoreGlobal 与符号表 index 引用。
        auto &bglobals=out.bytecode.GetGlobals();
        ankerl::unordered_dense::map<std::string,int32_t> global_index;
        for(const Package &P:out.packages)
        {
            std::vector<std::string> global_names;
            global_names.reserve(P.globals.size());
            for(const auto &kv:P.globals) global_names.push_back(kv.first);
            std::sort(global_names.begin(),global_names.end());
            for(const auto &nm:global_names)
            {
                const Symbol &s=P.globals.at(nm);
                GlobalDef gd;
                gd.qualified_name=s.qualified_name;
                gd.type=s.result_type;
                gd.init_value=s.global_init;
                global_index.emplace(s.qualified_name,static_cast<int32_t>(bglobals.size()));
                bglobals.push_back(std::move(gd));
            }
        }

        // ── 3. 发射字节码（函数体沿用 v2 编码；函数表键与调用操作数均用限定名 pkg::name）──
        // 全程序 native 限定名集合：供发射期判定跨包 native 调用（走 CallNative）。
        ankerl::unordered_dense::set<std::string> native_names;
        for(const Package &P:out.packages)
            for(const auto &kv:P.callables)
                if(kv.second.kind==Symbol::Kind::Native)
                    native_names.insert(kv.second.qualified_name);
        //内建转换以 CallNative 发射（保留包 "$builtin::"），运行期由 VM 直接分派，无需宿主绑定/导入。
        native_names.insert("$builtin::itos");
        native_names.insert("$builtin::utos");
        native_names.insert("$builtin::ftos");
        native_names.insert("$builtin::dtos");

        for(size_t si=0;si<sources_.size();++si)
        {
            Module *m=sources_[si].get();
            const std::string pkg=m->GetPackageName();
            BytecodeBuilder builder(m,&out.bytecode);
            builder.SetQualifyCalls(true);
            builder.SetNativeNames(&native_names);
            builder.SetStructIdRemap(&struct_remaps[si]);
            builder.SetContainerIdRemap(&container_remaps[si]);
            for(const auto &kv:m->GetScriptFuncs())
            {
                BytecodeFunction bf;
                if(!builder.BuildFunction(kv.second,bf))
                {
                    add_diag("bytecode build failed '"+pkg+"::"+kv.first+"': "+builder.GetError(),pkg,pkg+"::"+kv.first,kv.second->loc);
                    continue;
                }
                bf.name=pkg+"::"+kv.first;
                if(!out.bytecode.AddFunction(std::move(bf)))
                    add_diag("duplicate bytecode function '"+pkg+"::"+kv.first+"'",pkg,pkg+"::"+kv.first,kv.second->loc);
            }
        }

        // ── 4. 组装 v3 段表（包/符号/native 导入/枚举/全局；全局槽位见 3a）──
        // 函数表序号与 Serialize 的按名排序一致，供 SymbolEntry.index 引用。
        std::vector<std::string> func_order;
        func_order.reserve(out.bytecode.GetFunctions().size());
        for(const auto &kv:out.bytecode.GetFunctions())
            func_order.push_back(kv.first);
        std::sort(func_order.begin(),func_order.end());
        ankerl::unordered_dense::map<std::string,int32_t> func_index;
        for(size_t i=0;i<func_order.size();++i)
            func_index.emplace(func_order[i],static_cast<int32_t>(i));

        auto &bpkgs=out.bytecode.GetPackages();
        auto &bsyms=out.bytecode.GetSymbols();
        auto &bnatives=out.bytecode.GetNativeImports();
        auto &benums=out.bytecode.GetEnums();

        for(size_t pi=0;pi<out.packages.size();++pi)
        {
            const Package &P=out.packages[pi];
            PackageEntry pe;
            pe.name=P.name;
            pe.symbol_begin=static_cast<uint32_t>(bsyms.size());

            auto add_sym=[&](const Symbol &s,SymbolKind kind,int32_t index)
            {
                SymbolEntry se;
                se.qualified_name=s.qualified_name;
                se.kind=kind;
                se.is_public=s.is_public;
                se.package_idx=static_cast<uint32_t>(pi);
                se.result_type=s.result_type;
                se.param_types=s.param_types;
                se.index=index;
                bsyms.push_back(std::move(se));
            };

            // 按名排序遍历，保证段表布局与序列化字节确定（与哈希迭代顺序无关）。
            std::vector<std::string> callable_names;
            callable_names.reserve(P.callables.size());
            for(const auto &kv:P.callables) callable_names.push_back(kv.first);
            std::sort(callable_names.begin(),callable_names.end());
            for(const auto &nm:callable_names)
            {
                const Symbol &s=P.callables.at(nm);
                if(s.kind==Symbol::Kind::Native)
                {
                    NativeImport ni;
                    ni.qualified_name=s.qualified_name;
                    ni.result_type=s.result_type;
                    ni.param_types=s.param_types;
                    const int32_t slot=static_cast<int32_t>(bnatives.size());
                    bnatives.push_back(std::move(ni));
                    add_sym(s,SymbolKind::Native,slot);
                }
                else
                {
                    auto fi=func_index.find(s.qualified_name);
                    add_sym(s,SymbolKind::Func,fi!=func_index.end()?fi->second:-1);
                }
            }

            std::vector<std::string> enum_names;
            enum_names.reserve(P.enums.size());
            for(const auto &kv:P.enums) enum_names.push_back(kv.first);
            std::sort(enum_names.begin(),enum_names.end());
            for(const auto &nm:enum_names)
            {
                const Symbol &s=P.enums.at(nm);
                EnumDef ed;
                ed.qualified_name=s.qualified_name;
                ed.underlying=s.result_type.kind;
                for(const auto &mv:s.enum_members)
                    ed.members.emplace_back(mv.first,mv.second);
                benums.push_back(std::move(ed));
                add_sym(s,SymbolKind::Enum,-1);
            }

            std::vector<std::string> global_names;
            global_names.reserve(P.globals.size());
            for(const auto &kv:P.globals) global_names.push_back(kv.first);
            std::sort(global_names.begin(),global_names.end());
            for(const auto &nm:global_names)
            {
                const Symbol &s=P.globals.at(nm);
                auto gi=global_index.find(s.qualified_name);
                add_sym(s,SymbolKind::Global,gi!=global_index.end()?gi->second:-1);
            }

            std::vector<std::string> struct_names;
            struct_names.reserve(P.structs.size());
            for(const auto &kv:P.structs) struct_names.push_back(kv.first);
            std::sort(struct_names.begin(),struct_names.end());
            for(const auto &nm:struct_names)
            {
                const Symbol &s=P.structs.at(nm);
                add_sym(s,SymbolKind::Struct,s.result_type.struct_id);   // index=全局 struct_id
            }

            pe.symbol_end=static_cast<uint32_t>(bsyms.size());
            bpkgs.push_back(std::move(pe));
        }

        return ok;
    }
}//namespace hgl::devil