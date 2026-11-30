// DevilCompilerTests —— 两段式编译器（阶段 2：单包符号模型）验收。
// 正例：AddSource+BuildProgram 成功且符号/可见性/限定名/字节码正确；
// 反例：零源、语法错误、同包重名(func/native/enum/func-native)、未解析引用、自导入。
// 失败时进程返回非零。

#include <hgl/devil/DevilCompiler.h>
#include <iostream>
#include <string>
#include <initializer_list>

using namespace hgl::devil;

namespace
{
    int g_pass=0;
    int g_fail=0;

    void Report(bool ok,const char *kind,const char *name,const char *detail=nullptr)
    {
        if(ok)
        {
            ++g_pass;
            std::cout<<"[PASS] "<<kind<<": "<<name<<std::endl;
        }
        else
        {
            ++g_fail;
            std::cout<<"[FAIL] "<<kind<<": "<<name;
            if(detail) std::cout<<" ("<<detail<<")";
            std::cout<<std::endl;
        }
    }

    bool HasDiag(const Compiler &c,const char *substr)
    {
        for(const auto &d:c.GetDiagnostics())
            if(d.message.find(substr)!=std::string::npos) return true;
        return false;
    }

    // 期望 Build 成功/失败；失败时可校验诊断子串。
    void ExpectBuild(const char *name,std::initializer_list<const char *> srcs,bool expect_ok,const char *diag_substr=nullptr)
    {
        Compiler c;
        Program p;
        bool added=true;
        for(const char *s:srcs)
            if(!c.AddSource(s)){ added=false; break; }
        const bool built=added && c.BuildProgram(p);
        bool ok=(built==expect_ok);
        if(ok && !expect_ok && diag_substr) ok=HasDiag(c,diag_substr);
        Report(ok,"build",name,built?"built=true":"built=false");
    }

    bool HasStringConst(const BytecodeFunction *f,const char *s)
    {
        if(!f) return false;
        for(const auto &c:f->constants)
            if(c.type==TokenType::String && c.s==s) return true;
        return false;
    }

    bool HasIntConst(const BytecodeFunction *f,int32_t v)
    {
        if(!f) return false;
        for(const auto &c:f->constants)
            if(c.type==TokenType::Int && c.data.i==v) return true;
        return false;
    }
}//namespace

