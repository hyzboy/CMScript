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
        // ── AST 引用收集：遍历函数体，取出所有 CallExpr（阶段 2 单包解析）──
        void CollectCalls(const Expr *e,std::vector<const CallExpr *> &out)
        {
            if(!e) return;
            if(auto c=dynamic_cast<const CallExpr *>(e))
            {
                out.push_back(c);
                for(const auto &a:c->GetArgs()) CollectCalls(a.get(),out);
                return;
            }
            if(auto u=dynamic_cast<const UnaryExpr *>(e)){ CollectCalls(u->GetExpr(),out); return; }
            if(auto b=dynamic_cast<const BinaryExpr *>(e)){ CollectCalls(b->GetLeft(),out); CollectCalls(b->GetRight(),out); return; }
            if(auto a=dynamic_cast<const AssignExpr *>(e)){ CollectCalls(a->GetValue(),out); return; }
            if(auto c=dynamic_cast<const CastExpr *>(e)){ CollectCalls(c->GetValue(),out); return; }
            // Literal / EnumValue / Identifier：无调用子节点
        }

        void CollectCalls(const Stmt *s,std::vector<const CallExpr *> &out)
        {
            if(!s) return;
            if(auto b=dynamic_cast<const BlockStmt *>(s)){ for(const auto &st:b->GetStatements()) CollectCalls(st.get(),out); return; }
            if(auto v=dynamic_cast<const VarDeclStmt *>(s)){ if(v->HasInit()) CollectCalls(v->GetInit(),out); return; }
            if(auto a=dynamic_cast<const AssignStmt *>(s)){ CollectCalls(a->GetValue(),out); return; }
            if(auto e=dynamic_cast<const ExprStmt *>(s)){ CollectCalls(e->GetExpr(),out); return; }
            if(auto r=dynamic_cast<const ReturnStmt *>(s)){ if(r->HasExpr()) CollectCalls(r->GetExpr(),out); return; }
            if(auto i=dynamic_cast<const IfStmt *>(s)){ CollectCalls(i->GetCond(),out); CollectCalls(i->GetThen(),out); CollectCalls(i->GetElse(),out); return; }
            if(auto w=dynamic_cast<const WhileStmt *>(s)){ CollectCalls(w->GetCond(),out); CollectCalls(w->GetBody(),out); return; }
            if(auto d=dynamic_cast<const DoWhileStmt *>(s)){ CollectCalls(d->GetBody(),out); CollectCalls(d->GetCond(),out); return; }
            if(auto f=dynamic_cast<const ForStmt *>(s)){ CollectCalls(f->GetInit(),out); CollectCalls(f->GetCond(),out); CollectCalls(f->GetPost(),out); CollectCalls(f->GetBody(),out); return; }
            if(auto sw=dynamic_cast<const SwitchStmt *>(s))
            {
                CollectCalls(sw->GetExpr(),out);
                for(const auto &c:sw->GetCases()){ CollectCalls(c.expr.get(),out); CollectCalls(c.block.get(),out); }
                CollectCalls(sw->GetDefault(),out);
                return;
            }
            // Goto / Label / Break / Continue / EnumDecl：无调用子节点
        }

        const char *KindName(Symbol::Kind k)
        {
            switch(k)
            {
                case Symbol::Kind::Func:   return "function";
                case Symbol::Kind::Native: return "native";
                case Symbol::Kind::Enum:   return "enum";
                case Symbol::Kind::Global: return "global";
            }
            return "symbol";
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
        auto it=p->globals.find(name);
        return it==p->globals.end()?nullptr:&it->second;
    }

    void Program::Clear()
    {
        packages.clear();
        bytecode.Clear();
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
        module->SetUseBytecode(false);   // 两段式：AddSource 只解析收集，Build 再发射字节码

        if(!ParseScript(module.get(),src,len))
        {
            Diagnostic d;
            d.message="syntax error in "+fname;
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

        if(sources_.empty())
        {
            Diagnostic d; d.message="BuildProgram requires at least one source"; diagnostics_.push_back(std::move(d));
            return false;
        }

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
                s.result_type=f->return_type;
                s.loc=f->loc;
                for(const auto &p:f->params) s.param_types.push_back(p.type);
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
                s.result_type=nd.return_type;
                s.loc=nd.loc;
                for(const auto &p:nd.params) s.param_types.push_back(p.first);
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
                add_symbol(P.enums,std::move(s));
            }
        }

        // ── 2. 引用解析：函数体内每个调用目标须在本包可调用命名空间内 ──
        // （跨包 public+import 门禁与限定名补全在阶段 3 接入；此阶段为单包语义。）
        for(size_t si=0;si<sources_.size();++si)
        {
            Module *m=sources_[si].get();
            const std::string pkg=m->GetPackageName();
            const Package *P=out.FindPackage(pkg);
            if(!P) continue;

            for(const auto &kv:m->GetScriptFuncs())
            {
                Func *f=kv.second;
                std::vector<const CallExpr *> calls;
                CollectCalls(f->body.get(),calls);
                for(const CallExpr *c:calls)
                {
                    const std::string &target=c->GetName();
                    if(!P->FindCallable(target))
                        add_diag("unresolved reference '"+pkg+"::"+target+"'",pkg,pkg+"::"+target,f->loc);
                }
            }
        }

        if(!ok)
            return false;   // 语义错误：不发射字节码

        // ── 3. 发射字节码（沿用既有 v2 函数体编码）──
        for(size_t si=0;si<sources_.size();++si)
        {
            Module *m=sources_[si].get();
            const std::string pkg=m->GetPackageName();
            BytecodeBuilder builder(m,&out.bytecode);
            for(const auto &kv:m->GetScriptFuncs())
            {
                // 函数表以限定名 pkg::name 为键，避免跨包同名碰撞（调用操作数的限定化在阶段 5）。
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

        return ok;
    }
}//namespace hgl::devil