int main()
{
    // ── 正例：单包构建 + 符号/可见性/限定名 ──
    {
        Compiler c; Program p;
        const bool added=c.AddSource("package app; public int main(){ return 7; } int helper(){ return 1; }");
        const bool built=added && c.BuildProgram(p);
        Report(built,"build","single package");
        if(built)
        {
            Report(p.packages.size()==1,"symbol","one package");
            const Symbol *m=p.FindSymbol("app","main");
            Report(m && m->kind==Symbol::Kind::Func && m->is_public && m->result_type==TokenType::Int
                   && m->qualified_name=="app::main","symbol","public main qualified");
            const Symbol *h=p.FindSymbol("app","helper");
            Report(h && h->kind==Symbol::Kind::Func && !h->is_public,"symbol","package-private helper");
            Report(p.bytecode.GetFunction("app::main")!=nullptr,"bytecode","main emitted (qualified key)");
        }
    }

    // ── 正例：包内私有函数可被本包调用 ──
    ExpectBuild("private callable within package",
        {"package app; int helper(){ return 1; } public int main(){ return helper(); }"},true);

    // ── 正例：native 声明进入可调用命名空间，调用可解析 ──
    {
        Compiler c; Program p;
        const bool added=c.AddSource("package app; public native int print_int(int x); int main(){ print_int(3); return 0; }");
        const bool built=added && c.BuildProgram(p);
        Report(built,"build","native decl + call");
        if(built)
        {
            const Symbol *n=p.FindSymbol("app","print_int");
            Report(n && n->kind==Symbol::Kind::Native && n->is_public && n->param_types.size()==1,"symbol","native symbol");
        }
    }

    // ── 正例：枚举符号 ──
    {
        Compiler c; Program p;
        const bool added=c.AddSource("package app; public enum Color:int{ Red, Green=5 }; int main(){ return (int)Color.Green; }");
        const bool built=added && c.BuildProgram(p);
        Report(built,"build","enum decl");
        if(built)
        {
            const Symbol *e=p.FindSymbol("app","Color");
            Report(e && e->kind==Symbol::Kind::Enum && e->is_public && e->result_type==TokenType::Int,"symbol","enum symbol");
        }
    }

    // ── 正例：同包跨源相互引用（合并后解析）──
    ExpectBuild("mutual reference across sources",
        {"package app; int a(){ return b(); }","package app; int b(){ return 1; }"},true);

    // ── 正例：跨包同名允许（不同命名空间）──
    {
        Compiler c; Program p;
        const bool added=c.AddSource("package a; int f(){ return 1; }") && c.AddSource("package b; int f(){ return 2; }");
        const bool built=added && c.BuildProgram(p);
        Report(built,"build","cross-package same name allowed");
        if(built)
            Report(p.packages.size()==2 && p.FindSymbol("a","f") && p.FindSymbol("b","f"),"symbol","two packages each f");
    }

    // ── 反例：零源 Build 失败 ──
    {
        Compiler c; Program p;
        const bool built=c.BuildProgram(p);
        Report(!built && !c.GetDiagnostics().empty(),"negative","zero sources fails");
    }

    // ── 反例：语法错误（缺 package 头）AddSource 拒绝 ──
    {
        Compiler c;
        const bool added=c.AddSource("int main(){ return 0; }");
        Report(!added && !c.GetDiagnostics().empty(),"negative","missing package rejected");
    }

    // ── 反例：同包重名 ──
    ExpectBuild("duplicate function",{"package app; int f(){ return 1; }","package app; int f(){ return 2; }"},false,"duplicate function");
    ExpectBuild("duplicate native",{"package app; native int f(int x);","package app; native int f(int x);"},false,"duplicate native");
    ExpectBuild("function/native conflict",{"package app; int f(){ return 1; }","package app; native int f();"},false,"duplicate");
    ExpectBuild("duplicate enum",{"package app; enum E:int{ A };","package app; enum E:int{ B };"},false,"duplicate enum");

    // ── 反例：未解析引用 ──
    ExpectBuild("unresolved call",{"package app; int main(){ return missing(); }"},false,"unresolved reference");

    // ── 反例：自导入（前端在解析期即拒绝）──
    {
        Compiler c;
        const bool added=c.AddSource("package app; import app; int main(){ return 0; }");
        Report(!added && !c.GetDiagnostics().empty(),"negative","self import rejected");
    }

    // ── 阶段3：跨包前向引用（a 先加入，引用后加入的 b::f；解析顺序无关）──
    ExpectBuild("cross-package forward reference",
        {"package a; import b; public int main(){ return b::f(); }",
         "package b; public int f(){ return 5; }"},true);
    {
        Compiler c; Program p;
        c.AddSource("package a; import b; public int main(){ return b::f(); }");
        c.AddSource("package b; public int f(){ return 5; }");
        const bool built=c.BuildProgram(p);
        Report(built && HasStringConst(p.bytecode.GetFunction("a::main"),"b::f"),
               "bytecode","qualified call operand b::f");
    }

    // ── 阶段3：循环 import 允许（import 是门禁而非排序）──
    ExpectBuild("circular import",
        {"package a; import b; public int f(){ return b::g(); }",
         "package b; import a; public int g(){ return a::f(); }"},true);

    // ── 阶段3：跨包同名函数共存（限定名为键）──
    ExpectBuild("cross-package same name",
        {"package a; import b; public int main(){ return b::f(); } int f(){ return 1; }",
         "package b; public int f(){ return 2; }"},true);
    {
        Compiler c; Program p;
        c.AddSource("package a; import b; public int main(){ return b::f(); } int f(){ return 1; }");
        c.AddSource("package b; public int f(){ return 2; }");
        const bool built=c.BuildProgram(p);
        Report(built && p.bytecode.GetFunction("a::f") && p.bytecode.GetFunction("b::f"),
               "bytecode","same-name funcs keyed by package");
    }

    // ── 阶段3：跨包枚举 public+import，成员值链接期解析 ──
    {
        Compiler c; Program p;
        c.AddSource("package a; import b; public int main(){ return b::E.X; }");
        c.AddSource("package b; public enum E:int{ X=7 };");
        const bool built=c.BuildProgram(p);
        Report(built,"build","cross-package enum");
        Report(built && HasIntConst(p.bytecode.GetFunction("a::main"),7),
               "bytecode","cross-package enum member resolved to 7");
    }

    // ── 阶段3 反例：跨包非 public ──
    ExpectBuild("cross-package non-public call",
        {"package a; import b; public int main(){ return b::f(); }",
         "package b; int f(){ return 5; }"},false,"not public");

    // ── 阶段3 反例：public 但未 import ──
    ExpectBuild("cross-package missing import",
        {"package a; public int main(){ return b::f(); }",
         "package b; public int f(){ return 5; }"},false,"not imported");

    // ── 阶段3 反例：未知包 ──
    ExpectBuild("cross-package unknown package",
        {"package a; import b; public int main(){ return c::f(); }",
         "package b; public int f(){ return 5; }"},false,"unknown package");

    // ── 阶段3 反例：跨包枚举非 public ──
    ExpectBuild("cross-package non-public enum",
        {"package a; import b; public int main(){ return b::E.X; }",
         "package b; enum E:int{ X=7 };"},false,"not public");

    // ── 阶段3 反例：跨包枚举未知成员 ──
    ExpectBuild("cross-package unknown enum member",
        {"package a; import b; public int main(){ return b::E.Y; }",
         "package b; public enum E:int{ X=7 };"},false,"unknown enum member");

    std::cout<<"DevilCompilerTests: "<<g_pass<<" passed, "<<g_fail<<" failed"<<std::endl;
    return g_fail==0?0:1;
}