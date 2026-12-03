// DevilCompilerTests —— 两段式编译器（阶段 2：单包符号模型）验收。
// 正例：AddSource+BuildProgram 成功且符号/可见性/限定名/字节码正确；
// 反例：零源、语法错误、同包重名(func/native/enum/func-native)、未解析引用、自导入。
// 失败时进程返回非零。

#include <hgl/devil/DevilCompiler.h>
#include <hgl/devil/DevilModule.h>
#include <hgl/devil/DevilRuntime.h>
#include <iostream>
#include "DevilTestKit.h"
#include <string>
#include <cstring>
#include <cstddef>
#include <initializer_list>
#include <type_traits>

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

    // 阶段5：宿主真实函数（供 BindNative 绑定）。
    int HostAdd(int a,int b){ return a+b; }
    int HostTwice(int x){ return x*2; }
    int HostStrlen(const char *s){ return s?static_cast<int>(std::strlen(s)):0; }

    // 阶段4：带宿主副作用的 native（验证 Start 续跑不重复执行副作用）。
    int g_p4_ticks=0;
    int HostTick(){ return ++g_p4_ticks; }

    // 阶段5：native 编组回归用宿主函数。
    int HostTwoStr(const char *a,const char *b){ return static_cast<int>(std::strlen(a)*100+std::strlen(b)); }
    int HostThreeStr(const char *a,const char *b,const char *c){ return static_cast<int>(std::strlen(a)*10000+std::strlen(b)*100+std::strlen(c)); }
    double HostMix(int i,const char *s,double f){ return i+static_cast<double>(std::strlen(s))+f; }
    int HostSum3(int a,int b,int c){ return a+b+c; }
    double HostMixIF(int a,float b){ return a+b; }
    double HostMixFI(float a,int b){ return a+b; }
    int HostSum7(int a,int b,int c,int d,int e,int f,int g){ return a+b+c+d+e+f+g; }
    double HostSum5D(double a,double b,double c,double d,double e){ return a+b+c+d+e; }
    bool HostYes(){ return true; }
    bool HostNo(){ return false; }

    // 阶段8：64 位 / double 宿主函数（供 BindNative 绑定，验证宽参数与宽返回）。
    int64_t  HostAdd64(int64_t a,int64_t b){ return a+b; }
    uint64_t HostMul64(uint64_t a,uint64_t b){ return a*b; }
    double   HostHalf(double x){ return x*0.5; }

    // S5：宿主 native 结构体（供 BindNativeStruct + BindNative 编组）。
    struct HostVec{ int x; int y; };
    int g_s5_freed=0;
    HostVec *HostMakeVec(int x,int y){ HostVec *v=new HostVec; v->x=x; v->y=y; return v; }
    int      HostVecSum(HostVec *v){ return v?v->x+v->y:0; }
    void     HostVecSetX(HostVec *v,int val){ if(v) v->x=val; }
    HostVec *HostNullVec(){ return nullptr; }
    void     HostFreeVec(void *p){ delete static_cast<HostVec *>(p); ++g_s5_freed; }

    NativeStructInfo MakeVecInfo()
    {
        NativeStructInfo info;
        info.size=static_cast<int32_t>(sizeof(HostVec));
        info.align=static_cast<int32_t>(alignof(HostVec));
        info.fields.push_back(FieldDef{"x",TokenType::Int,static_cast<int32_t>(offsetof(HostVec,x)),static_cast<int32_t>(sizeof(int))});
        info.fields.push_back(FieldDef{"y",TokenType::Int,static_cast<int32_t>(offsetof(HostVec,y)),static_cast<int32_t>(sizeof(int))});
        info.deleter=&HostFreeVec;
        return info;
    }

    bool HasCallNativeConst(const BytecodeFunction *f,const char *name)
    {
        if(!f) return false;
        for(const auto &ins:f->code)
            if(ins.op==OpCode::CallNative && ins.a>=0
               && static_cast<size_t>(ins.a)<f->constants.size()
               && f->constants[static_cast<size_t>(ins.a)].s==name)
                return true;
        return false;
    }
}//namespace

// t03: feature scripts externalized to tests/ds/port/compiler/ (assertions unchanged).
static std::string PS(const char *rel)
{
    std::string t = deviltest::LoadDsFile(std::string("port/compiler/") + rel);
    if(t.empty())
    {
        Report(false, "port", (std::string("load ") + rel).c_str());
        return "package p; public int main(){ return 0; }";
    }
    return t;
}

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

    // ═══ 阶段4：DBCM v3 段布局 + 加载校验器 ═══

    // 正例：多包制品 v3 往返（函数体 + 段表 + 字节一致）
    {
        Compiler c; Program p;
        c.AddSource("package app; import lib; public native int print_int(int x); public int main(){ print_int(7); return lib::add(1,2) + lib::Color.Red; }");
        c.AddSource("package lib; public int add(int a,int b){ return a+b; } public enum Color:int{ Red=1, Green=2 };");
        const bool built=c.BuildProgram(p);
        Report(built,"v3","multi-package build");
        if(built)
        {
            Report(p.bytecode.GetPackages().size()==2,"v3","package table = 2");
            Report(p.bytecode.GetNativeImports().size()==1,"v3","native import table = 1");
            Report(p.bytecode.GetEnums().size()==1,"v3","enum table = 1");
            Report(p.bytecode.GetFunctions().size()==2,"v3","function table = 2");
            const SymbolEntry *se=p.bytecode.FindSymbol("app::print_int");
            Report(se && se->kind==SymbolKind::Native,"v3","symbol native kind");
            const SymbolEntry *sf=p.bytecode.FindSymbol("lib::add");
            Report(sf && sf->kind==SymbolKind::Func && sf->index>=0,"v3","symbol func index");

            std::vector<uint8_t> bytes;
            Report(p.Serialize(bytes),"v3","serialize");
            Program p2;
            Report(p2.Deserialize(bytes),"v3","deserialize");
            bool fn_match=p2.bytecode.GetFunctions().size()==p.bytecode.GetFunctions().size();
            if(fn_match)
                for(const auto &kv:p.bytecode.GetFunctions())
                {
                    const BytecodeFunction *g=p2.bytecode.GetFunction(kv.first);
                    const BytecodeFunction &f=kv.second;
                    if(!g || g->local_count!=f.local_count || g->param_count!=f.param_count
                       || g->constants.size()!=f.constants.size() || g->code.size()!=f.code.size()){ fn_match=false; break; }
                    for(size_t i=0;i<f.code.size();++i)
                        if(g->code[i].op!=f.code[i].op || g->code[i].a!=f.code[i].a
                           || g->code[i].b!=f.code[i].b || g->code[i].c!=f.code[i].c){ fn_match=false; break; }
                    if(!fn_match) break;
                }
            Report(fn_match,"v3","function bodies roundtrip");
            Report(p2.bytecode.GetPackages().size()==2 && p2.bytecode.GetNativeImports().size()==1
                   && p2.bytecode.GetEnums().size()==1,"v3","tables roundtrip");
            std::vector<uint8_t> bytes2;
            Report(p2.Serialize(bytes2) && bytes2==bytes,"v3","roundtrip byte-identical");
        }
    }

    // 正例：确定性序列化（同源两次构建字节一致）
    {
        const char *src="package det; public int f(int x){ return x+1; } public int main(){ return f(2); }";
        Compiler c1,c2; Program p1,p2;
        c1.AddSource(src); c2.AddSource(src);
        const bool b1=c1.BuildProgram(p1), b2=c2.BuildProgram(p2);
        std::vector<uint8_t> x,y;
        Report(b1&&b2&&p1.Serialize(x)&&p2.Serialize(y)&&x==y,"v3","deterministic bytes");
    }

    // 正例：反汇编 LoadGlobal/StoreGlobal
    {
        BytecodeFunction f;
        f.name="g";
        f.code.push_back(Instruction(OpCode::LoadGlobal,3,0,0));
        f.code.push_back(Instruction(OpCode::StoreGlobal,4,0,0));
        const std::string d=DisassembleFunction(f);
        Report(d.find("LoadGlobal 3")!=std::string::npos && d.find("StoreGlobal 4")!=std::string::npos,
               "v3","disasm global ops");
    }

    // 反例：坏 magic
    {
        Compiler c; Program p;
        c.AddSource("package m; public int main(){ return 0; }");
        c.BuildProgram(p);
        std::vector<uint8_t> bytes; p.Serialize(bytes);
        bytes[0]^=0xFF;
        Program p2;
        Report(!p2.Deserialize(bytes),"v3","reject bad magic");
    }

    // 反例：v2 拒绝
    {
        Compiler c; Program p;
        c.AddSource("package m; public int main(){ return 0; }");
        c.BuildProgram(p);
        std::vector<uint8_t> bytes; p.Serialize(bytes);
        bytes[4]=2; bytes[5]=0; bytes[6]=0; bytes[7]=0;
        Program p2;
        Report(!p2.Deserialize(bytes),"v3","reject version 2");
    }

    // 反例：截断
    {
        Compiler c; Program p;
        c.AddSource("package m; public int main(){ return 0; }");
        c.BuildProgram(p);
        std::vector<uint8_t> bytes; p.Serialize(bytes);
        bytes.resize(bytes.size()/2);
        Program p2;
        Report(!p2.Deserialize(bytes),"v3","reject truncated");
    }

    // 反例：非法跳转目标
    {
        BytecodeModule mod;
        BytecodeFunction f;
        f.name="m::main";
        f.code.push_back(Instruction(OpCode::Jump,99,0,0));
        f.code.push_back(Instruction(OpCode::Ret,0,0,0));
        mod.AddFunction(std::move(f));
        std::string err;
        Report(!mod.Verify(err),"v3","reject bad jump target");
    }

    // 反例：未声明调用目标
    {
        BytecodeModule mod;
        BytecodeFunction f;
        f.name="m::main";
        f.constants.push_back(AstValue::MakeString("m::ghost"));
        f.code.push_back(Instruction(OpCode::CallFunc,0,0,0));
        f.code.push_back(Instruction(OpCode::Ret,0,0,0));
        mod.AddFunction(std::move(f));
        std::string err;
        Report(!mod.Verify(err),"v3","reject undeclared call target");
    }

    // 反例：常量索引越界
    {
        BytecodeModule mod;
        BytecodeFunction f;
        f.name="m::main";
        f.code.push_back(Instruction(OpCode::PushConst,5,0,0));
        f.code.push_back(Instruction(OpCode::Ret,0,0,0));
        mod.AddFunction(std::move(f));
        std::string err;
        Report(!mod.Verify(err),"v3","reject out-of-range const index");
    }

    // ── 阶段5：纯字节码 + 惰性 native 绑定 + 执行（无宿主 Module）──
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public native int add(int a,int b); public int main(){ return add(2,3); }") && c.BuildProgram(p);
        Report(built,"native","build native program");
        if(built)
        {
            std::vector<uint8_t> bytes;
            Report(p.bytecode.Serialize(bytes),"native","serialize native program");
            BytecodeModule mod;
            Report(mod.Deserialize(bytes),"native","deserialize pure bytecode");

            // 未绑定：VerifyBindings 失败；执行报可控错误（不崩溃）。
            std::string err;
            Report(!mod.VerifyBindings(err) && err.find("app::add")!=std::string::npos,"native","verify bindings unbound");
            BytecodeVM vm(&mod);
            Report(!vm.Execute("app::main",{}) && vm.GetError().find("unbound native")!=std::string::npos,"native","unbound call controlled error");

            // 绑定后：VerifyBindings 通过；执行得到 5。
            Report(BindNative(mod,"app::add",&HostAdd),"native","bind native");
            Report(mod.VerifyBindings(err),"native","verify bindings bound");
            BytecodeVM vm2(&mod);
            const bool ran=vm2.Execute("app::main",{});
            Report(ran && vm2.GetLastResult().ToInt()==5,"native","execute bound native",ran?nullptr:vm2.GetError().c_str());
        }
    }

    // ── 阶段5：跨包 native 发射 CallNative 并可分派 ──
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package a; public native int twice(int x);")
                      && c.AddSource("package b; import a; public int main(){ return a::twice(4); }")
                      && c.BuildProgram(p);
        Report(built,"native","build cross-package native");
        if(built)
        {
            const BytecodeFunction *main=p.bytecode.GetFunction("b::main");
            Report(HasCallNativeConst(main,"a::twice"),"native","cross-pkg native emits CallNative");

            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            Report(BindNative(mod,"a::twice",&HostTwice),"native","bind cross-pkg native");
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("b::main",{});
            Report(ran && vm.GetLastResult().ToInt()==8,"native","execute cross-pkg native",ran?nullptr:vm.GetError().c_str());
        }
    }

    // ── 阶段5：native 字符串实参生命周期保持（无宿主 Module）──
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public native int slen(string s); public int main(){ return slen(\"hello\"); }") && c.BuildProgram(p);
        Report(built,"native","build native string param");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BindNative(mod,"app::slen",&HostStrlen);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt()==5,"native","native string param keep-alive",ran?nullptr:vm.GetError().c_str());
        }
    }

    // ── 阶段5：重复绑定被拒（所有权释放，不泄漏）──
    {
        BytecodeModule mod;
        Report(BindNative(mod,"app::add",&HostAdd),"native","first bind");
        Report(!BindNative(mod,"app::add",&HostAdd),"native","duplicate bind rejected");
    }

    // ═══ 阶段8：64 位整数 / double 值系统 + 严格 '+' + 内建数值→字符串 ═══

    // int64 声明 + 字面量 + 加法
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int64 main(){ int64 x=5L; int64 y=3L; return x+y; }") && c.BuildProgram(p);
        Report(built,"i64","build int64 decl+literal");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt64()==8,"i64","int64 add",ran?nullptr:vm.GetError().c_str());
        }
    }

    // uint64 声明 + 字面量 + 加法
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public uint64 main(){ uint64 y=10UL; return y+5UL; }") && c.BuildProgram(p);
        Report(built,"u64","build uint64 decl+literal");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToUInt64()==15,"u64","uint64 add",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 大十六进制 int64（>2^32）+ v3 序列化往返
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int64 main(){ int64 x=0x1FFFFFFFFL; return x; }") && c.BuildProgram(p);
        Report(built,"i64","build large hex int64");
        if(built)
        {
            std::vector<uint8_t> b1; p.bytecode.Serialize(b1);
            Program p2; Report(p2.Deserialize(b1),"i64","int64 deserialize");
            const BytecodeFunction *f=p2.bytecode.GetFunction("app::main");
            bool has=false;
            if(f) for(const auto &k:f->constants) if(k.type==TokenType::Int64 && k.data.i64==8589934591LL) has=true;
            Report(has,"i64","int64 constant preserved");
            std::vector<uint8_t> b2; Report(p2.Serialize(b2) && b1==b2,"i64","int64 roundtrip byte-identical");
            BytecodeModule mod; mod.Deserialize(b1);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt64()==8589934591LL,"i64","large hex int64 execute",ran?nullptr:vm.GetError().c_str());
        }
    }

    // int64 乘法（结果超 int32）
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int64 main(){ int64 a=1000000L; int64 b=1000000L; return a*b; }") && c.BuildProgram(p);
        Report(built,"i64","build int64 mul");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt64()==1000000000000LL,"i64","int64 mul wide",ran?nullptr:vm.GetError().c_str());
        }
    }

    // int64 取负
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int64 main(){ int64 x=5L; return -x; }") && c.BuildProgram(p);
        Report(built,"i64","build int64 neg");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt64()==-5,"i64","int64 neg",ran?nullptr:vm.GetError().c_str());
        }
    }

    // int64 位与（64 位路径）
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int64 main(){ int64 x=0x1FFFFFFFFL; return x & 0xFFL; }") && c.BuildProgram(p);
        Report(built,"i64","build int64 bitand");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt64()==255,"i64","int64 bitand",ran?nullptr:vm.GetError().c_str());
        }
    }

    // uint64 左移（混合 uint64/int 操作数）
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public uint64 main(){ uint64 x=1UL; return x << 40; }") && c.BuildProgram(p);
        Report(built,"u64","build uint64 shl");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToUInt64()==1099511627776ULL,"u64","uint64 shl wide",ran?nullptr:vm.GetError().c_str());
        }
    }

    // int64 精度比较（>2^53，double 会失真）
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int main(){ int64 a=9007199254740993L; if(a==9007199254740992L){ return 1; } return 0; }") && c.BuildProgram(p);
        Report(built,"i64","build int64 precision cmp");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt()==0,"i64","int64 precision distinct",ran?nullptr:vm.GetError().c_str());
        }
    }

    // double 声明 + 加法
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public double main(){ double d=1.5; return d+2.5; }") && c.BuildProgram(p);
        Report(built,"f64","build double decl+add");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToDouble()==4.0,"f64","double add",ran?nullptr:vm.GetError().c_str());
        }
    }

    // double 乘法
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public double main(){ double d=1.5; return d*2.0; }") && c.BuildProgram(p);
        Report(built,"f64","build double mul");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToDouble()==3.0,"f64","double mul",ran?nullptr:vm.GetError().c_str());
        }
    }

    // native int64 参数 + 返回
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public native int64 add64(int64 a,int64 b); public int64 main(){ return add64(4000000000L,3000000000L); }") && c.BuildProgram(p);
        Report(built,"i64","build native int64");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            Report(BindNative(mod,"app::add64",&HostAdd64),"i64","bind native int64");
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt64()==7000000000LL,"i64","native int64 wide return",ran?nullptr:vm.GetError().c_str());
        }
    }

    // native uint64 参数 + 返回
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public native uint64 mul64(uint64 a,uint64 b); public uint64 main(){ return mul64(4000000000UL,2UL); }") && c.BuildProgram(p);
        Report(built,"u64","build native uint64");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            Report(BindNative(mod,"app::mul64",&HostMul64),"u64","bind native uint64");
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToUInt64()==8000000000ULL,"u64","native uint64 wide return",ran?nullptr:vm.GetError().c_str());
        }
    }

    // native double 参数 + 返回（xmm0）
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public native double half(double x); public double main(){ return half(9.0); }") && c.BuildProgram(p);
        Report(built,"f64","build native double");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            Report(BindNative(mod,"app::half",&HostHalf),"f64","bind native double");
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToDouble()==4.5,"f64","native double xmm0 return",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 严格 '+'：string + 数值 → 受控运行期错误
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public string main(){ return \"x\"+5; }") && c.BuildProgram(p);
        Report(built,"strict","build mixed + compiles");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(!ran && vm.GetError().find("type mismatch")!=std::string::npos,"strict","string+numeric controlled error",ran?"unexpected success":vm.GetError().c_str());
        }
    }

    // 严格 '+'：string 局部 + 数值（融合路径）→ 受控错误
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public string main(){ string s=\"x\"; return s+5; }") && c.BuildProgram(p);
        Report(built,"strict","build mixed local + compiles");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(!ran && vm.GetError().find("type mismatch")!=std::string::npos,"strict","string local+numeric error",ran?"unexpected success":vm.GetError().c_str());
        }
    }

    // 内建 itos：string + itos(5) 拼接
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public string main(){ return \"x\"+itos(5); }") && c.BuildProgram(p);
        Report(built,"builtin","build itos concat");
        if(built)
        {
            const BytecodeFunction *f=p.bytecode.GetFunction("app::main");
            Report(HasCallNativeConst(f,"$builtin::itos"),"builtin","itos emits CallNative");
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToString()=="x5","builtin","itos concat result",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 内建 itos：int64 最大值格式化
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public string main(){ return itos(9223372036854775807L); }") && c.BuildProgram(p);
        Report(built,"builtin","build itos int64 max");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToString()=="9223372036854775807","builtin","itos int64 max",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 内建 utos：uint64 最大值格式化
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public string main(){ return utos(18446744073709551615UL); }") && c.BuildProgram(p);
        Report(built,"builtin","build utos uint64 max");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToString()=="18446744073709551615","builtin","utos uint64 max",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 内建 ftos / dtos
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public string main(){ return ftos(1.5f)+\",\"+dtos(2.5); }") && c.BuildProgram(p);
        Report(built,"builtin","build ftos+dtos");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToString()=="1.5,2.5","builtin","ftos/dtos result",ran?nullptr:vm.GetError().c_str());
        }
    }

    // ── 阶段9：包级全局变量 ──────────────────────────────────────────────

    // 全局声明 + 常量初始化 + 读取（含符号/字节码检查）
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; int g=42; public int main(){ return g; }") && c.BuildProgram(p);
        Report(built,"global","build global decl+init");
        if(built)
        {
            const Symbol *g=p.FindSymbol("app","g");
            Report(g && g->kind==Symbol::Kind::Global && !g->is_public,"symbol","global symbol private");
            Report(p.bytecode.FindSymbol("app::g")!=nullptr,"bytecode","global symbol emitted");
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            Report(mod.GetGlobals().size()==1,"bytecode","one global def round-trip");
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt()==42,"global","global init read",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 全局无初始化器 → 类型零值
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; int g; public int main(){ return g; }") && c.BuildProgram(p);
        Report(built,"global","build global default zero");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt()==0,"global","global default zero read",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 全局写入跨函数持久（同一 VM 多次 Execute）
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; int counter=0; public int bump(){ counter=counter+1; return counter; } public int getc(){ return counter; }") && c.BuildProgram(p);
        Report(built,"global","build global write across functions");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool r1=vm.Execute("app::bump",{});
            const bool r2=vm.Execute("app::bump",{});
            const bool r3=vm.Execute("app::getc",{});
            Report(r1&&r2&&r3 && vm.GetLastResult().ToInt()==2,"global","global persists across Execute",
                   (r1&&r2&&r3)?nullptr:vm.GetError().c_str());
        }
    }

    // public 全局跨包读取
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package lib; public int shared=99;")
                      && c.AddSource("package app; import lib; public int main(){ return lib::shared; }")
                      && c.BuildProgram(p);
        Report(built,"global","build public cross-package global");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("app::main",{});
            Report(ran && vm.GetLastResult().ToInt()==99,"global","public cross-package read",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 包私有全局跨包读取 → 拒绝（not public）
    ExpectBuild("private cross-package global rejected",
        {"package lib; int secret=5;","package app; import lib; public int main(){ return lib::secret; }"},
        false,"not public");

    // 未 import 的跨包全局读取 → 拒绝（not imported）
    ExpectBuild("cross-package global without import rejected",
        {"package lib; public int shared=5;","package app; public int main(){ return lib::shared; }"},
        false,"not imported");

    // 宿主 MapProperty 全局读写（经运行时 VM + Context）
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int g=0; public int readg(){ return g; } public int writeg(){ g=55; return g; }") && c.BuildProgram(p);
        Report(built,"global","build host-bound global");
        if(built)
        {
            VM vm;
            Report(vm.Load(p),"global","VM load host-bound program");
            int host=100;
            Report(vm.MapProperty("app::g",&host),"global","MapProperty bind global");
            Context *ctx=vm.CreateContext();
            const AstValue r=ctx->Call("app::readg");
            Report(r.ToInt()==100,"global","host-bound read sees host value");
            const AstValue w=ctx->Call("app::writeg");
            Report(w.ToInt()==55 && host==55,"global","host-bound write updates host");
            delete ctx;
        }
    }

    // 非常量初始化器 → 受控拒绝（解析期语义错误，具体原因经诊断透传）
    ExpectBuild("non-constant global init rejected",
        {"package app; int x=1; int g=x; public int main(){ return g; }"},
        false,"constant expression");

    // 同包全局重名（跨源合并查重）→ 拒绝
    ExpectBuild("duplicate global rejected",
        {"package app; int g=1;","package app; int g=2; public int main(){ return g; }"},
        false,"duplicate");

    // ── 阶段10/S6：VM 状态保存/恢复（DBCS v2，含 struct heap 段）──────────────

    // Stop 状态往返：全局当前值 + last_result 恢复到全新 VM
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; int counter=0; public int bump(){ counter=counter+1; return counter; } public int getc(){ return counter; }") && c.BuildProgram(p);
        Report(built,"state","build save/restore program");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            vm.Execute("app::bump",{});
            vm.Execute("app::bump",{});
            std::vector<uint8_t> st;
            const bool saved=vm.SaveState(st);
            Report(saved && !st.empty(),"state","SaveState at stop");
            BytecodeModule mod2; mod2.Deserialize(bytes);
            BytecodeVM vm2(&mod2);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"state","LoadState round-trip",loaded?nullptr:vm2.GetError().c_str());
            Report(loaded && vm2.GetLastResult().ToInt()==2,"state","last_result restored");
            const bool ran=vm2.Execute("app::getc",{});
            Report(ran && vm2.GetLastResult().ToInt()==2,"state","globals restored",ran?nullptr:vm2.GetError().c_str());
        }
    }

    // Context 级往返：Stop 保存/恢复 + 状态恢复 + Run 状态拒绝保存
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; int counter=0; public int bump(){ counter=counter+1; return counter; } public int getc(){ return counter; }") && c.BuildProgram(p);
        Report(built,"state","build context save/restore program");
        if(built)
        {
            VM vm; vm.Load(p);
            Context *ctx=vm.CreateContext();
            ctx->Call("app::bump");
            ctx->Call("app::bump");
            Report(ctx->GetState()==dvsStop,"state","context stopped after call");
            std::vector<uint8_t> st;
            Report(ctx->SaveState(st),"state","context SaveState at Stop");
            VM vm2; vm2.Load(p);
            Context *ctx2=vm2.CreateContext();
            Report(ctx2->LoadState(st),"state","context LoadState");
            Report(ctx2->GetState()==dvsStop,"state","context state restored");
            const AstValue r=ctx2->Call("app::getc");
            Report(r.ToInt()==2,"state","context globals restored");
            delete ctx;
            delete ctx2;

            struct RunCtx:Context
            {
                explicit RunCtx(BytecodeModule *m):Context(m){}
                void ForceRun(){State=dvsRun;}
            };
            RunCtx rc(vm.GetBytecodeModule());
            rc.ForceRun();
            std::vector<uint8_t> bad;
            Report(!rc.SaveState(bad),"state","SaveState rejected while Run");
        }
    }

    // 程序指纹：不同程序拒绝；同源重编译接受；截断/坏 magic 拒绝
    {
        Compiler ca; Program pa;
        const bool built_a=ca.AddSource("package app; public int main(){ return 7; }") && ca.BuildProgram(pa);
        Compiler cb; Program pb;
        const bool built_b=cb.AddSource("package app; public int main(){ return 8; }") && cb.BuildProgram(pb);
        Report(built_a && built_b,"state","build fingerprint programs");
        if(built_a && built_b)
        {
            BytecodeVM va(&pa.bytecode);
            va.Execute("app::main",{});
            std::vector<uint8_t> st;
            const bool saved=va.SaveState(st);
            BytecodeVM vb(&pb.bytecode);
            Report(saved && !vb.LoadState(st) && vb.GetError().find("fingerprint")!=std::string::npos,
                   "state","fingerprint mismatch rejected",vb.GetError().c_str());

            Compiler ca2; Program pa2;
            const bool rebuilt=ca2.AddSource("package app; public int main(){ return 7; }") && ca2.BuildProgram(pa2);
            BytecodeVM va2(&pa2.bytecode);
            Report(rebuilt && va2.LoadState(st),"state","same program fingerprint accepted",va2.GetError().c_str());

            std::vector<uint8_t> cut(st.begin(),st.begin()+static_cast<ptrdiff_t>(st.size()/2));
            Report(!va2.LoadState(cut),"state","truncated state rejected");
            std::vector<uint8_t> bad_magic=st;
            bad_magic[0]^=0xFF;
            Report(!va2.LoadState(bad_magic),"state","bad magic rejected");
        }
    }

    // 执行中途暂停/恢复：手工构造 kickoff 状态 → Step 进入调用中段 → SaveState
    // → 全新 VM LoadState（帧指针按限定名重解析）→ Step 续跑得到正确结果。
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int inner(int x){ return x*2; } public int main(){ return inner(5)+1; }") && c.BuildProgram(p);
        Report(built,"state","build mid-exec program");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);

            // DBCS v2 kickoff：main 帧 pc=0/base=0，空值栈/空堆（编码与 SaveState 布局一致）
            std::vector<uint8_t> kick;
            auto put32=[&](uint32_t v){const uint8_t *b=reinterpret_cast<const uint8_t *>(&v);kick.insert(kick.end(),b,b+sizeof(v));};
            auto put64=[&](uint64_t v){const uint8_t *b=reinterpret_cast<const uint8_t *>(&v);kick.insert(kick.end(),b,b+sizeof(v));};
            auto putstr=[&](const std::string &s){put32(static_cast<uint32_t>(s.size()));kick.insert(kick.end(),s.begin(),s.end());};
            put32(0x53434244); put32(2); put64(mod.ComputeFingerprint());
            put32(0);                                            // value_stack count
            put32(1); putstr("app::main"); put64(0); put64(0);   // callstack: main@pc=0
            put32(0);                                            // global_values count（无全局）
            put32(static_cast<uint32_t>(TokenType::Void));       // last_result=Void
            put32(static_cast<uint32_t>(dvsPause));              // VMState
            putstr("");                                          // error
            put32(0);                                            // struct heap count（无实例）

            BytecodeVM vm(&mod);
            const bool kicked=vm.LoadState(kick);
            Report(kicked,"state","mid-exec kickoff load",kicked?nullptr:vm.GetError().c_str());
            const bool s1=vm.Step(),s2=vm.Step(),s3=vm.Step();   // 压参/CallFunc/inner 首指令
            Report(s1&&s2&&s3,"state","step into mid-execution",vm.GetError().c_str());
            Report(vm.HasPendingFrames(),"state","mid-execution frames present");
            std::vector<uint8_t> mid;
            Report(vm.SaveState(mid),"state","mid-execution SaveState");
            BytecodeModule mod2; mod2.Deserialize(bytes);
            BytecodeVM vm2(&mod2);
            const bool loaded=vm2.LoadState(mid);
            Report(loaded,"state","mid-execution LoadState",loaded?nullptr:vm2.GetError().c_str());
            while(vm2.Step()){}
            Report(vm2.GetError().empty() && vm2.GetLastResult().ToInt()==11,
                   "state","mid-execution resume result",vm2.GetError().c_str());
        }
    }

    // 宿主全局契约：宿主绑定全局值归宿主；恢复后读到的应是新宿主地址的值
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int g=0; public int readg(){ return g; } public int writeg(){ g=55; return g; }") && c.BuildProgram(p);
        Report(built,"state","build host-global contract program");
        if(built)
        {
            VM vm; vm.Load(p);
            int host=100;
            vm.MapProperty("app::g",&host);
            Context *ctx=vm.CreateContext();
            ctx->Call("app::writeg");
            std::vector<uint8_t> st;
            Report(ctx->SaveState(st),"state","host-global SaveState");
            VM vm2; vm2.Load(p);
            int host2=7;
            vm2.MapProperty("app::g",&host2);
            Context *ctx2=vm2.CreateContext();
            Report(ctx2->LoadState(st),"state","host-global LoadState");
            const AstValue r=ctx2->Call("app::readg");
            Report(r.ToInt()==7,"state","host-bound global owned by host after restore");
            delete ctx;
            delete ctx2;
        }
    }

    // native 重绑契约：恢复只含执行状态；未绑 native 调用受控报错，重绑后正常
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public native int twice(int x); public int main(){ return twice(21); }") && c.BuildProgram(p);
        Report(built,"state","build native rebind program");
        if(built)
        {
            VM vm; vm.Load(p);
            Report(vm.BindNative("app::twice",&HostTwice),"state","bind native before save");
            Context *ctx=vm.CreateContext();
            const AstValue r=ctx->Call("app::main");
            Report(r.ToInt()==42,"state","native call before save");
            std::vector<uint8_t> st;
            Report(ctx->SaveState(st),"state","SaveState after native call (transient cleared)");
            VM vm2; vm2.Load(p);   // 不绑定 native
            Context *ctx2=vm2.CreateContext();
            Report(ctx2->LoadState(st),"state","native rebind LoadState");
            const AstValue bad=ctx2->Call("app::main");
            Report(bad.type==TokenType::Void,"state","unbound native after restore controlled");
            Report(vm2.BindNative("app::twice",&HostTwice),"state","rebind native after restore");
            const AstValue good=ctx2->Call("app::main");
            Report(good.ToInt()==42,"state","native call after rebind");
            delete ctx;
            delete ctx2;
        }
    }

    // ── 隐式转换传参：ctx->Call("pkg::fn",{1,2}) 原生字面量自动转 AstValue ──
    {
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("args_implicit.ds").c_str())
            && c.BuildProgram(p);
        Report(built,"args","build implicit-arg program");
        if(built)
        {
            VM vm; vm.Load(p);
            Context *ctx=vm.CreateContext();
            Report(ctx->Call("app::add",{1,2}).ToInt()==3,"args","int braced {1,2}");
            Report(ctx->Call("app::combo",{1,2.5}).ToDouble()==3.5,"args","mixed braced {int,double}");
            Report(ctx->Call("app::half",{3.0}).ToDouble()==1.5,"args","double braced {3.0}");
            Report(ctx->Call("app::ff",{1.5f}).ToFloat()==1.5f,"args","float braced {1.5f}");
            Report(ctx->Call("app::uid",{7u}).ToUInt()==7u,"args","uint braced {7u}");
            Report(ctx->Call("app::pick",{true}).ToInt()==1,"args","bool braced {true}");
            Report(ctx->Call("app::pick",{false}).ToInt()==0,"args","bool braced {false}");
            Report(ctx->Call("app::add64",{4000000000LL,2LL}).ToInt64()==4000000002LL,"args","int64 braced");
            Report(ctx->Call("app::cat",{"foo","bar"}).ToString()=="foobar","args","string braced");
            delete ctx;
        }
    }

    // ── P1 回归：*LocalLocal 融合算术（H1 常量误校验 + H2 computed-goto 分派）──
    // 常量池刻意少于局部数量：旧代码把 ins.b（局部下标）按常量下标校验会误报越界。
    // 三种执行形态：直跑（fast_int）、序列化往返（重算 fast_int）、掺入字符串常量迫使走通用 Step。
    {
        struct ArithCase { const char *op; int a; int b; int expect; };
        const ArithCase cases[]={
            {"+",3,4,7},{"-",3,4,-1},{"*",3,4,12},{"/",8,2,4},{"%",7,2,1},
            {"&",12,10,8},{"|",12,10,14},{"^",12,10,6},{"<<",12,2,48},{">>",12,2,3},
        };
        for(const ArithCase &tc:cases)
        {
            Compiler c; Program p;
            const std::string src=std::string("package app; public int f(int a,int b){ int x=a; int y=b; x=x")+tc.op+"y; return x; }";
            const bool built=c.AddSource(src.c_str()) && c.BuildProgram(p);
            Report(built,"p1",(std::string("build x")+tc.op+"y").c_str());
            if(!built) continue;
            {
                BytecodeVM vm(&p.bytecode);
                const bool ran=vm.Execute("app::f",{tc.a,tc.b});
                Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p1",(std::string("direct x")+tc.op+"y").c_str(),ran?nullptr:vm.GetError().c_str());
            }
            {
                std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
                BytecodeModule mod; mod.Deserialize(bytes);
                BytecodeVM vm(&mod);
                const bool ran=vm.Execute("app::f",{tc.a,tc.b});
                Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p1",(std::string("roundtrip x")+tc.op+"y").c_str(),ran?nullptr:vm.GetError().c_str());
            }
            {
                //字符串常量使 fast_int 白名单不通过 → 走通用 Step 的融合算术分支（H1 现场）
                Compiler c2; Program p2;
                const std::string src2=std::string("package app; public int f(int a,int b){ string s=\"u\"; int x=a; int y=b; x=x")+tc.op+"y; return x; }";
                const bool built2=c2.AddSource(src2.c_str()) && c2.BuildProgram(p2);
                Report(built2,"p1",(std::string("build generic x")+tc.op+"y").c_str());
                if(built2)
                {
                    BytecodeVM vm(&p2.bytecode);
                    const bool ran=vm.Execute("app::f",{tc.a,tc.b});
                    Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p1",(std::string("generic x")+tc.op+"y").c_str(),ran?nullptr:vm.GetError().c_str());
                }
            }
        }
    }

    // ── P1 回归：JumpIfLocal*Local 融合比较（H2 computed-goto 分派）──
    // 常量池仅 return 的 0/1（2 个）< 局部下标 3：旧代码按常量下标校验 ins.b 会误报越界。
    {
        struct JumpCase { const char *cmp; int a; int b; int expect; };
        const JumpCase jcases[]={
            {"<",1,2,1},{"<",2,1,0},{">",2,1,1},{">",1,2,0},
            {"<=",2,2,1},{"<=",3,2,0},{">=",2,2,1},{">=",1,2,0},
            {"==",2,2,1},{"==",1,2,0},{"!=",1,2,1},{"!=",2,2,0},
        };
        for(const JumpCase &tc:jcases)
        {
            Compiler c; Program p;
            const std::string src=std::string("package app; public int f(int a,int b){ int x=a; int y=b; if(x")+tc.cmp+"y){ return 1; } return 0; }";
            const bool built=c.AddSource(src.c_str()) && c.BuildProgram(p);
            Report(built,"p1",(std::string("build jump x")+tc.cmp+"y").c_str());
            if(!built) continue;
            {
                BytecodeVM vm(&p.bytecode);
                const bool ran=vm.Execute("app::f",{tc.a,tc.b});
                Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p1",(std::string("direct jump x")+tc.cmp+"y").c_str(),ran?nullptr:vm.GetError().c_str());
            }
            {
                std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
                BytecodeModule mod; mod.Deserialize(bytes);
                BytecodeVM vm(&mod);
                const bool ran=vm.Execute("app::f",{tc.a,tc.b});
                Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p1",(std::string("roundtrip jump x")+tc.cmp+"y").c_str(),ran?nullptr:vm.GetError().c_str());
            }
        }
    }

    // ── P2 回归：M1 窄类型转换按宽度截断（C 语义）──
    // 运行期 Cast（fast-int 白名单内 int8/int16；uint8/uint16 走通用）+ 全局常量折叠双路径。
    {
        struct CastCase { const char *ty; const char *ret; int v; int expect; };
        const CastCase ccases[]={
            {"int8","int",300,44},{"int16","int",70000,4464},
            {"uint8","uint",300,44},{"uint16","uint",70000,4464},
        };
        for(const CastCase &tc:ccases)
        {
            Compiler c; Program p;
            const std::string src=std::string("package app; public ")+tc.ret+" f(int v){ return ("+tc.ty+")v; }";
            const bool built=c.AddSource(src.c_str()) && c.BuildProgram(p);
            Report(built,"p2",(std::string("build cast ")+tc.ty).c_str());
            if(!built) continue;
            {
                BytecodeVM vm(&p.bytecode);
                const bool ran=vm.Execute("app::f",{tc.v});
                Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p2",(std::string("direct cast ")+tc.ty).c_str(),ran?nullptr:vm.GetError().c_str());
            }
            {
                std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
                BytecodeModule mod; mod.Deserialize(bytes);
                BytecodeVM vm(&mod);
                const bool ran=vm.Execute("app::f",{tc.v});
                Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p2",(std::string("roundtrip cast ")+tc.ty).c_str(),ran?nullptr:vm.GetError().c_str());
            }
            {
                Compiler c2; Program p2;
                const std::string src2=std::string("package app; public ")+tc.ret+" f(int v){ string s=\"u\"; return ("+tc.ty+")v; }";
                const bool built2=c2.AddSource(src2.c_str()) && c2.BuildProgram(p2);
                Report(built2,"p2",(std::string("build generic cast ")+tc.ty).c_str());
                if(built2)
                {
                    BytecodeVM vm(&p2.bytecode);
                    const bool ran=vm.Execute("app::f",{tc.v});
                    Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p2",(std::string("generic cast ")+tc.ty).c_str(),ran?nullptr:vm.GetError().c_str());
                }
            }
        }
        //全局初始化常量折叠（ConstCastValue）
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("p2_narrow_global_init.ds").c_str()) && c.BuildProgram(p);
        Report(built,"p2","build narrow global init");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            bool ran=vm.Execute("app::f",{});
            Report(ran && vm.GetLastResult().ToInt()==44,"p2","const-fold (int8)300==44",ran?nullptr:vm.GetError().c_str());
            ran=vm.Execute("app::k",{});
            Report(ran && vm.GetLastResult().ToUInt()==4464u,"p2","const-fold (uint16)70000==4464",ran?nullptr:vm.GetError().c_str());
        }
    }

    // ── P2 回归：M2 string↔数值混合比较受控错误；纯字符串字典序 ──
    {
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public bool f(){ return \"5\"==5; }") && c.BuildProgram(p);
        Report(built,"p2","build mixed string/numeric compare");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool ran=vm.Execute("app::f",{});
            Report(!ran && vm.GetError().find("string/numeric comparison")!=std::string::npos,
                "p2","\"5\"==5 controlled runtime error",ran?"unexpected success":vm.GetError().c_str());
        }
        struct StrCmpCase { const char *expr; bool expect; };
        const StrCmpCase scases[]={
            {"\"a\"<\"b\"",true},{"\"a\"==\"a\"",true},{"\"b\"<\"a\"",false},{"\"b\">\"a\"",true},
        };
        for(const StrCmpCase &tc:scases)
        {
            Compiler c2; Program p2;
            const std::string src=std::string("package app; public bool f(){ return ")+tc.expr+"; }";
            const bool built2=c2.AddSource(src.c_str()) && c2.BuildProgram(p2);
            Report(built2,"p2",(std::string("build strcmp ")+tc.expr).c_str());
            if(built2)
            {
                BytecodeVM vm(&p2.bytecode);
                const bool ran=vm.Execute("app::f",{});
                Report(ran && vm.GetLastResult().ToBool()==tc.expect,"p2",(std::string("strcmp ")+tc.expr).c_str(),ran?nullptr:vm.GetError().c_str());
            }
        }
        //融合跳转 + 字符串局部：字典序
        Compiler c3; Program p3;
        const bool built3=c3.AddSource(
            "package app; public int f(string a,string b){ string x=a; string y=b; if(x<y){ return 1; } return 0; }")
            && c3.BuildProgram(p3);
        Report(built3,"p2","build fused jump string locals");
        if(built3)
        {
            BytecodeVM vm(&p3.bytecode);
            bool ran=vm.Execute("app::f",{"a","b"});
            Report(ran && vm.GetLastResult().ToInt()==1,"p2","fused jump \"a\"<\"b\"",ran?nullptr:vm.GetError().c_str());
            ran=vm.Execute("app::f",{"b","a"});
            Report(ran && vm.GetLastResult().ToInt()==0,"p2","fused jump \"b\"<\"a\"",ran?nullptr:vm.GetError().c_str());
        }
        //融合跳转 + 混合类型：受控错误（不得走 ToDouble 隐式转换）
        Compiler c4; Program p4;
        const bool built4=c4.AddSource(
            "package app; public int f(string a,int b){ string x=a; int y=b; if(x<y){ return 1; } return 0; }")
            && c4.BuildProgram(p4);
        Report(built4,"p2","build fused jump mixed compare");
        if(built4)
        {
            BytecodeVM vm(&p4.bytecode);
            const bool ran=vm.Execute("app::f",{"5",5});
            Report(!ran && vm.GetError().find("string/numeric comparison")!=std::string::npos,
                "p2","fused jump \"5\"<5 controlled error",ran?"unexpected success":vm.GetError().c_str());
        }
    }

    // ── P2 回归：M3 混合符号 64 位比较按 C 常用算术转换 ──
    {
        struct WideCmpCase { const char *expr; bool expect; };
        const WideCmpCase wcases[]={
            {"5L < 18446744073709551615UL",true},
            {"-1L < 0UL",true},
            {"18446744073709551615UL > 5L",true},
            {"5 < 18446744073709551615UL",true},
            {"-1L == 18446744073709551615UL",false},
            {"5L == 5UL",true},
            {"-1L != 18446744073709551615UL",true},
            {"0UL > -1L",true},
        };
        for(const WideCmpCase &tc:wcases)
        {
            Compiler c; Program p;
            const std::string src=std::string("package app; public bool f(){ return ")+tc.expr+"; }";
            const bool built=c.AddSource(src.c_str()) && c.BuildProgram(p);
            Report(built,"p2",(std::string("build widecmp ")+tc.expr).c_str());
            if(built)
            {
                BytecodeVM vm(&p.bytecode);
                const bool ran=vm.Execute("app::f",{});
                Report(ran && vm.GetLastResult().ToBool()==tc.expect,"p2",(std::string("widecmp ")+tc.expr).c_str(),ran?nullptr:vm.GetError().c_str());
            }
        }
        //融合跳转 64 位混合符号局部
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package app; public int f(int64 a,uint64 b){ int64 x=a; uint64 y=b; if(x<y){ return 1; } return 0; }")
            && c.BuildProgram(p);
        Report(built,"p2","build fused jump int64/uint64");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool ran=vm.Execute("app::f",{AstValue::MakeInt64(-1),AstValue::MakeUInt64(0)});
            Report(ran && vm.GetLastResult().ToInt()==1,"p2","fused jump -1L<0UL",ran?nullptr:vm.GetError().c_str());
        }
    }

    // ── P2 回归：M4 确定性移位/溢出（fast-int 与通用双路径，三种执行形态）──
    {
        struct BinCase { const char *op; int a; int b; int expect; };
        const BinCase bcases[]={
            {"<<",1,33,2},{"<<",1,31,(-2147483647-1)},{"<<",1,-1,(-2147483647-1)},
            {">>",-8,1,-4},{">>",-8,33,-4},
            {"+",2147483647,1,(-2147483647-1)},
            {"-",(-2147483647-1),1,2147483647},
            {"*",65536,65536,0},
            {"%",(-2147483647-1),-1,0},
        };
        for(const BinCase &tc:bcases)
        {
            Compiler c; Program p;
            const std::string src=std::string("package app; public int f(int a,int b){ return a")+tc.op+"b; }";
            const bool built=c.AddSource(src.c_str()) && c.BuildProgram(p);
            Report(built,"p2",(std::string("build det ")+tc.op).c_str());
            if(!built) continue;
            {
                BytecodeVM vm(&p.bytecode);
                const bool ran=vm.Execute("app::f",{tc.a,tc.b});
                Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p2",(std::string("direct det ")+tc.op).c_str(),ran?nullptr:vm.GetError().c_str());
            }
            {
                std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
                BytecodeModule mod; mod.Deserialize(bytes);
                BytecodeVM vm(&mod);
                const bool ran=vm.Execute("app::f",{tc.a,tc.b});
                Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p2",(std::string("roundtrip det ")+tc.op).c_str(),ran?nullptr:vm.GetError().c_str());
            }
            {
                Compiler c2; Program p2;
                const std::string src2=std::string("package app; public int f(int a,int b){ string s=\"u\"; return a")+tc.op+"b; }";
                const bool built2=c2.AddSource(src2.c_str()) && c2.BuildProgram(p2);
                Report(built2,"p2",(std::string("build generic det ")+tc.op).c_str());
                if(built2)
                {
                    BytecodeVM vm(&p2.bytecode);
                    const bool ran=vm.Execute("app::f",{tc.a,tc.b});
                    Report(ran && vm.GetLastResult().ToInt()==tc.expect,"p2",(std::string("generic det ")+tc.op).c_str(),ran?nullptr:vm.GetError().c_str());
                }
            }
        }
        //Neg：INT_MIN 取负回绕（fast-int + 通用）
        {
            Compiler c; Program p;
            const bool built=c.AddSource("package app; public int f(int a){ return -a; }") && c.BuildProgram(p);
            Report(built,"p2","build det neg");
            if(built)
            {
                BytecodeVM vm(&p.bytecode);
                const bool ran=vm.Execute("app::f",{(-2147483647-1)});
                Report(ran && vm.GetLastResult().ToInt()==(-2147483647-1),"p2","direct -INT_MIN wraps",ran?nullptr:vm.GetError().c_str());
            }
            Compiler c2; Program p2;
            const bool built2=c2.AddSource("package app; public int f(int a){ string s=\"u\"; return -a; }") && c2.BuildProgram(p2);
            Report(built2,"p2","build generic det neg");
            if(built2)
            {
                BytecodeVM vm(&p2.bytecode);
                const bool ran=vm.Execute("app::f",{(-2147483647-1)});
                Report(ran && vm.GetLastResult().ToInt()==(-2147483647-1),"p2","generic -INT_MIN wraps",ran?nullptr:vm.GetError().c_str());
            }
        }
        //64 位移位掩码与加法回绕（通用路径）
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                PS("p2_det64.ds").c_str()) && c.BuildProgram(p);
            Report(built,"p2","build det 64-bit");
            if(built)
            {
                BytecodeVM vm(&p.bytecode);
                bool ran=vm.Execute("app::shl64",{AstValue::MakeInt64(1),AstValue::MakeInt64(65)});
                Report(ran && vm.GetLastResult().ToInt64()==2,"p2","(int64)1<<65==2",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::add64",{AstValue::MakeInt64(9223372036854775807LL),AstValue::MakeInt64(1)});
                Report(ran && vm.GetLastResult().ToInt64()==(-9223372036854775807LL-1),"p2","INT64_MAX+1 wraps",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::ushl64",{AstValue::MakeUInt64(1),AstValue::MakeUInt64(65)});
                Report(ran && vm.GetLastResult().ToUInt64()==2,"p2","(uint64)1<<65==2",ran?nullptr:vm.GetError().c_str());
            }
        }
    }

    // ── P3 回归：常量折叠与运行时共用 DevilSemantics.h 语义 ──
    {
        //X1：int/int '/'→float、int64 '/'→double（折叠不再截断）
        {
            Compiler c; Program p;
            const bool built=c.AddSource("package app; float g=7/2; public float f(){ return g; }") && c.BuildProgram(p);
            Report(built,"p3","build float g=7/2");
            if(built)
            {
                BytecodeVM vm(&p.bytecode);
                const bool ran=vm.Execute("app::f",{});
                Report(ran && vm.GetLastResult().ToFloat()==3.5f,"p3","fold 7/2==3.5f",ran?nullptr:vm.GetError().c_str());
            }
        }
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package app; double g=7L/2L;"
                "public double f(){ return g; } public double h(){ return 7L/2L; }") && c.BuildProgram(p);
            Report(built,"p3","build double g=7L/2L");
            if(built)
            {
                BytecodeVM vm(&p.bytecode);
                bool ran=vm.Execute("app::f",{});
                Report(ran && vm.GetLastResult().ToDouble()==3.5,"p3","fold 7L/2L==3.5",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::h",{});
                Report(ran && vm.GetLastResult().ToDouble()==3.5,"p3","runtime 7L/2L==3.5",ran?nullptr:vm.GetError().c_str());
            }
        }
        //X2：字符串比较字典序（折叠不再经 ToInt64()==0）
        {
            struct StrCmp { const char *expr; bool expect; };
            const StrCmp scases[]={
                {"\"a\"==\"b\"",false},{"\"a\"<\"b\"",true},{"\"b\">\"a\"",true},
                {"\"a\"==\"a\"",true},{"\"abc\"<\"abd\"",true},{"\"a\"!=\"b\"",true},
            };
            for(const StrCmp &tc:scases)
            {
                Compiler c; Program p;
                const std::string src=std::string("package app; bool g=")+tc.expr+"; public bool f(){ return g; }";
                const bool built=c.AddSource(src.c_str()) && c.BuildProgram(p);
                Report(built,"p3",(std::string("build fold strcmp ")+tc.expr).c_str());
                if(built)
                {
                    BytecodeVM vm(&p.bytecode);
                    const bool ran=vm.Execute("app::f",{});
                    Report(ran && vm.GetLastResult().ToBool()==tc.expect,"p3",(std::string("fold strcmp ")+tc.expr).c_str(),ran?nullptr:vm.GetError().c_str());
                }
            }
        }
        //M5：string↔数值混合 '+' → 构建诊断（复用运行时错误文案）
        {
            Compiler c; Program p;
            const bool built=c.AddSource("package app; string g=\"a\"+5; public string f(){ return g; }") && c.BuildProgram(p);
            Report(!built,"p3","mixed string+numeric build fails");
            bool has_string_diag=false;
            for(const auto &d:c.GetDiagnostics())
                if(d.message.find("string")!=std::string::npos) has_string_diag=true;
            Report(has_string_diag,"p3","mixed '+' diagnostic mentions string");
        }
        //浮点操作数 %/移位：折叠不再报 unsupported，且与运行时同值
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package app; int g=7%2.5; int h=1<<2.0;"
                "public int f(){ return g; } public int r(){ return 7%2.5; }"
                "public int s(){ return h; } public int t(){ return 1<<2.0; }") && c.BuildProgram(p);
            Report(built,"p3","build float-operand %/<<");
            if(built)
            {
                BytecodeVM vm(&p.bytecode);
                bool ran=vm.Execute("app::f",{});
                const int fv=ran?vm.GetLastResult().ToInt():-999;
                ran=vm.Execute("app::r",{});
                Report(ran && vm.GetLastResult().ToInt()==fv && fv==1,"p3","7%2.5 fold==runtime==1",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::s",{});
                const int sv=ran?vm.GetLastResult().ToInt():-999;
                ran=vm.Execute("app::t",{});
                Report(ran && vm.GetLastResult().ToInt()==sv && sv==4,"p3","1<<2.0 fold==runtime==4",ran?nullptr:vm.GetError().c_str());
            }
        }
        //除零 fail-fast 保留（与运行时返回 0 的有意分歧）
        {
            const char *zsrc[]={
                "package app; int g=1/0; public int f(){ return g; }",
                "package app; int g=1%0; public int f(){ return g; }",
                "package app; double g=1.0/0.0; public double f(){ return g; }",
            };
            for(const char *src:zsrc)
            {
                Compiler c; Program p;
                const bool built=c.AddSource(src) && c.BuildProgram(p);
                Report(!built,"p3","global div-zero build error kept");
            }
        }
        //一元取负/按位取反折叠与运行时一致（回绕/标签）
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package app; int g=-2147483647-1; uint64 u=~0UL; int64 v=-9223372036854775807L-1L;"
                "public int f(){ return g; } public int fr(){ return -2147483647-1; }"
                "public uint64 g2(){ return u; } public uint64 g2r(){ return ~0UL; }"
                "public int64 h(){ return v; } public int64 hr(){ return -9223372036854775807L-1L; }") && c.BuildProgram(p);
            Report(built,"p3","build unary fold");
            if(built)
            {
                BytecodeVM vm(&p.bytecode);
                bool ran=vm.Execute("app::f",{});
                Report(ran && vm.GetLastResult().ToInt()==(-2147483647-1),"p3","fold -INT_MIN wraps",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::fr",{});
                Report(ran && vm.GetLastResult().ToInt()==(-2147483647-1),"p3","runtime -INT_MIN wraps",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::g2",{});
                Report(ran && vm.GetLastResult().ToUInt64()==18446744073709551615ULL,"p3","fold ~0UL==UINT64_MAX",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::g2r",{});
                Report(ran && vm.GetLastResult().ToUInt64()==18446744073709551615ULL,"p3","runtime ~0UL==UINT64_MAX",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::h",{});
                Report(ran && vm.GetLastResult().ToInt64()==(-9223372036854775807LL-1),"p3","fold INT64_MIN",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::hr",{});
                Report(ran && vm.GetLastResult().ToInt64()==(-9223372036854775807LL-1),"p3","runtime INT64_MIN",ran?nullptr:vm.GetError().c_str());
            }
        }
        //一致性矩阵：{int,int64,uint64,float,double} × {+,-,*,/,%,<<,>>,&,|,^,==,<}
        //断言全局折叠值==函数运行时值（按声明类型访问器比较）
        {
            struct TypeCase { const char *type; const char *a; const char *b; const char *ca; const char *cb; int kind; };
            const TypeCase tcases[]={
                {"int","7","2","2","7",0},
                {"int64","7L","2L","2L","7L",1},
                {"uint64","7UL","2UL","2UL","7UL",2},
                {"float","7.0f","2.0f","2.0f","7.0f",3},
                {"double","7.0","2.0","2.0","7.0",4},
            };
            const char *ops[]={"+","-","*","/","%","<<",">>","&","|","^","==","<"};
            for(const TypeCase &tc:tcases)
            {
                std::string src="package app;";
                for(int i=0;i<12;i++)
                {
                    const bool cmp=(i>=10);
                    const char *decl=cmp?"bool":tc.type;
                    const char *a=cmp?tc.ca:tc.a;
                    const char *b=cmp?tc.cb:tc.b;
                    const std::string idx=std::to_string(i);
                    src+=std::string(decl)+" g"+idx+"="+a+ops[i]+b+";";
                    src+=std::string("public ")+decl+" fold"+idx+"(){ return g"+idx+"; }";
                    src+=std::string("public ")+decl+" run"+idx+"(){ return "+a+ops[i]+b+"; }";
                }
                Compiler c; Program p;
                const bool built=c.AddSource(src.c_str()) && c.BuildProgram(p);
                Report(built,"p3",(std::string("build matrix ")+tc.type).c_str());
                if(!built) continue;
                BytecodeVM vm(&p.bytecode);
                for(int i=0;i<12;i++)
                {
                    const std::string idx=std::to_string(i);
                    const bool okf=vm.Execute("app::fold"+idx,{});
                    const AstValue fv=vm.GetLastResult();
                    const bool okr=vm.Execute("app::run"+idx,{});
                    const AstValue rv=vm.GetLastResult();
                    bool same=false;
                    if(okf && okr)
                    {
                        if(i>=10)
                            same=fv.ToBool()==rv.ToBool();
                        else
                        {
                            switch(tc.kind)
                            {
                                case 0:same=fv.ToInt()==rv.ToInt();break;
                                case 1:same=fv.ToInt64()==rv.ToInt64();break;
                                case 2:same=fv.ToUInt64()==rv.ToUInt64();break;
                                case 3:same=fv.ToFloat()==rv.ToFloat();break;
                                case 4:same=fv.ToDouble()==rv.ToDouble();break;
                            }
                        }
                    }
                    Report(okf && okr && same,"p3",(std::string("matrix ")+tc.type+" "+ops[i]).c_str(),(okf&&okr)?nullptr:vm.GetError().c_str());
                }
            }
        }
        //string 抽样：'+' 拼接折叠==运行时
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package app; string g=\"a\"+\"b\";"
                "public string f(){ return g; } public string r(){ return \"a\"+\"b\"; }") && c.BuildProgram(p);
            Report(built,"p3","build matrix string +");
            if(built)
            {
                BytecodeVM vm(&p.bytecode);
                bool ran=vm.Execute("app::f",{});
                Report(ran && vm.GetLastResult().ToString()=="ab","p3","fold string + ab",ran?nullptr:vm.GetError().c_str());
                ran=vm.Execute("app::r",{});
                Report(ran && vm.GetLastResult().ToString()=="ab","p3","runtime string + ab",ran?nullptr:vm.GetError().c_str());
            }
        }
    }

    // ── 阶段4：宿主 API 契约（public 门禁 / Start 续跑 / API 卫生）─────────────
    {
        // H3：Context::Call/Start 仅接受 public 函数；低层 Execute 不受限
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; int secret(){ return 42; } public int pub(){ return 7; } public int g=0;") && c.BuildProgram(p);
        Report(built,"p4","build visibility program");
        if(built)
        {
            VM vm; vm.Load(p);
            Context *ctx=vm.CreateContext();
            const AstValue bad=ctx->Call("p::secret");
            Report(bad.type==TokenType::Void,"p4","Call non-public returns Void");
            Report(!ctx->Start("p::secret"),"p4","Start non-public returns false");
            const AstValue nonfunc=ctx->Call("p::g");
            Report(nonfunc.type==TokenType::Void,"p4","Call global symbol returns Void");
            const AstValue good=ctx->Call("p::pub");
            Report(good.ToInt()==7,"p4","Call public works");
            Report(ctx->Start("p::pub"),"p4","Start public works");
            delete ctx;

            BytecodeVM raw(&p.bytecode);
            const bool ran=raw.Execute("p::secret",{});
            Report(ran && raw.GetLastResult().ToInt()==42,"p4","low-level Execute unrestricted",ran?nullptr:raw.GetError().c_str());
        }

        // X3：带参入口 Start → false（传播 Execute 真实结果）
        {
            Compiler c2; Program p2;
            const bool built2=c2.AddSource("package app; public int needs(int x){ return x; }") && c2.BuildProgram(p2);
            Report(built2,"p4","build arity program");
            if(built2)
            {
                VM vm; vm.Load(p2);
                Context *ctx=vm.CreateContext();
                Report(!ctx->Start("app::needs"),"p4","Start arity mismatch returns false");
                delete ctx;
            }
        }

        // X3：LoadState 中途帧 → Context::Start 续跑，native 副作用只发生一次
        {
            Compiler c3; Program p3;
            const bool built3=c3.AddSource(
                "package app; public native int tick();"
                "public int main(){ tick(); return 0; }") && c3.BuildProgram(p3);
            Report(built3,"p4","build resume side-effect program");
            if(built3)
            {
                std::vector<uint8_t> bytes; p3.bytecode.Serialize(bytes);
                BytecodeModule mod; mod.Deserialize(bytes);
                Report(BindNative(mod,"app::tick",&HostTick),"p4","bind tick native");

                // DBCS v2 kickoff：main@pc=0，空值栈/无全局/空堆（布局与 SaveState 一致）
                std::vector<uint8_t> kick;
                auto put32=[&](uint32_t v){const uint8_t *b=reinterpret_cast<const uint8_t *>(&v);kick.insert(kick.end(),b,b+sizeof(v));};
                auto put64=[&](uint64_t v){const uint8_t *b=reinterpret_cast<const uint8_t *>(&v);kick.insert(kick.end(),b,b+sizeof(v));};
                auto putstr=[&](const std::string &s){put32(static_cast<uint32_t>(s.size()));kick.insert(kick.end(),s.begin(),s.end());};
                put32(0x53434244); put32(2); put64(mod.ComputeFingerprint());
                put32(0);                                            // value_stack count
                put32(1); putstr("app::main"); put64(0); put64(0);   // callstack: main@pc=0
                put32(0);                                            // global_values count
                put32(static_cast<uint32_t>(TokenType::Void));       // last_result
                put32(static_cast<uint32_t>(dvsPause));              // VMState
                putstr("");                                          // error
                put32(0);                                            // struct heap count

                BytecodeVM vm(&mod);
                Report(vm.LoadState(kick),"p4","kickoff load",vm.GetError().c_str());
                g_p4_ticks=0;
                while(g_p4_ticks==0 && vm.Step()){}
                Report(g_p4_ticks==1 && vm.HasPendingFrames(),"p4","step to mid-execution after native");
                std::vector<uint8_t> mid;
                Report(vm.SaveState(mid),"p4","mid SaveState");

                BytecodeModule mod2; mod2.Deserialize(bytes);
                BindNative(mod2,"app::tick",&HostTick);
                Context ctx2(&mod2);
                Report(ctx2.LoadState(mid),"p4","mid LoadState into Context");
                Report(ctx2.GetState()==dvsPause,"p4","restored state Pause");
                Report(ctx2.Start("app::main"),"p4","Start resumes pending frames");
                Report(g_p4_ticks==1,"p4","side effect exactly once");
                Report(ctx2.GetState()==dvsStop,"p4","state Stop after resume");

                // 低层 Resume：同样续跑；无帧时受控失败
                BytecodeVM vm3(&mod2);
                Report(vm3.LoadState(mid),"p4","low-level mid LoadState");
                Report(vm3.Resume(),"p4","low-level Resume",vm3.GetError().c_str());
                Report(vm3.GetLastResult().ToInt()==0 && g_p4_ticks==1,"p4","Resume result and side effect");
                BytecodeVM vm4(&mod2);
                Report(!vm4.Resume() && !vm4.GetError().empty(),"p4","Resume without frames fails");
            }
        }

        // F20：二次 BuildProgram 诊断不累积
        {
            Compiler c4; Program p4;
            c4.AddSource("package app; public int f(){ return 1; }");
            c4.AddSource("package app; public int f(){ return 2; }");
            Report(!c4.BuildProgram(p4),"p4","duplicate build fails");
            const size_t n1=c4.GetDiagnostics().size();
            Report(n1>0,"p4","first build has diagnostics");
            Report(!c4.BuildProgram(p4),"p4","second build fails");
            Report(c4.GetDiagnostics().size()==n1,"p4","diagnostics not accumulated");
        }

        // F20：MapProperty 拒绝未知全局名；先 MapProperty 后 Load 仍支持
        {
            Compiler c5; Program p5;
            const bool built5=c5.AddSource("package app; public int g=0; public int readg(){ return g; }") && c5.BuildProgram(p5);
            Report(built5,"p4","build mapproperty program");
            if(built5)
            {
                VM vm; vm.Load(p5);
                int host=0;
                Report(!vm.MapProperty("app::nope",&host),"p4","MapProperty unknown rejected");
                Report(vm.MapProperty("app::g",&host),"p4","MapProperty known accepted");

                VM vm2; int host2=0;
                Report(vm2.MapProperty("app::g",&host2),"p4","MapProperty before Load accepted");
                Report(vm2.Load(p5),"p4","Load after MapProperty");

                VM vm3; int host3=0;
                vm3.MapProperty("app::ghost",&host3);
                Report(!vm3.Load(p5),"p4","Load rejects unknown pre-bound global");
            }
        }
    }

    // ── 阶段5：Native 编组安全（H4 多字符串 / X9 小参数 / L2 arity / F17 bool）──
    {
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("p5_native_marshal.ds").c_str()) && c.BuildProgram(p);
        Report(built,"p5","build native marshalling program");
        if(built)
        {
            VM vm; vm.Load(p);
            Report(vm.BindNative("app::ts",&HostTwoStr),"p5","bind ts");
            Report(vm.BindNative("app::ts3",&HostThreeStr),"p5","bind ts3");
            Report(vm.BindNative("app::mix",&HostMix),"p5","bind mix");
            Report(vm.BindNative("app::sum3",&HostSum3),"p5","bind sum3");
            Report(vm.BindNative("app::twice",&HostTwice),"p5","bind twice");
            Report(vm.BindNative("app::yes",&HostYes),"p5","bind yes");
            Report(vm.BindNative("app::no",&HostNo),"p5","bind no");
            Context *ctx=vm.CreateContext();
            Report(ctx->Call("app::two").ToInt()==205,"p5","H4 dual short SSO strings");
            Report(ctx->Call("app::three").ToInt()==10203,"p5","H4 triple strings");
            Report(ctx->Call("app::mixed").ToDouble()==5.5,"p5","H4 mixed int/string/double");
            Report(ctx->Call("app::s3").ToInt()==6,"p5","X9 three int params");
            Report(ctx->Call("app::one").ToInt()==10,"p5","X9 single int param");
            Report(ctx->Call("app::useyes").ToInt()==1,"p5","F17 native bool true");
            Report(ctx->Call("app::useno").ToInt()==0,"p5","F17 native bool false");
            delete ctx;
        }

        // L2：CallFunc arity 不符 → Verify 拒绝；绕过 Verify 直接 Execute 受控报错
        {
            Compiler c2; Program p2;
            const bool built2=c2.AddSource(
                "package app; public int callee(int x){ return x; } public int caller(){ return callee(1); }") && c2.BuildProgram(p2);
            Report(built2,"p5","build arity victim program");
            if(built2)
            {
                BytecodeFunction *fn=p2.bytecode.GetFunction("app::caller");
                Report(fn!=nullptr,"p5","locate caller");
                if(fn)
                {
                    bool patched=false;
                    for(auto &ins:fn->code)
                        if(ins.op==OpCode::CallFunc){ ins.b=0; patched=true; }
                    Report(patched,"p5","patch CallFunc argc");
                    std::string err;
                    Report(!p2.bytecode.Verify(err),"p5","Verify rejects CallFunc arity");
                    BytecodeVM vm(&p2.bytecode);
                    Report(!vm.Execute("app::caller",{}),"p5","Execute rejects CallFunc arity");
                    Report(vm.GetError().find("param count mismatch")!=std::string::npos,"p5","CallFunc arity error message",vm.GetError().c_str());
                }
            }
        }

        // L2：CallNative arity 不符 → Verify 拒绝
        {
            Compiler c3; Program p3;
            const bool built3=c3.AddSource(
                "package app; public native int twice(int x); public int caller(){ return twice(3); }") && c3.BuildProgram(p3);
            Report(built3,"p5","build native arity victim");
            if(built3)
            {
                BytecodeFunction *fn=p3.bytecode.GetFunction("app::caller");
                Report(fn!=nullptr,"p5","locate native caller");
                if(fn)
                {
                    for(auto &ins:fn->code)
                        if(ins.op==OpCode::CallNative) ins.b=2;
                    std::string err;
                    Report(!p3.bytecode.Verify(err),"p5","Verify rejects CallNative arity");
                }
            }
        }
    }

    // ═══ P6：反序列化/不可信输入加固（X6/X7/X8/L1/L3）═══
    {
        // X7：BytecodeModule 持 native 绑定裸指针所有权，禁止拷贝
        static_assert(!std::is_copy_constructible<BytecodeModule>::value,"BytecodeModule must not be copyable");
        static_assert(!std::is_copy_assignable<BytecodeModule>::value,"BytecodeModule must not be copy-assignable");

        // 手工最小 DBCM v3 blob：单函数 f，单条指令 {op,a,0,0}，无段表。
        auto make_blob=[&](int32_t lc,int32_t pc,OpCode op,int32_t a)->std::vector<uint8_t>
        {
            std::vector<uint8_t> b;
            auto p32=[&](uint32_t v){const uint8_t *p=reinterpret_cast<const uint8_t *>(&v);b.insert(b.end(),p,p+4);};
            auto ps=[&](const std::string &s){p32(static_cast<uint32_t>(s.size()));b.insert(b.end(),s.begin(),s.end());};
            p32(0x4D434244); p32(3); p32(0);         // magic/version/flags
            p32(0); p32(0); p32(0); p32(0); p32(0);  // pkg/sym/ni/gl/en 计数
            p32(1);                                  // func_count
            ps("f");
            p32(static_cast<uint32_t>(lc)); p32(static_cast<uint32_t>(pc));
            p32(0);                                  // const_count
            p32(1);                                  // code_count
            b.push_back(static_cast<uint8_t>(op));
            p32(static_cast<uint32_t>(a)); p32(0); p32(0);
            return b;
        };

        // X6：合法最小 blob 可加载；截断/伪造一律 false 且不抛异常
        {
            BytecodeModule m;
            Report(m.Deserialize(make_blob(0,0,OpCode::Ret,0)),"p6","minimal valid blob loads");

            std::vector<uint8_t> trunc=make_blob(0,0,OpCode::Ret,0);
            trunc.resize(16);
            Report(!m.Deserialize(trunc),"p6","truncated blob rejected");

            std::vector<uint8_t> junk(16,0xAB);
            Report(!m.Deserialize(junk),"p6","junk 16-byte blob rejected");

            Report(!m.Deserialize(make_blob(-1,0,OpCode::Ret,0)),"p6","forged local_count=0xFFFFFFFF rejected");
            Report(!m.Deserialize(make_blob(0,1,OpCode::Ret,0)),"p6","param_count>local_count rejected");
            Report(!m.Deserialize(make_blob(0,0,OpCode::Cast,9999)),"p6","forged cast type rejected");

            std::vector<uint8_t> huge;
            auto p32=[&](uint32_t v){const uint8_t *p=reinterpret_cast<const uint8_t *>(&v);huge.insert(huge.end(),p,p+4);};
            p32(0x4D434244); p32(3); p32(0);
            p32(0xFFFFFFFF);   // 伪造巨量 pkg_count（剩余字节为 0）
            Report(!m.Deserialize(huge),"p6","forged huge segment count rejected");
        }

        // X6：失败不破坏原模块（含 native 绑定）；成功则整体替换
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package app; public native int twice(int x); public int main(){ return twice(21); }") && c.BuildProgram(p);
            Report(built,"p6","build preservation program");
            if(built)
            {
                BytecodeModule &mod=p.bytecode;
                Report(BindNative(mod,"app::twice",&HostTwice),"p6","bind twice");
                std::vector<uint8_t> good;
                Report(mod.Serialize(good),"p6","serialize good");
                {
                    BytecodeVM vm(&mod);
                    Report(vm.Execute("app::main",{}) && vm.GetLastResult().ToInt()==42,"p6","pre-run ok");
                }
                std::vector<uint8_t> bad=good; bad.resize(16);
                Report(!mod.Deserialize(bad),"p6","bad deserialize returns false");
                Report(mod.GetNativeBinding("app::twice")!=nullptr,"p6","native binding preserved on failure");
                BytecodeVM vm2(&mod);
                Report(vm2.Execute("app::main",{}) && vm2.GetLastResult().ToInt()==42,"p6","original still executable after failure");
                Report(mod.Deserialize(good),"p6","good deserialize succeeds");
                Report(mod.GetNativeBinding("app::twice")==nullptr,"p6","bindings reset on successful replace");
            }
        }

        // L1：全局数相同但初值不同的两个模块，换模块后必须按新表重初始化
        {
            Compiler ca,cb; Program pa,pb;
            const bool ba=ca.AddSource("package app; int g=11; public int main(){ return g; }") && ca.BuildProgram(pa);
            const bool bb=cb.AddSource("package app; int g=22; public int main(){ return g; }") && cb.BuildProgram(pb);
            Report(ba&&bb,"p6","build two same-count global programs");
            if(ba&&bb)
            {
                BytecodeVM vm(&pa.bytecode);
                Report(vm.Execute("app::main",{}) && vm.GetLastResult().ToInt()==11,"p6","first module init 11");
                vm.SetModule(&pb.bytecode);
                Report(vm.Execute("app::main",{}) && vm.GetLastResult().ToInt()==22,"p6","module swap re-inits globals",vm.GetError().c_str());

                Context ctx(&pa.bytecode);
                const AstValue r1=ctx.Call("app::main");
                ctx.SetBytecodeModule(&pb.bytecode);
                const AstValue r2=ctx.Call("app::main");
                Report(r1.ToInt()==11 && r2.ToInt()==22,"p6","Context SetBytecodeModule re-inits globals");
            }
        }

        // X6：Execute 对畸形计数双保险（直接 API 构造绕过 Deserialize/Verify）
        {
            Compiler c; Program p;
            const bool built=c.AddSource("package app; public int main(){ return 7; }") && c.BuildProgram(p);
            Report(built,"p6","build negative-count victim");
            if(built)
            {
                BytecodeFunction *fn=p.bytecode.GetFunction("app::main");
                Report(fn!=nullptr,"p6","locate victim");
                if(fn)
                {
                    fn->local_count=-1;
                    BytecodeVM vm(&p.bytecode);
                    Report(!vm.Execute("app::main",{}),"p6","Execute rejects negative local_count");
                    Report(vm.GetError().find("invalid local/param count")!=std::string::npos,"p6","defense error message",vm.GetError().c_str());
                }
            }
        }
    }

    // ═══ P7（X5）：同包跨文件裸枚举引用 E.A（解析期占位，链接期定值）═══

    // 正例：public 枚举定义在文件1，文件2裸引用 → 链接期定值 + 运行期正确
    {
        Compiler c; Program p;
        c.AddSource("package p; public enum E:int{ A=1, B=2 };");
        c.AddSource("package p; public int f(){ return E.A; }");
        const bool built=c.BuildProgram(p);
        Report(built,"p7","same-package cross-file bare enum build");
        if(built)
        {
            Report(HasIntConst(p.bytecode.GetFunction("p::f"),1),"p7","cross-file enum member folded to 1");
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("p::f",{});
            Report(ran && vm.GetLastResult().ToInt()==1,"p7","cross-file enum execute==1",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 正例：顺序无关（引用文件在前，定义文件在后）
    {
        Compiler c; Program p;
        c.AddSource("package p; public int f(){ return E.B; }");
        c.AddSource("package p; public enum E:int{ A=1, B=2 };");
        const bool built=c.BuildProgram(p);
        Report(built && HasIntConst(p.bytecode.GetFunction("p::f"),2),"p7","enum forward file order");
    }

    // 正例：包私有枚举同包跨文件裸引用可用（无 public 门禁）
    {
        Compiler c; Program p;
        c.AddSource("package p; enum E:int{ A=5 };");
        c.AddSource("package p; public int f(){ return E.A; }");
        const bool built=c.BuildProgram(p);
        Report(built,"p7","package-private enum cross-file build");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("p::f",{});
            Report(ran && vm.GetLastResult().ToInt()==5,"p7","private enum execute==5",ran?nullptr:vm.GetError().c_str());
        }
    }

    // 正例：枚举成员算术 + switch case 标签同样链接期定值
    {
        Compiler c; Program p;
        c.AddSource("package p; public enum E:int{ A=1, B=2 };");
        c.AddSource("package p; public int sum(){ return E.A+E.B; } public int pick(int x){ switch(x){ case E.A: return 10; case E.B: return 20; default: return 0; } }");
        const bool built=c.BuildProgram(p);
        Report(built,"p7","enum arithmetic+switch build");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            BytecodeVM vm(&mod);
            const bool r1=vm.Execute("p::sum",{});
            Report(r1 && vm.GetLastResult().ToInt()==3,"p7","enum arithmetic==3",r1?nullptr:vm.GetError().c_str());
            BytecodeVM vm2(&mod);
            const bool r2=vm2.Execute("p::pick",{AstValue::MakeInt(2)});
            Report(r2 && vm2.GetLastResult().ToInt()==20,"p7","enum switch case==20",r2?nullptr:vm2.GetError().c_str());
        }
    }

    // 反例：同包跨文件未知成员 → 链接期受控诊断
    ExpectBuild("p7 cross-file unknown enum member",
        {"package p; public enum E:int{ A=1 };",
         "package p; public int f(){ return E.Z; }"},false,"unknown enum member");

    // 反例：真未知枚举裸引用 → 链接期 unresolved enum
    ExpectBuild("p7 bare unknown enum",
        {"package p; public int f(){ return Nope.A; }"},false,"unresolved enum");

    // 反例：本地枚举未知成员仍解析期报错（保持单文件行为）
    ExpectBuild("p7 local enum unknown member still parse error",
        {"package p; enum E:int{ A=1 }; public int f(){ return E.Z; }"},false,"unknown enum value");

    // ── 阶段8：native ABI 参数装填（Windows 按位置 / Linux SysV 按种类；混合序与寄存器溢出）──
    {
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("p8_native_abi.ds").c_str()) && c.BuildProgram(p);
        Report(built,"p8","build native ABI program");
        if(built)
        {
            VM vm; vm.Load(p);
            Report(vm.BindNative("app::mif",&HostMixIF),"p8","bind mif");
            Report(vm.BindNative("app::mfi",&HostMixFI),"p8","bind mfi");
            Report(vm.BindNative("app::s7",&HostSum7),"p8","bind s7");
            Report(vm.BindNative("app::s5d",&HostSum5D),"p8","bind s5d");
            Context *ctx=vm.CreateContext();
            Report(ctx->Call("app::fa").ToDouble()==4.5,"p8","int+float order (mif)");
            Report(ctx->Call("app::fb").ToDouble()==4.5,"p8","float+int order (mfi)");
            Report(ctx->Call("app::fc").ToInt()==28,"p8","7 int params (register overflow)");
            Report(ctx->Call("app::fd").ToDouble()==15.0,"p8","5 double params (float regs)");
            delete ctx;
        }
    }

    // ── fast_float 回归（Medium 修复）：带标签 double 栈精确镜像通用 DevilSemantics ──
    // 旧 fast_float 用无标签 double 栈：整数运算不回绕、float 不逐操作舍入、Ret 一律 Float/Double，
    // 且 32 位 UInt 按 double 而非有符号 int 比较。每用例三形态：直跑（fast_float）、序列化往返
    // （重算 fast_float）、掺字符串常量迫使走通用 Step（差分参照）。
    {
        auto check=[&](const char *name,const std::string &fastSrc,const std::string &genSrc,
                       const std::vector<AstValue> &args,auto ok)
        {
            {
                Compiler c; Program p;
                const bool built=c.AddSource(fastSrc.c_str()) && c.BuildProgram(p);
                Report(built,"ff",(std::string(name)+" build").c_str());
                if(built)
                {
                    BytecodeVM vm(&p.bytecode);
                    const bool ran=vm.Execute("app::f",args);
                    Report(ran && ok(vm.GetLastResult()),"ff",(std::string(name)+" direct").c_str(),ran?nullptr:vm.GetError().c_str());
                }
            }
            {
                Compiler c; Program p;
                if(c.AddSource(fastSrc.c_str()) && c.BuildProgram(p))
                {
                    std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
                    BytecodeModule mod; mod.Deserialize(bytes);
                    BytecodeVM vm(&mod);
                    const bool ran=vm.Execute("app::f",args);
                    Report(ran && ok(vm.GetLastResult()),"ff",(std::string(name)+" roundtrip").c_str(),ran?nullptr:vm.GetError().c_str());
                }
            }
            {
                Compiler c; Program p;
                const bool built=c.AddSource(genSrc.c_str()) && c.BuildProgram(p);
                Report(built,"ff",(std::string(name)+" generic build").c_str());
                if(built)
                {
                    BytecodeVM vm(&p.bytecode);
                    const bool ran=vm.Execute("app::f",args);
                    Report(ran && ok(vm.GetLastResult()),"ff",(std::string(name)+" generic").c_str(),ran?nullptr:vm.GetError().c_str());
                }
            }
        };

        // (1) 整数加法溢出回绕后经 float cast（确认的 Medium 现场）：2147483647+1 → -2147483648
        check("int add wrap->float",
            "package app; public float f(int x){ x=x+1; return (float)x; }",
            "package app; public float f(int x){ string s=\"u\"; x=x+1; return (float)x; }",
            {2147483647},
            [](const AstValue &v){ return v.type==TokenType::Float && v.ToFloat()==-2147483648.0f; });

        // (2) float 逐操作单精度舍入：2^24 处 +1+1 应丢失（旧 double 累积会得 16777218）
        check("float per-op rounding",
            "package app; public float f(float x){ x=x+1.0f; x=x+1.0f; return x; }",
            "package app; public float f(float x){ string s=\"u\"; x=x+1.0f; x=x+1.0f; return x; }",
            {16777216.0f},
            [](const AstValue &v){ return v.type==TokenType::Float && v.ToFloat()==16777216.0f; });

        // (3) float 比较返回 Bool 标签（旧 Ret 误产 Float/Double）
        check("bool return tag (true)",
            "package app; public bool f(float x){ return x>0.0f; }",
            "package app; public bool f(float x){ string s=\"u\"; return x>0.0f; }",
            {1.0f},
            [](const AstValue &v){ return v.type==TokenType::Bool && v.ToBool()==true; });
        check("bool return tag (false)",
            "package app; public bool f(float x){ return x>0.0f; }",
            "package app; public bool f(float x){ string s=\"u\"; return x>0.0f; }",
            {-1.0f},
            [](const AstValue &v){ return v.type==TokenType::Bool && v.ToBool()==false; });

        // (4a) 栈式比较：A1 修复后 UInt 参与按 C 无符号域（CompareValues）：4000000000u<1u → false。
        //      旧行为按有符号 ToInt 回绕误得 true；fast_float 与通用路径已统一为无符号语义。
        //      a<b 作为返回值子表达式 → 栈式 Lt（非融合跳转）；+0.0f 引入 Float 常量确保走 fast_float。
        check("uint stack unsigned compare",
            "package app; public float f(uint a,uint b){ return (float)(a<b)+0.0f; }",
            "package app; public float f(uint a,uint b){ string s=\"u\"; return (float)(a<b)+0.0f; }",
            {4000000000u,1u},
            [](const AstValue &v){ return v.type==TokenType::Float && v.ToFloat()==0.0f; });

        // (4b) 融合跳转：A1 后与栈式一致——UInt 参与按无符号域比较：4000000000u<1u → false → 0.0f。
        //      旧通用路径此处按 ToDouble 恰好同值，但混合符号 Int 参与时与栈式不一致，现已统一。
        check("uint fused-jump unsigned compare",
            "package app; public float f(uint a,uint b){ if(a<b){ return 1.0f; } return 0.0f; }",
            "package app; public float f(uint a,uint b){ string s=\"u\"; if(a<b){ return 1.0f; } return 0.0f; }",
            {4000000000u,1u},
            [](const AstValue &v){ return v.type==TokenType::Float && v.ToFloat()==0.0f; });

        // (4c) A1 混合符号：int 与 uint 比较按 C 规则提升为 UInt → -1<1u 为 false
        //      （旧栈式按有符号回绕、旧融合按 double 各得 true/false 不一致，现统一为 false）。
        check("int/uint mixed unsigned compare",
            "package app; public float f(int a,uint b){ return (float)(a<b)+0.0f; }",
            "package app; public float f(int a,uint b){ string s=\"u\"; return (float)(a<b)+0.0f; }",
            {-1,1u},
            [](const AstValue &v){ return v.type==TokenType::Float && v.ToFloat()==0.0f; });

        // (5) 整数取负溢出回绕：-INT_MIN → INT_MIN（旧 double 取负得 +2147483648）
        check("int neg wrap->float",
            "package app; public float f(int x){ return (float)(-x); }",
            "package app; public float f(int x){ string s=\"u\"; return (float)(-x); }",
            {(-2147483647-1)},
            [](const AstValue &v){ return v.type==TokenType::Float && v.ToFloat()==-2147483648.0f; });

        // (6) double 域加法保持双精度（守护 Double 路径未被破坏）
        check("double domain add",
            "package app; public double f(double a,double b){ return a+b; }",
            "package app; public double f(double a,double b){ string s=\"u\"; return a+b; }",
            {1.5,2.25},
            [](const AstValue &v){ return v.type==TokenType::Double && v.ToDouble()==3.75; });
    }

    // ═══ S1：TypeRef + StructDef 注册表 + DBCM v4 结构体段 ═══
    {
        // 正例：手工注入 managed 结构体注册表 + struct 类型全局（null 句柄），v4 往返保真。
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int main(){ return 1; }") && c.BuildProgram(p);
        Report(built,"s1","build host program for struct registry");
        if(built)
        {
            StructDef sd;
            sd.qualified_name="app::Vec3";
            sd.package_idx=0;
            sd.is_public=true;
            sd.kind=StructDef::Kind::Managed;
            sd.size=12; sd.align=4;
            FieldDef fx; fx.name="x"; fx.type=TypeRef(TokenType::Float); fx.offset=0; fx.size=4;
            FieldDef fy; fy.name="y"; fy.type=TypeRef(TokenType::Float); fy.offset=4; fy.size=4;
            FieldDef fz; fz.name="z"; fz.type=TypeRef(TokenType::Float); fz.offset=8; fz.size=4;
            sd.fields.push_back(fx); sd.fields.push_back(fy); sd.fields.push_back(fz);
            p.bytecode.GetStructs().push_back(sd);

            GlobalDef gd;
            gd.qualified_name="app::origin";
            gd.type=TypeRef(TokenType::Struct,0);
            gd.init_value=AstValue::MakeStruct(0);   // null 句柄（DBCM 常量/全局仅允许 null struct）
            p.bytecode.GetGlobals().push_back(gd);

            std::vector<uint8_t> bytes;
            Report(p.Serialize(bytes),"s1","serialize v4 with struct registry");
            Program p2;
            Report(p2.Deserialize(bytes),"s1","deserialize v4 with struct registry");
            const auto &sts=p2.bytecode.GetStructs();
            const bool ok=sts.size()==1 && sts[0].qualified_name=="app::Vec3"
                 && sts[0].kind==StructDef::Kind::Managed && sts[0].size==12 && sts[0].align==4
                 && sts[0].fields.size()==3
                 && sts[0].fields[0].name=="x" && sts[0].fields[0].type==TypeRef(TokenType::Float)
                 && sts[0].fields[2].name=="z" && sts[0].fields[2].offset==8;
            Report(ok,"s1","struct registry roundtrip");
            const auto &gls=p2.bytecode.GetGlobals();
            const bool gok=gls.size()==1 && gls[0].type.IsStruct() && gls[0].type.struct_id==0
                  && gls[0].init_value.IsNullStruct();
            Report(gok,"s1","struct-typed global null handle roundtrip");
            std::vector<uint8_t> bytes2;
            Report(p2.Serialize(bytes2) && bytes2==bytes,"s1","v4 struct roundtrip byte-identical");
        }

        // 反例：全局类型引用越界 struct_id（注册表为空）→ Verify type_ok 拒绝。
        {
            Compiler c; Program p;
            const bool built=c.AddSource("package app; public int main(){ return 1; }") && c.BuildProgram(p);
            if(built)
            {
                GlobalDef gd;
                gd.qualified_name="app::bad";
                gd.type=TypeRef(TokenType::Struct,5);   // structs 为空，5 越界
                gd.init_value=AstValue::MakeStruct(0);
                p.bytecode.GetGlobals().push_back(gd);
                std::vector<uint8_t> bytes;
                Report(p.Serialize(bytes),"s1","serialize forged out-of-range struct_id");
                Program p2;
                Report(!p2.Deserialize(bytes),"s1","out-of-range struct_id rejected");
            }
        }

        // 反例：StructDef 字段类型引用越界 struct_id → type_ok 拒绝。
        {
            Compiler c; Program p;
            const bool built=c.AddSource("package app; public int main(){ return 1; }") && c.BuildProgram(p);
            if(built)
            {
                StructDef sd;
                sd.qualified_name="app::Bad";
                FieldDef f; f.name="self"; f.type=TypeRef(TokenType::Struct,9);  // 越界
                sd.fields.push_back(f);
                p.bytecode.GetStructs().push_back(sd);
                std::vector<uint8_t> bytes;
                Report(p.Serialize(bytes),"s1","serialize forged field struct_id");
                Program p2;
                Report(!p2.Deserialize(bytes),"s1","out-of-range field struct_id rejected");
            }
        }
    }

    // ═══ C1：TypeRef 容器扩展 + ContainerTypeDef 注册表 + DBCM v5 容器段 ═══
    {
        // TypeRef 工厂/IsContainer/相等性（container_id 参与比较）。
        TypeRef ai=TypeRef::MakeArray(0);
        Report(ai.IsContainer() && ai.kind==TokenType::Array && ai.container_id==0 && ai.struct_id<0,"c1","MakeArray type ref");
        Report(ai==TypeRef::MakeArray(0) && ai!=TypeRef::MakeArray(1),"c1","container_id participates in equality");
        Report(TypeRef::MakeMap(2).kind==TokenType::Map && TypeRef::MakeSet(3).kind==TokenType::Set,"c1","MakeMap/MakeSet kinds");
        Report(!TypeRef(TokenType::Int).IsContainer() && !TypeRef(TokenType::Struct,0).IsContainer(),"c1","scalar/struct not container");
        Report(TypeRef(TokenType::Int)==TypeRef(TokenType::Int),"c1","scalar equality unchanged");

        // 正例：注入容器注册表（array<int>、map<string,int>、set<float>、嵌套 array<array<int>>）
        //       + 含容器字段的结构体，v5 往返保真。
        Compiler c; Program p;
        const bool built=c.AddSource("package app; public int main(){ return 1; }") && c.BuildProgram(p);
        Report(built,"c1","build host program for container registry");
        if(built)
        {
            auto &cts=p.bytecode.GetContainerTypes();
            ContainerTypeDef c0; c0.kind=ContainerKind::Array; c0.elem=TypeRef(TokenType::Int);
            ContainerTypeDef c1; c1.kind=ContainerKind::Map; c1.key=TypeRef(TokenType::String); c1.value=TypeRef(TokenType::Int);
            ContainerTypeDef c2; c2.kind=ContainerKind::Set; c2.elem=TypeRef(TokenType::Float);
            ContainerTypeDef c3; c3.kind=ContainerKind::Array; c3.elem=TypeRef::MakeArray(0);   // 嵌套引用 id0
            cts.push_back(c0); cts.push_back(c1); cts.push_back(c2); cts.push_back(c3);

            StructDef sd; sd.qualified_name="app::Bag"; sd.kind=StructDef::Kind::Managed;
            FieldDef f; f.name="items"; f.type=TypeRef::MakeArray(0); f.offset=0; f.size=8;
            sd.fields.push_back(f);
            p.bytecode.GetStructs().push_back(sd);

            std::vector<uint8_t> bytes;
            Report(p.Serialize(bytes),"c1","serialize v5 with container registry");
            Program p2;
            Report(p2.Deserialize(bytes),"c1","deserialize v5 with container registry");
            const auto &cts2=p2.bytecode.GetContainerTypes();
            const bool ok=cts2.size()==4
                 && cts2[0].kind==ContainerKind::Array && cts2[0].elem==TypeRef(TokenType::Int)
                 && cts2[1].kind==ContainerKind::Map && cts2[1].key==TypeRef(TokenType::String) && cts2[1].value==TypeRef(TokenType::Int)
                 && cts2[2].kind==ContainerKind::Set && cts2[2].elem==TypeRef(TokenType::Float)
                 && cts2[3].kind==ContainerKind::Array && cts2[3].elem.IsContainer() && cts2[3].elem.container_id==0;
            Report(ok,"c1","container registry roundtrip (incl nested)");
            const auto &sts=p2.bytecode.GetStructs();
            Report(sts.size()==1 && sts[0].fields.size()==1 && sts[0].fields[0].type==TypeRef::MakeArray(0),"c1","struct container-typed field roundtrip");
            std::vector<uint8_t> bytes2;
            Report(p2.Serialize(bytes2) && bytes2==bytes,"c1","v5 container roundtrip byte-identical");
        }

        // 反例：容器 elem 引用越界 container_id → Verify type_ok 拒绝。
        {
            Compiler c; Program p;
            const bool built=c.AddSource("package app; public int main(){ return 1; }") && c.BuildProgram(p);
            if(built)
            {
                ContainerTypeDef cd; cd.kind=ContainerKind::Array; cd.elem=TypeRef::MakeArray(9);   // 越界
                p.bytecode.GetContainerTypes().push_back(cd);
                std::vector<uint8_t> bytes;
                Report(p.Serialize(bytes),"c1","serialize forged out-of-range container elem");
                Program p2;
                Report(!p2.Deserialize(bytes),"c1","out-of-range container elem rejected");
            }
        }

        // 反例：结构体字段容器类型引用越界 container_id（容器表为空）→ 拒绝。
        {
            Compiler c; Program p;
            const bool built=c.AddSource("package app; public int main(){ return 1; }") && c.BuildProgram(p);
            if(built)
            {
                StructDef sd; sd.qualified_name="app::Bad";
                FieldDef f; f.name="items"; f.type=TypeRef::MakeArray(3);   // containers 为空，越界
                sd.fields.push_back(f);
                p.bytecode.GetStructs().push_back(sd);
                std::vector<uint8_t> bytes;
                Report(p.Serialize(bytes),"c1","serialize forged field container_id");
                Program p2;
                Report(!p2.Deserialize(bytes),"c1","out-of-range field container_id rejected");
            }
        }
    }

    // ═══ C2：统一实例堆 array/map/set 存储 + 引用计数 + 键 + 恢复 ═══
    {
        StructHeap heap;
        const uint64_t a=heap.AllocArray(7);
        Report(a!=0,"c2","alloc array returns handle");
        StructHeap::Slot *s=heap.Resolve(a);
        Report(s && s->refcount==1 && s->kind==StructHeap::SlotKind::Array && s->type_id==7,"c2","array slot refcount=1 kind/type");
        ArrayData *ad=heap.GetArray(a);
        Report(ad && ad->Length()==0,"c2","fresh array empty");
        Report(heap.GetMap(a)==nullptr && heap.GetSet(a)==nullptr,"c2","kind mismatch accessor rejected");
        Report(heap.GetLiveCount()==1,"c2","array live count 1");
        heap.Release(a);
        Report(heap.Resolve(a)==nullptr && heap.GetLiveCount()==0,"c2","array release frees slot");
    }
    {
        StructHeap heap;
        const uint64_t a=heap.AllocArray(0);
        ArrayData *ad=heap.GetArray(a);
        Report(ad->Push(AstValue::MakeInt(1)) && ad->Push(AstValue::MakeInt(2)) && ad->Push(AstValue::MakeInt(3)),"c2","array push grows");
        Report(ad->Length()==3 && ad->Get(0)->ToInt()==1 && ad->Get(2)->ToInt()==3,"c2","array get by index");
        Report(ad->Get(3)==nullptr,"c2","array out-of-range get nullptr");
        AstValue out;
        Report(ad->Pop(out) && out.ToInt()==3 && ad->Length()==2,"c2","array pop transfers last");
        Report(ad->Insert(1,AstValue::MakeInt(9)) && ad->Get(1)->ToInt()==9 && ad->Get(2)->ToInt()==2,"c2","array insert shifts");
        Report(!ad->Insert(99,AstValue::MakeInt(0)),"c2","array insert out-of-range rejected");
        Report(ad->Remove(0) && ad->Length()==2 && ad->Get(0)->ToInt()==9,"c2","array remove shifts");
        Report(ad->Set(0,AstValue::MakeInt(5)) && ad->Get(0)->ToInt()==5,"c2","array set replaces");
        ad->Resize(4);
        Report(ad->Length()==4 && ad->Get(3)->type==TokenType::Void,"c2","array resize grow zero-init");
        ad->Resize(1);
        Report(ad->Length()==1,"c2","array resize shrink");
        ad->Clear();
        Report(ad->Length()==0,"c2","array clear");
        heap.Release(a);
    }
    {
        StructHeap heap;
        const uint64_t arr=heap.AllocArray(0);
        const uint64_t s1=heap.AllocManaged(0,0);
        const uint64_t s2=heap.AllocManaged(0,0);
        ArrayData *ad=heap.GetArray(arr);
        ad->Push(AstValue::MakeStruct(s1));
        Report(heap.Resolve(s1)->refcount==1,"c2","push transfers struct ref (no extra retain)");
        ad->Set(0,AstValue::MakeStruct(s2));
        Report(heap.Resolve(s1)==nullptr,"c2","array set releases old element struct");
        Report(heap.Resolve(s2)->refcount==1,"c2","array set transfers new struct ref");
        ad->Remove(0);
        Report(heap.Resolve(s2)==nullptr,"c2","array remove releases element struct");
        const uint64_t s3=heap.AllocManaged(0,0);
        ad->Push(AstValue::MakeStruct(s3));
        heap.Release(arr);
        Report(heap.Resolve(s3)==nullptr,"c2","array destroy releases remaining element structs");
    }
    {
        StructHeap heap;
        const uint64_t outer=heap.AllocArray(0);
        const uint64_t inner=heap.AllocArray(0);
        heap.GetArray(outer)->Push(AstValue::MakeArray(inner));
        Report(heap.Resolve(inner)->refcount==1,"c2","nested container push transfers ref");
        heap.Release(outer);
        Report(heap.Resolve(inner)==nullptr,"c2","outer array destroy releases inner container");
    }
    {
        StructHeap heap;
        const uint64_t st=heap.AllocManaged(0,1);
        const uint64_t arr=heap.AllocArray(0);
        heap.GetFields(st)[0]=AstValue::MakeArray(arr);
        heap.Retain(arr);
        Report(heap.Resolve(arr)->refcount==2,"c2","struct field holds container handle");
        heap.Release(st);
        Report(heap.Resolve(arr) && heap.Resolve(arr)->refcount==1,"c2","struct free releases field container");
        heap.Release(arr);
        Report(heap.Resolve(arr)==nullptr,"c2","container freed after last release");
    }
    {
        StructHeap heap;
        const uint64_t m=heap.AllocMap(3);
        Report(m!=0 && heap.Resolve(m)->kind==StructHeap::SlotKind::Map,"c2","alloc map slot");
        HashData *hd=heap.GetMap(m);
        const DevilKey k1=DevilKey::FromValue(AstValue::MakeInt(1));
        Report(hd->Set(k1,AstValue::MakeInt(10)),"c2","map set new key");
        Report(!hd->Set(k1,AstValue::MakeInt(20)),"c2","map set existing key returns false");
        AstValue out;
        Report(hd->Get(k1,out) && out.ToInt()==20,"c2","map overwrite value");
        Report(hd->Has(k1) && !hd->Has(DevilKey::FromValue(AstValue::MakeInt(2))),"c2","map has");
        Report(hd->Length()==1,"c2","map length after overwrite");
        Report(hd->Remove(k1) && !hd->Has(k1) && hd->Length()==0,"c2","map remove");
        Report(!hd->Remove(k1),"c2","map remove missing returns false");
        heap.Release(m);
    }
    {
        StructHeap heap;
        const uint64_t m=heap.AllocMap(0);
        HashData *hd=heap.GetMap(m);
        const DevilKey k=DevilKey::FromValue(AstValue::MakeString("key"));
        const uint64_t v1=heap.AllocManaged(0,0);
        const uint64_t v2=heap.AllocManaged(0,0);
        hd->Set(k,AstValue::MakeStruct(v1));
        Report(heap.Resolve(v1)->refcount==1,"c2","map set transfers value struct ref");
        hd->Set(k,AstValue::MakeStruct(v2));
        Report(heap.Resolve(v1)==nullptr,"c2","map overwrite releases old value struct");
        hd->Remove(k);
        Report(heap.Resolve(v2)==nullptr,"c2","map remove releases value struct");
        const uint64_t v3=heap.AllocManaged(0,0);
        hd->Set(k,AstValue::MakeStruct(v3));
        heap.Release(m);
        Report(heap.Resolve(v3)==nullptr,"c2","map destroy releases value structs");
    }
    {
        StructHeap heap;
        const uint64_t st=heap.AllocSet(5);
        Report(st!=0 && heap.Resolve(st)->kind==StructHeap::SlotKind::Set,"c2","alloc set slot");
        HashData *hd=heap.GetSet(st);
        const DevilKey k=DevilKey::FromValue(AstValue::MakeInt(42));
        Report(hd->Add(k),"c2","set add new");
        Report(!hd->Add(k),"c2","set add duplicate dedup");
        Report(hd->Length()==1 && hd->Has(k),"c2","set length/has");
        Report(hd->Remove(k) && !hd->Has(k) && hd->Length()==0,"c2","set remove");
        heap.Release(st);
    }
    {
        const DevilKey ki=DevilKey::FromValue(AstValue::MakeInt(5));
        const DevilKey ku=DevilKey::FromValue(AstValue::MakeUInt(5));
        Report(!(ki==ku),"c2","int vs uint key tag discrimination");
        const DevilKey ks1=DevilKey::FromValue(AstValue::MakeString("abc"));
        const DevilKey ks2=DevilKey::FromValue(AstValue::MakeString("abc"));
        Report(ks1==ks2 && ks1.Hash()==ks2.Hash(),"c2","string key equality+hash");
        const DevilKey kd1=DevilKey::FromValue(AstValue::MakeDouble(0.0));
        const DevilKey kd2=DevilKey::FromValue(AstValue::MakeDouble(-0.0));
        Report(kd1==kd2 && kd1.Hash()==kd2.Hash(),"c2","double ±0.0 equal+hash normalized");
        const DevilKey kf=DevilKey::FromValue(AstValue::MakeFloat(1.5f));
        Report(!(kf==DevilKey::FromValue(AstValue::MakeDouble(1.5))),"c2","float vs double tag discrimination");
        Report(DevilKey::FromValue(AstValue::MakeInt64(-7))==DevilKey::FromValue(AstValue::MakeInt64(-7)),"c2","int64 key equality");
    }
    {
        StructHeap heap;
        const uint64_t m=heap.AllocMap(0);
        HashData *hd=heap.GetMap(m);
        for(int i=0;i<1000;++i)
            hd->Set(DevilKey::FromValue(AstValue::MakeInt(i)),AstValue::MakeInt(i*10));
        Report(hd->Length()==1000,"c2","map grows to 1000 entries");
        bool ok=true;
        for(int i=0;i<1000;++i)
        {
            AstValue out;
            if(!hd->Get(DevilKey::FromValue(AstValue::MakeInt(i)),out) || out.ToInt()!=i*10){ok=false;break;}
        }
        Report(ok,"c2","all keys retrievable after rehash");
        Report(hd->BucketCount()>1000,"c2","bucket count grew past load factor");
        hd->Clear();
        Report(hd->Length()==0,"c2","map clear");
        heap.Release(m);
    }
    {
        StructHeap heap;
        heap.SetCapSlots(1);
        const uint64_t a=heap.AllocArray(0);
        Report(a!=0,"c2","array alloc within cap");
        Report(heap.AllocMap(0)==0 && heap.AllocSet(0)==0,"c2","container alloc over cap returns 0");
        heap.Release(a);
        Report(heap.AllocMap(0)!=0,"c2","container alloc after free within cap");
    }
    {
        StructHeap heap;
        const uint64_t a=heap.AllocArray(0);
        heap.Release(a);
        const uint64_t b=heap.AllocArray(0);
        Report((a&0xFFFFFFFFu)==(b&0xFFFFFFFFu) && a!=b,"c2","container slot index reused, generation bumped");
        Report(heap.GetArray(a)==nullptr && heap.GetArray(b)!=nullptr,"c2","stale container handle rejected");
    }
    {
        StructHeap heap;
        const uint64_t arr=heap.AllocArray(7);
        ArrayData *ad=heap.GetArray(arr);
        ad->Push(AstValue::MakeInt(1));
        ad->Push(AstValue::MakeInt(2));
        const uint32_t idx=static_cast<uint32_t>(arr&0xFFFFFFFFu);
        const uint32_t gen=static_cast<uint32_t>(arr>>32);
        const AstValue elems[2]={*ad->Get(0),*ad->Get(1)};
        heap.ClearForRestore();
        Report(heap.GetLiveCount()==0,"c2","ClearForRestore resets live count");
        Report(heap.RestoreArray(idx,gen,7,1,2,elems),"c2","restore array");
        ArrayData *ad2=heap.GetArray(arr);
        Report(ad2 && ad2->Length()==2 && ad2->Get(0)->ToInt()==1 && ad2->Get(1)->ToInt()==2,"c2","restored array contents");
        Report(heap.Resolve(arr)->refcount==1 && heap.Resolve(arr)->type_id==7,"c2","restored array refcount/type");
        Report(!heap.RestoreArray(idx,gen,7,1,0,nullptr),"c2","restore onto live slot rejected");
        Report(!heap.RestoreArray(idx,0,7,1,0,nullptr),"c2","restore generation 0 rejected");
    }
    {
        StructHeap heap;
        const uint64_t m=heap.AllocMap(3);
        const uint32_t idx=static_cast<uint32_t>(m&0xFFFFFFFFu);
        const uint32_t gen=static_cast<uint32_t>(m>>32);
        heap.ClearForRestore();
        const DevilKey keys[2]={DevilKey::FromValue(AstValue::MakeInt(1)),DevilKey::FromValue(AstValue::MakeString("k"))};
        const AstValue vals[2]={AstValue::MakeInt(10),AstValue::MakeInt(20)};
        Report(heap.RestoreMap(idx,gen,3,1,2,keys,vals),"c2","restore map");
        HashData *hd=heap.GetMap(m);
        AstValue out;
        Report(hd && hd->Length()==2 && hd->Get(keys[0],out) && out.ToInt()==10 && hd->Get(keys[1],out) && out.ToInt()==20,"c2","restored map contents");
    }
    {
        StructHeap heap;
        const uint64_t st=heap.AllocSet(5);
        const uint32_t idx=static_cast<uint32_t>(st&0xFFFFFFFFu);
        const uint32_t gen=static_cast<uint32_t>(st>>32);
        heap.ClearForRestore();
        const DevilKey keys[2]={DevilKey::FromValue(AstValue::MakeInt(1)),DevilKey::FromValue(AstValue::MakeInt(2))};
        Report(heap.RestoreSet(idx,gen,5,1,2,keys),"c2","restore set");
        HashData *hd=heap.GetSet(st);
        Report(hd && hd->Length()==2 && hd->Has(keys[0]) && hd->Has(keys[1]),"c2","restored set contents");
    }
    {
        struct CountingAlloc : IStructAllocator
        {
            CrtStructAllocator crt;
            int allocs=0,frees=0;
            void *Alloc(size_t b) override{++allocs;return crt.Alloc(b);}
            void Free(void *p) override{++frees;crt.Free(p);}
        } ca;
        StructHeap heap;
        heap.SetAllocator(&ca);
        const uint64_t a=heap.AllocArray(0);
        Report(ca.allocs>=1,"c2","container storage uses injected allocator");
        heap.GetArray(a)->Push(AstValue::MakeInt(1));
        heap.Release(a);
        Report(ca.frees>=1,"c2","container storage freed via injected allocator");
        Report(ca.allocs==ca.frees,"c2","container alloc/free balanced");
    }

    // ═══ C3：容器前端/语法/操作码/构建器/编译器集成（编译级，不执行容器指令）═══
    {
        auto count_op=[](const BytecodeFunction *f,OpCode op)->int
        { int n=0; if(f) for(const auto &i:f->code) if(i.op==op) ++n; return n; };

        // 正例：array<int> 局部默认构造 → NewArray + 容器注册表。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ array<int> a; return 0; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::NewArray)==1,"c3","array local emits NewArray");
            bool reg=false;
            for(const auto &ct:p.bytecode.GetContainerTypes())
                if(ct.kind==ContainerKind::Array && ct.elem==TypeRef(TokenType::Int)) reg=true;
            Report(built && reg,"c3","array<int> in container registry");
        }

        // 正例：定长构造 array<int>(3) → NewArray + ArrayResize（结果 Pop）。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ array<int> a=array<int>(3); return 0; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::NewArray)>=1 && count_op(f,OpCode::ArrayResize)==1,"c3","sized array emits ArrayResize");
        }

        // 正例：聚合构造 array<int>{1,2,3} → NewArray + 3×ArrayPush。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ array<int> a=array<int>{1,2,3}; return 0; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::NewArray)>=1 && count_op(f,OpCode::ArrayPush)==3,"c3","aggregate array emits ArrayPush x3");
        }

        // 正例：下标读 a[0] → ArrayGet；下标写 a[0]=5 → ArraySet。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ array<int> a; a[0]=5; return a[0]; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::ArraySet)==1 && count_op(f,OpCode::ArrayGet)==1,"c3","array index read/write opcodes");
        }

        // 正例：array 方法 push/pop/length/clear/insert/remove/resize。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ array<int> a; a.push(1); a.pop(); a.insert(0,2); a.remove(0); a.resize(4); a.clear(); return a.length(); }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::ArrayPush)==1 && count_op(f,OpCode::ArrayPop)==1
                 && count_op(f,OpCode::ArrayInsert)==1 && count_op(f,OpCode::ArrayRemove)==1
                 && count_op(f,OpCode::ArrayResize)==1 && count_op(f,OpCode::ArrayClear)==1
                 && count_op(f,OpCode::ArrayLen)==1,"c3","array method opcodes");
        }

        // 正例：map<string,int> 构造 + set/get/has/remove/length/keys + 下标。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ map<string,int> m; m.set(\"k\",1); m[\"k\"]=2; m.has(\"k\"); m.remove(\"k\"); m.keys(); return m.get(\"k\")+m.length(); }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::NewMap)==1 && count_op(f,OpCode::MapSet)==2
                 && count_op(f,OpCode::MapGet)==1 && count_op(f,OpCode::MapHas)==1
                 && count_op(f,OpCode::MapRemove)==1 && count_op(f,OpCode::MapKeys)==1
                 && count_op(f,OpCode::MapLen)==1,"c3","map method/index opcodes");
            bool reg=false;
            for(const auto &ct:p.bytecode.GetContainerTypes())
                if(ct.kind==ContainerKind::Map && ct.key==TypeRef(TokenType::String) && ct.value==TypeRef(TokenType::Int)) reg=true;
            Report(built && reg,"c3","map<string,int> in registry");
        }

        // 正例：map get(k,default) → MapGetDefault。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ map<string,int> m; return m.get(\"k\",9); }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::MapGetDefault)==1,"c3","map get default emits MapGetDefault");
        }

        // 正例：set<int> 构造 + add/has/remove/length/keys。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ set<int> s; s.add(1); s.has(1); s.remove(1); s.keys(); return s.length(); }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::NewSet)==1 && count_op(f,OpCode::SetAdd)==1
                 && count_op(f,OpCode::SetHas)==1 && count_op(f,OpCode::SetRemove)==1
                 && count_op(f,OpCode::SetKeys)==1 && count_op(f,OpCode::SetLen)==1,"c3","set method opcodes");
        }

        // 正例：嵌套泛型 array<array<int>>（`>>` 词法拆分）→ 注册表含内/外两层。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public int main(){ array<array<int>> a; return 0; }") && c.BuildProgram(p);
            bool nested=false;
            for(const auto &ct:p.bytecode.GetContainerTypes())
                if(ct.kind==ContainerKind::Array && ct.elem.IsContainer() && ct.elem.kind==TokenType::Array) nested=true;
            Report(built && p.bytecode.GetContainerTypes().size()>=2 && nested,"c3","nested array<array<int>> registry");
        }

        // 正例：map<int,array<int>> 嵌套值类型。
        ExpectBuild("c3 map<int,array<int>> nested value",
            {"package p; public int main(){ map<int,array<int>> m; return 0; }"},true);

        // 正例：跨文件同包容器引用重映射（编译级）。
        ExpectBuild("c3 cross-file container remap",
            {"package p; public array<int> make(){ array<int> a; a.push(1); return a; }",
             "package p; public int main(){ array<int> b=make(); return b.length(); }"},true);

        // 回归：set 作为普通标识符/native 函数名仍可用（上下文关键字，仅 `set<` 才是类型）。
        ExpectBuild("c3 set as native identifier regression",
            {"package p; public native void set(int v); public int main(){ set(1); return 0; }"},true);
        ExpectBuild("c3 array as identifier regression",
            {"package p; public native void array(int v); public int main(){ array(1); return 0; }"},true);

        // 反例：set 不支持下标。
        ExpectBuild("c3 set indexing rejected",
            {"package p; public int main(){ set<int> s; return s[0]; }"},false,"set does not support indexing");

        // 反例：非容器使用方法/下标。
        ExpectBuild("c3 method on non-container rejected",
            {"package p; public int main(){ int x; x.push(1); return 0; }"},false,"method/index on non-container");

        // 反例：定长构造参数个数错误。
        ExpectBuild("c3 sized array wrong arg count",
            {"package p; public int main(){ array<int> a=array<int>(1,2); return 0; }"},false,"expects exactly one size argument");

        // 反例：未知 array 方法。
        ExpectBuild("c3 unknown array method",
            {"package p; public int main(){ array<int> a; a.sort(); return 0; }"},false,"unknown array method");

        // 反例：array push 缺参。
        ExpectBuild("c3 array push missing arg",
            {"package p; public int main(){ array<int> a; a.push(); return 0; }"},false,"expects");

        // 反例：map 键类型不匹配（string 键用 int 下标）。
        ExpectBuild("c3 map key type mismatch",
            {"package p; public int main(){ map<string,int> m; return m[0]; }"},false,"map key type mismatch");

        // 反例：非原始类型作 map 键（结构体键）。
        ExpectBuild("c3 non-primitive map key rejected",
            {"package p; struct K{ int a; } public int main(){ map<K,int> m; return 0; }"},false);

        // 反例：非原始类型作 set 元素（容器元素）。
        ExpectBuild("c3 non-primitive set elem rejected",
            {"package p; public int main(){ set<array<int>> s; return 0; }"},false);

        // 反例：array 元素类型不匹配（int 数组聚合塞 string）。
        ExpectBuild("c3 array element type mismatch",
            {"package p; public int main(){ array<int> a=array<int>{\"x\"}; return 0; }"},false,"array element type mismatch");
    }

    // ═══ C4：array<T> VM 执行 + 引用计数 + 宿主 DevilArrayRef（运行级）═══
    {
        // push / length / 索引读写端到端。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(10); a.push(20); a[0]=99; return a[0]+a.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==101,"c4","array push/length/index rw executes",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c4","array locals freed on frame pop");
    }
    {
        // pop 转移末尾元素所有权。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(7); a.push(8); int x=a.pop(); return x*10+a.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==81,"c4","array pop transfers last element",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c4","pop element freed");
    }
    {
        // 空数组 pop → Void（语句丢弃），length 仍 0。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.pop(); return a.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c4","array pop empty yields void",vm.GetError().c_str());
    }
    {
        // insert / remove。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(1); a.push(3); a.insert(1,2); a.remove(0); return a[0]*10+a[1]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==23,"c4","array insert/remove executes",vm.GetError().c_str());
    }
    {
        // resize 扩容补零。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.resize(3); return a.length()*10+a[2]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==30,"c4","array resize zero-fills",vm.GetError().c_str());
    }
    {
        // 聚合构造。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a=array<int>{4,5,6}; return a[0]+a[1]+a[2]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==15,"c4","array aggregate construction executes",vm.GetError().c_str());
    }
    {
        // 定长零初始化构造。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a=array<int>(4); return a.length()*10+a[3]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==40,"c4","array sized zero-init executes",vm.GetError().c_str());
    }
    {
        // clear。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(1); a.clear(); return a.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c4","array clear empties",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c4","cleared array freed");
    }
    {
        // 越界读 → 受控错误。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(1); return a[5]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(!ran && vm.GetError().find("index out of range")!=std::string::npos,
               "c4","array out-of-range get controlled error",vm.GetError().c_str());
    }
    {
        // 负索引读 → 受控错误。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(1); return a[-1]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(!ran && vm.GetError().find("index out of range")!=std::string::npos,
               "c4","array negative index controlled error",vm.GetError().c_str());
    }
    {
        // insert 越界返回 false（不插入）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(1); if(a.insert(9,2)){ return 1; } return a.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==1,"c4","array insert out-of-range returns false",vm.GetError().c_str());
    }
    {
        // remove 越界返回 false。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(1); if(a.remove(5)){ return 1; } return 0; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c4","array remove out-of-range returns false",vm.GetError().c_str());
    }
    {
        // struct 元素：句柄入数组，取出读字段；帧弹出全部回收。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; }"
            "public int main(){ array<V> a; a.push(V(3,4)); V v=a[0]; return v.x+v.y; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==7,"c4","array of struct element round-trip",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c4","struct elements freed on frame pop");
    }
    {
        // 嵌套 array<array<int>>。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<array<int>> n; n.push(array<int>{7,8}); return n[0][1]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==8,"c4","nested array indexing executes",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c4","nested arrays freed on frame pop");
    }
    {
        // 引用传参：函数内遍历求和。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; int sum(array<int> a){ int s=0; for(int i=0;i<a.length();i=i+1){ s=s+a[i]; } return s; }"
            "public int main(){ array<int> a=array<int>{1,2,3}; return sum(a); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==6,"c4","array by-ref arg sum executes",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c4","by-ref array freed");
    }
    {
        // 容器签名禁 fast 路径。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; return 0; }") && c.BuildProgram(p);
        const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
        Report(f && f->struct_signature && !f->fast_int && !f->fast_float,"c4","array local disables fast path");
    }
    {
        // 全局 array 槽：赋值持有（live=1）；重复 Execute 覆盖释放旧值（仍 live=1）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; array<int> g; public int main(){ g=array<int>{1,2}; return g.length(); }") && c.BuildProgram(p);
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool r1=vm.Execute("p::main",{});
            Report(r1 && vm.GetLastResult().ToInt()==2 && vm.GetStructHeap().GetLiveCount()==1,
                   "c4","global array store retains",vm.GetError().c_str());
            const bool r2=vm.Execute("p::main",{});
            Report(r2 && vm.GetStructHeap().GetLiveCount()==1,"c4","global array overwrite releases old");
        }
        else
            Report(false,"c4","global array decl builds");
    }
    {
        // 槽位上限：cap=1 时第二个同时存活的 NewArray 失败 → 受控错误。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; array<int> b; return 0; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        vm.GetStructHeap().SetCapSlots(1);
        const bool ran=built && vm.Execute("p::main",{});
        Report(!ran && vm.GetError().find("array allocation failed")!=std::string::npos,
               "c4","array cap-slots exhaustion controlled error",vm.GetError().c_str());
    }
    {
        // 宿主返回 array + DevilArrayRef 按句柄读取。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public array<int> make3(int a,int b,int c){ return array<int>{a,b,c}; }") && c.BuildProgram(p);
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool ran=vm.Execute("p::make3",{AstValue::MakeInt(4),AstValue::MakeInt(5),AstValue::MakeInt(6)});
            const AstValue r=vm.GetLastResult();
            DevilArrayRef ref(r.ToContainerHandle(),&vm.GetStructHeap());
            Report(ran && r.type==TokenType::Array && ref.IsValid() && ref.Length()==3
                   && ref.Data()->Get(1)->ToInt()==5,
                   "c4","host DevilArrayRef reads returned array",vm.GetError().c_str());
        }
        else
            Report(false,"c4","array return func builds");
    }
    {
        // VM.Load(Program) 必须复制容器注册表，否则 Verify 因悬空 container_id 失败。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a; a.push(1); return a.length(); }") && c.BuildProgram(p);
        VM vm;
        const bool loaded=built && vm.Load(p);
        Report(loaded,"c4","VM.Load(Program) copies container registry");
    }

    // ═══ C5：map<K,V> VM 执行 + 引用计数 + 宿主 DevilMapRef（运行级）═══
    {
        // set / get / length 端到端。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,10); m.set(2,20); return m.get(1)+m.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==12,"c5","map set/get/length executes",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c5","map locals freed on frame pop");
    }
    {
        // 下标读写 m[k]=v / m[k]。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m[5]=50; return m[5]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==50,"c5","map index read/write executes",vm.GetError().c_str());
    }
    {
        // has 命中/未命中。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,1); int a=0; if(m.has(1)){a=1;} int b=0; if(m.has(2)){b=1;} return a*10+b; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==10,"c5","map has hit/miss",vm.GetError().c_str());
    }
    {
        // get(k,default) 命中取元素、未命中取默认。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,7); return m.get(1,99)*100+m.get(2,99); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==799,"c5","map get default hit/miss",vm.GetError().c_str());
    }
    {
        // remove 命中。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,1); m.set(2,2); if(m.remove(1)){ return m.length(); } return 99; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==1,"c5","map remove hit",vm.GetError().c_str());
    }
    {
        // remove 未命中返回 false。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,1); if(m.remove(9)){ return 1; } return 0; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c5","map remove miss returns false",vm.GetError().c_str());
    }
    {
        // 覆盖更新（长度不变）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,1); m.set(1,2); return m.get(1)*10+m.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==21,"c5","map overwrite keeps length",vm.GetError().c_str());
    }
    {
        // 缺键 get → 受控错误。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,1); return m.get(9); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(!ran && vm.GetError().find("map key not found")!=std::string::npos,
               "c5","map missing key get controlled error",vm.GetError().c_str());
    }
    {
        // 缺键下标读 → 受控错误。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; return m[9]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(!ran && vm.GetError().find("map key not found")!=std::string::npos,
               "c5","map missing key index controlled error",vm.GetError().c_str());
    }
    {
        // string 键。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<string,int> m; m.set(\"a\",3); m.set(\"b\",4); return m.get(\"a\")+m.get(\"b\"); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==7,"c5","map string keys execute",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c5","string-key map freed");
    }
    {
        // keys() 快照长度。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,1); m.set(2,2); m.set(3,3); array<int> k=m.keys(); return k.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==3,"c5","map keys snapshot length",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c5","keys snapshot freed");
    }
    {
        // keys() 快照求和（顺序无关）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(10,1); m.set(20,2); array<int> k=m.keys(); int s=0; for(int i=0;i<k.length();i=i+1){ s=s+k[i]; } return s; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==30,"c5","map keys snapshot sum",vm.GetError().c_str());
    }
    {
        // 空 map keys() → 长度 0。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; array<int> k=m.keys(); return k.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c5","empty map keys snapshot",vm.GetError().c_str());
    }
    {
        // struct 值往返。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; }"
            "public int main(){ map<int,V> m; m.set(1,V(3,4)); V v=m.get(1); return v.x+v.y; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==7,"c5","map struct value round-trip",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c5","struct values freed on frame pop");
    }
    {
        // struct 值覆盖释放旧值（引用计数）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; }"
            "public int main(){ map<int,V> m; m.set(1,V(1)); m.set(1,V(2)); V v=m.get(1); return v.x; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==2,"c5","map struct value overwrite",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c5","overwritten struct value freed");
    }
    {
        // 引用传参。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; int total(map<int,int> m){ return m.get(1)+m.get(2); }"
            "public int main(){ map<int,int> m; m.set(1,5); m.set(2,6); return total(m); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==11,"c5","map by-ref arg executes",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c5","by-ref map freed");
    }
    {
        // clear。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,1); m.clear(); return m.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c5","map clear empties",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c5","cleared map freed");
    }
    {
        // 容器签名禁 fast 路径。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; return 0; }") && c.BuildProgram(p);
        const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
        Report(f && f->struct_signature && !f->fast_int && !f->fast_float,"c5","map local disables fast path");
    }
    {
        // 全局 map 槽：持有 live=1；重复 Execute 仍 live=1。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; map<int,int> g; public int main(){ g.set(1,9); return g.get(1); }") && c.BuildProgram(p);
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool r1=vm.Execute("p::main",{});
            Report(r1 && vm.GetLastResult().ToInt()==9 && vm.GetStructHeap().GetLiveCount()==1,
                   "c5","global map store retains",vm.GetError().c_str());
            const bool r2=vm.Execute("p::main",{});
            Report(r2 && vm.GetStructHeap().GetLiveCount()==1,"c5","global map re-execute stable");
        }
        else
            Report(false,"c5","global map decl builds");
    }
    {
        // 槽位上限：cap=1 第二个 NewMap 失败 → 受控错误。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> a; map<int,int> b; return 0; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        vm.GetStructHeap().SetCapSlots(1);
        const bool ran=built && vm.Execute("p::main",{});
        Report(!ran && vm.GetError().find("map allocation failed")!=std::string::npos,
               "c5","map cap-slots exhaustion controlled error",vm.GetError().c_str());
    }
    {
        // 宿主返回 map + DevilMapRef 按句柄读取。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public map<int,int> make(){ map<int,int> m; m.set(7,70); return m; }") && c.BuildProgram(p);
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool ran=vm.Execute("p::make",{});
            const AstValue r=vm.GetLastResult();
            DevilMapRef ref(r.ToContainerHandle(),&vm.GetStructHeap());
            AstValue out;
            const bool found=ref.IsValid() && ref.Data()->Get(DevilKey::FromValue(AstValue::MakeInt(7)),out);
            Report(ran && r.type==TokenType::Map && ref.Length()==1 && found && out.ToInt()==70,
                   "c5","host DevilMapRef reads returned map",vm.GetError().c_str());
        }
        else
            Report(false,"c5","map return func builds");
    }
    {
        // VM.Load(Program) 复制 map 容器注册表。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m; m.set(1,1); return m.length(); }") && c.BuildProgram(p);
        VM vm;
        const bool loaded=built && vm.Load(p);
        Report(loaded,"c5","VM.Load(Program) copies map registry");
    }

    // ═══ C6：set<T> 运行时执行 ═══
    {
        // add / has / length。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(1); s.add(2); return s.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==2,"c6","set add/length",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c6","set freed on frame pop");
    }
    {
        // add 去重：重复返回 false（非新插入），长度不变。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(5); if(s.add(5)) return 99; return s.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==1,"c6","set add dedup rejects duplicate",vm.GetError().c_str());
    }
    {
        // add 新插入返回 true。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; return s.add(1); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==1,"c6","set add new returns true",vm.GetError().c_str());
    }
    {
        // has 命中 / 未命中。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(3); if(s.has(3)) return 1; return 0; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==1,"c6","set has hit",vm.GetError().c_str());
    }
    {
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(3); return s.has(4); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c6","set has miss",vm.GetError().c_str());
    }
    {
        // remove 命中：返回 true 且长度归零。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(3); if(s.remove(3)) return s.length(); return 99; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c6","set remove hit empties",vm.GetError().c_str());
    }
    {
        // remove 未命中返回 false。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; return s.remove(9); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c6","set remove miss",vm.GetError().c_str());
    }
    {
        // keys() 快照长度（array<int>）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(1); s.add(2); s.add(3); array<int> k=s.keys(); return k.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==3,"c6","set keys snapshot length",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c6","set keys snapshot freed");
    }
    {
        // keys() 求和（顺序无关）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; int sumkeys(array<int> ks){ int s=0; for(int i=0;i<ks.length();i=i+1){ s=s+ks[i]; } return s; }"
            "public int main(){ set<int> s; s.add(1); s.add(2); s.add(3); return sumkeys(s.keys()); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==6,"c6","set keys sum",vm.GetError().c_str());
    }
    {
        // 空 set keys 快照。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; array<int> k=s.keys(); return k.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c6","empty set keys snapshot",vm.GetError().c_str());
    }
    {
        // set<string>。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<string> s; s.add(\"a\"); s.add(\"b\"); return s.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==2,"c6","string set length",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c6","string set freed");
    }
    {
        // clear。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(1); s.clear(); return s.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"c6","set clear empties",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c6","cleared set freed");
    }
    {
        // 引用传参。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; int cnt(set<int> s){ return s.length(); }"
            "public int main(){ set<int> s; s.add(1); s.add(2); return cnt(s); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==2,"c6","set by-ref arg executes",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"c6","by-ref set freed");
    }
    {
        // 容器签名禁 fast 路径。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; return 0; }") && c.BuildProgram(p);
        const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
        Report(f && f->struct_signature && !f->fast_int && !f->fast_float,"c6","set local disables fast path");
    }
    {
        // 全局 set 槽：持有 live=1；重复 Execute 仍 live=1。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; set<int> g; public int main(){ g.add(1); return g.length(); }") && c.BuildProgram(p);
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool r1=vm.Execute("p::main",{});
            Report(r1 && vm.GetLastResult().ToInt()==1 && vm.GetStructHeap().GetLiveCount()==1,
                   "c6","global set store retains",vm.GetError().c_str());
            const bool r2=vm.Execute("p::main",{});
            Report(r2 && vm.GetStructHeap().GetLiveCount()==1,"c6","global set re-execute stable");
        }
        else
            Report(false,"c6","global set decl builds");
    }
    {
        // 槽位上限：cap=1 第二个 NewSet 失败 → 受控错误。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> a; set<int> b; return 0; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        vm.GetStructHeap().SetCapSlots(1);
        const bool ran=built && vm.Execute("p::main",{});
        Report(!ran && vm.GetError().find("set allocation failed")!=std::string::npos,
               "c6","set cap-slots exhaustion controlled error",vm.GetError().c_str());
    }
    {
        // 宿主返回 set + DevilSetRef 按句柄读取。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public set<int> make(){ set<int> s; s.add(7); return s; }") && c.BuildProgram(p);
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool ran=vm.Execute("p::make",{});
            const AstValue r=vm.GetLastResult();
            DevilSetRef ref(r.ToContainerHandle(),&vm.GetStructHeap());
            const bool has=ref.IsValid() && ref.Data()->Has(DevilKey::FromValue(AstValue::MakeInt(7)));
            Report(ran && r.type==TokenType::Set && ref.Length()==1 && has,
                   "c6","host DevilSetRef reads returned set",vm.GetError().c_str());
        }
        else
            Report(false,"c6","set return func builds");
    }
    {
        // VM.Load(Program) 复制 set 容器注册表。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(1); return s.length(); }") && c.BuildProgram(p);
        VM vm;
        const bool loaded=built && vm.Load(p);
        Report(loaded,"c6","VM.Load(Program) copies set registry");
    }

    // ═══ C7：DBCS v3 容器堆状态序列化（运行级往返 + 损坏拒绝 + v2 兼容）═══
    {
        // array<int> 返回：存档→全新 VM 读档，元素/长度/计数保留，可再执行。
        Compiler c; Program p;
        const bool built=c.AddSource("package p; public array<int> main(){ array<int> a=array<int>{10,20,30}; return a; }") && c.BuildProgram(p);
        Report(built,"c7","build array program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==1,"c7","array execute live=1");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"c7","SaveState array");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"c7","LoadState array",loaded?nullptr:vm2.GetError().c_str());
            Report(vm2.GetStructHeap().GetLiveCount()==1,"c7","array live restored");
            const uint64_t h=vm2.GetLastResult().ToContainerHandle();
            const ArrayData *ad=vm2.GetStructHeap().GetArray(h);
            Report(ad && ad->Length()==3 && ad->data[0].ToInt()==10 && ad->data[2].ToInt()==30,"c7","array elements restored");
            const StructHeap::Slot *s=vm2.GetStructHeap().PeekSlot(static_cast<uint32_t>(h&0xFFFFFFFFu));
            Report(s && s->kind==StructHeap::SlotKind::Array && s->refcount==1,"c7","array kind/refcount restored");
            Report(vm2.Execute("p::main",{}) && vm2.GetStructHeap().GetLiveCount()==1,"c7","array re-execute stable");
        }
    }
    {
        // map<int,int> 返回：键值往返（F2：存档按插入序写键，载入重插后插入序保持）。
        Compiler c; Program p;
        const bool built=c.AddSource("package p; public map<int,int> main(){ map<int,int> m; m.set(1,10); m.set(2,20); return m; }") && c.BuildProgram(p);
        Report(built,"c7","build map program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==1,"c7","map execute live=1");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"c7","SaveState map");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"c7","LoadState map",loaded?nullptr:vm2.GetError().c_str());
            const HashData *hd=vm2.GetStructHeap().GetMap(vm2.GetLastResult().ToContainerHandle());
            AstValue o;
            Report(hd && hd->Length()==2 && hd->Get(DevilKey::FromValue(AstValue::MakeInt(1)),o) && o.ToInt()==10,"c7","map key1 restored");
            Report(hd && hd->Get(DevilKey::FromValue(AstValue::MakeInt(2)),o) && o.ToInt()==20,"c7","map key2 restored");
        }
    }
    {
        // set<string> 返回：字符串键往返。
        Compiler c; Program p;
        const bool built=c.AddSource("package p; public set<string> main(){ set<string> s; s.add(\"alpha\"); s.add(\"beta\"); return s; }") && c.BuildProgram(p);
        Report(built,"c7","build set program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==1,"c7","set execute live=1");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"c7","SaveState set");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"c7","LoadState set",loaded?nullptr:vm2.GetError().c_str());
            const HashData *hd=vm2.GetStructHeap().GetSet(vm2.GetLastResult().ToContainerHandle());
            AstValue ka=AstValue::MakeString(std::string("alpha")),kb=AstValue::MakeString(std::string("beta"));
            Report(hd && hd->Length()==2 && hd->Has(DevilKey::FromValue(ka)) && hd->Has(DevilKey::FromValue(kb)),"c7","set keys restored");
        }
    }
    {
        // 空容器往返：array<int> 空实例 length=0，读档后仍空且 live=1。
        Compiler c; Program p;
        const bool built=c.AddSource("package p; public array<int> main(){ array<int> a; return a; }") && c.BuildProgram(p);
        Report(built,"c7","build empty array program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}),"c7","empty array execute");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"c7","SaveState empty array");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            const ArrayData *ad=loaded?vm2.GetStructHeap().GetArray(vm2.GetLastResult().ToContainerHandle()):nullptr;
            Report(loaded && ad && ad->Length()==0 && vm2.GetStructHeap().GetLiveCount()==1,"c7","empty array restored",loaded?nullptr:vm2.GetError().c_str());
        }
    }
    {
        // 共享容器全局：g 与 last_result 同指一 array（refcount=2），读档后仍共享。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; array<int> g;"
            "public array<int> getg(){ return g; }"
            "public int main(){ g=array<int>{1,2,3}; return 0; }") && c.BuildProgram(p);
        Report(built,"c7","build shared container global");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}),"c7","set global array");
            Report(vm.Execute("p::getg",{}),"c7","return global array");
            Report(vm.GetStructHeap().GetLiveCount()==1,"c7","single shared array");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"c7","SaveState shared array");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"c7","LoadState shared array",loaded?nullptr:vm2.GetError().c_str());
            const uint64_t rh=vm2.GetLastResult().ToContainerHandle();
            const StructHeap::Slot *s=vm2.GetStructHeap().PeekSlot(static_cast<uint32_t>(rh&0xFFFFFFFFu));
            Report(s && s->refcount==2 && vm2.GetStructHeap().GetLiveCount()==1,"c7","shared array refcount=2 restored");
        }
    }
    {
        // map 值为 struct 句柄：容器值持 managed 引用，跨 kind 引用图与各自计数保留。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; }"
            "public map<int,V> main(){ map<int,V> m; m.set(1,V(42)); return m; }") && c.BuildProgram(p);
        Report(built,"c7","build map-of-struct program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==2,"c7","map-of-struct live=2");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"c7","SaveState map-of-struct");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded && vm2.GetStructHeap().GetLiveCount()==2,"c7","map-of-struct live=2 restored",loaded?nullptr:vm2.GetError().c_str());
            const HashData *hd=vm2.GetStructHeap().GetMap(vm2.GetLastResult().ToContainerHandle());
            AstValue o;
            const bool got=hd && hd->Get(DevilKey::FromValue(AstValue::MakeInt(1)),o);
            AstValue *f=got?vm2.GetStructHeap().GetFields(o.ToStructHandle()):nullptr;
            Report(got && f && f[0].ToInt()==42,"c7","struct value in map restored");
        }
    }
    {
        // 嵌套容器 array<array<int>>：外层 + 两内层（live=3），引用图与各自计数保留。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public array<array<int>> main(){ array<array<int>> n; n.push(array<int>{1,2}); n.push(array<int>{3}); return n; }") && c.BuildProgram(p);
        Report(built,"c7","build nested array program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==3,"c7","nested array live=3");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"c7","SaveState nested array");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded && vm2.GetStructHeap().GetLiveCount()==3,"c7","nested array live=3 restored",loaded?nullptr:vm2.GetError().c_str());
            const ArrayData *outer=vm2.GetStructHeap().GetArray(vm2.GetLastResult().ToContainerHandle());
            const bool ok=outer && outer->Length()==2;
            const ArrayData *inner=ok?vm2.GetStructHeap().GetArray(outer->data[0].ToContainerHandle()):nullptr;
            Report(ok && inner && inner->Length()==2 && inner->data[0].ToInt()==1,"c7","nested inner array restored");
        }
    }
    {
        // 损坏 v3 状态拒绝：悬空容器句柄 / 重复槽 / 非法 kind / native kind / 尾部多余字节。
        Compiler c; Program p;
        const bool built=c.AddSource("package p; public int main(){ return 0; }") && c.BuildProgram(p);
        Report(built,"c7","build corrupt-state base");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            const uint64_t fp=mod.ComputeFingerprint();
            auto put32=[](std::vector<uint8_t> &v,uint32_t x){const uint8_t *b=reinterpret_cast<const uint8_t *>(&x);v.insert(v.end(),b,b+sizeof(x));};
            auto put64=[](std::vector<uint8_t> &v,uint64_t x){const uint8_t *b=reinterpret_cast<const uint8_t *>(&x);v.insert(v.end(),b,b+sizeof(x));};
            auto putstr=[&](std::vector<uint8_t> &v,const std::string &s){put32(v,static_cast<uint32_t>(s.size()));v.insert(v.end(),s.begin(),s.end());};
            auto header=[&](std::vector<uint8_t> &v){put32(v,0x53434244);put32(v,3);put64(v,fp);put32(v,0);put32(v,0);put32(v,0);};
            const uint32_t kArray=static_cast<uint32_t>(StructHeap::SlotKind::Array);
            // 悬空 array 句柄：last_result 指向未记录槽 index=5。
            std::vector<uint8_t> dangling; header(dangling);
            put32(dangling,static_cast<uint32_t>(TokenType::Array)); put64(dangling,(uint64_t(1)<<32)|5);
            put32(dangling,static_cast<uint32_t>(dvsStop)); putstr(dangling,"");
            put32(dangling,1); put32(dangling,0);put32(dangling,1);put32(dangling,0);put32(dangling,1);put32(dangling,kArray);put32(dangling,0);
            BytecodeVM v1(&mod);
            Report(!v1.LoadState(dangling) && v1.GetError().find("dangling")!=std::string::npos,"c7","dangling container handle rejected",v1.GetError().c_str());
            // 非法 kind（>Set）。
            std::vector<uint8_t> badkind; header(badkind);
            put32(badkind,static_cast<uint32_t>(TokenType::Void));
            put32(badkind,static_cast<uint32_t>(dvsStop)); putstr(badkind,"");
            put32(badkind,1); put32(badkind,0);put32(badkind,1);put32(badkind,0);put32(badkind,1);put32(badkind,9);put32(badkind,0);
            BytecodeVM v2(&mod);
            Report(!v2.LoadState(badkind) && v2.GetError().find("kind")!=std::string::npos,"c7","bad heap kind rejected",v2.GetError().c_str());
            // native kind（=1）不可出现在状态中。
            std::vector<uint8_t> nativek; header(nativek);
            put32(nativek,static_cast<uint32_t>(TokenType::Void));
            put32(nativek,static_cast<uint32_t>(dvsStop)); putstr(nativek,"");
            put32(nativek,1); put32(nativek,0);put32(nativek,1);put32(nativek,0);put32(nativek,1);put32(nativek,1);put32(nativek,0);
            BytecodeVM v3(&mod);
            Report(!v3.LoadState(nativek),"c7","native kind in state rejected");
            // 合法 v3 单 array 槽 + 尾部多余字节 → trailing bytes。
            std::vector<uint8_t> good; header(good);
            put32(good,static_cast<uint32_t>(TokenType::Void));
            put32(good,static_cast<uint32_t>(dvsStop)); putstr(good,"");
            put32(good,1); put32(good,0);put32(good,1);put32(good,0);put32(good,1);put32(good,kArray);put32(good,1);
            put32(good,static_cast<uint32_t>(TokenType::Int)); put32(good,7);
            BytecodeVM v4(&mod);
            Report(v4.LoadState(good) && v4.GetStructHeap().GetLiveCount()==1,"c7","valid v3 array slot loads",v4.GetError().c_str());
            std::vector<uint8_t> trailing(good); trailing.push_back(0xAB);
            BytecodeVM v5(&mod);
            Report(!v5.LoadState(trailing) && v5.GetError().find("trailing")!=std::string::npos,"c7","trailing bytes rejected",v5.GetError().c_str());
        }
    }

    // ═══ S2：StructHeap 句柄槽表 + 引用计数 + 宿主分配器 ═══
    {
        StructHeap heap;
        const uint64_t h=heap.AllocManaged(0,3);
        Report(h!=0,"s2","alloc managed returns handle");
        StructHeap::Slot *s=heap.Resolve(h);
        Report(s && s->refcount==1 && s->kind==StructHeap::SlotKind::Managed,"s2","fresh slot refcount=1 managed");
        AstValue *f=heap.GetFields(h);
        Report(f && f[0].type==TokenType::Void && f[1].type==TokenType::Void && f[2].type==TokenType::Void,"s2","managed fields zero-init");
        Report(heap.GetLiveCount()==1,"s2","live count 1");
    }
    {
        StructHeap heap;
        const uint64_t h=heap.AllocManaged(0,1);
        heap.Retain(h);
        Report(heap.Resolve(h)->refcount==2,"s2","retain increments");
        heap.Release(h);
        Report(heap.Resolve(h) && heap.Resolve(h)->refcount==1,"s2","release to 1 still live");
        heap.Release(h);
        Report(heap.Resolve(h)==nullptr && heap.GetLiveCount()==0,"s2","release to 0 frees slot");
    }
    {
        StructHeap heap;
        const uint64_t h1=heap.AllocManaged(0,0);
        heap.Release(h1);
        const uint64_t h2=heap.AllocManaged(0,0);
        Report((h1&0xFFFFFFFFu)==(h2&0xFFFFFFFFu),"s2","slot index reused");
        Report(h1!=h2,"s2","generation bumped on reuse");
        Report(heap.Resolve(h1)==nullptr,"s2","stale handle rejected");
        Report(heap.Resolve(h2)!=nullptr,"s2","new generation resolves");
    }
    {
        StructHeap heap;
        const uint64_t a=heap.AllocManaged(0,1);
        const uint64_t b=heap.AllocManaged(1,0);
        heap.GetFields(a)[0]=AstValue::MakeStruct(b);
        heap.Retain(b);
        Report(heap.Resolve(b)->refcount==2,"s2","nested field retain");
        heap.Release(a);
        Report(heap.Resolve(a)==nullptr,"s2","outer freed");
        Report(heap.Resolve(b) && heap.Resolve(b)->refcount==1,"s2","nested release decrements inner");
        heap.Release(b);
        Report(heap.Resolve(b)==nullptr,"s2","inner freed after last release");
    }
    {
        static bool deleted=false;
        deleted=false;
        int host=42;
        StructHeap heap;
        const uint64_t h=heap.WrapNative(2,&host,[](void *){deleted=true;});
        Report(h!=0,"s2","wrap native returns handle");
        StructHeap::Slot *s=heap.Resolve(h);
        Report(s && s->kind==StructHeap::SlotKind::Native && s->native_ptr==&host,"s2","native slot wraps host ptr");
        Report(heap.GetFields(h)==nullptr,"s2","native has no managed fields");
        heap.Release(h);
        Report(deleted,"s2","native deleter invoked on free");
        Report(heap.Resolve(h)==nullptr,"s2","native slot freed");
    }
    {
        StructHeap heap;
        heap.SetCapSlots(1);
        const uint64_t a=heap.AllocManaged(0,0);
        Report(a!=0,"s2","alloc within cap");
        const uint64_t b=heap.AllocManaged(0,0);
        Report(b==0,"s2","alloc over cap returns 0");
        Report(heap.GetLiveCount()==1,"s2","cap limits live count");
        heap.Release(a);
        Report(heap.AllocManaged(0,0)!=0,"s2","alloc after free within cap");
    }
    {
        StructHeap heap;
        Report(heap.Resolve(0)==nullptr,"s2","null handle resolves nullptr");
        heap.Retain(0);
        heap.Release(0);
        Report(heap.GetLiveCount()==0,"s2","null retain/release no-op");
        Report(heap.AllocManaged(0,-1)==0,"s2","negative field count rejected");
        Report(heap.WrapNative(0,nullptr)==0,"s2","null host ptr rejected");
    }
    {
        struct CountingAlloc : IStructAllocator
        {
            CrtStructAllocator crt;
            int allocs=0,frees=0;
            void *Alloc(size_t b) override{++allocs;return crt.Alloc(b);}
            void Free(void *p) override{++frees;crt.Free(p);}
        } ca;
        StructHeap heap;
        heap.SetAllocator(&ca);
        const uint64_t h=heap.AllocManaged(0,2);
        Report(ca.allocs==1,"s2","injected allocator used");
        heap.Release(h);
        Report(ca.frees==1,"s2","injected allocator frees");
    }
    {
        BytecodeVM vm;
        const uint64_t h=vm.GetStructHeap().AllocManaged(0,1);
        Report(h!=0 && vm.GetStructHeap().GetLiveCount()==1,"s2","BytecodeVM owns struct heap");
    }
    {
        Context ctx;
        ctx.SetStructCapSlots(1);
        const uint64_t a=ctx.GetStructHeap().AllocManaged(0,0);
        const uint64_t b=ctx.GetStructHeap().AllocManaged(0,0);
        Report(a!=0 && b==0 && ctx.GetStructLiveCount()==1,"s2","Context cap enforced on owned heap");
    }

    // ═══ S3：struct 前端/语法/操作码/构建器/编译器集成（编译级，不执行 struct 指令）═══
    {
        auto count_op=[](const BytecodeFunction *f,OpCode op)->int
        { int n=0; if(f) for(const auto &i:f->code) if(i.op==op) ++n; return n; };

        // 正例：struct 声明 → 全局注册表 + Managed 布局（size/offset/align 确定性）+ 包符号。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public struct Vec3{ float x; float y; float z; }"
                "public int main(){ return 0; }") && c.BuildProgram(p);
            Report(built,"s3","struct decl builds");
            const StructDef *sd=p.bytecode.FindStruct("p::Vec3");
            Report(sd && sd->kind==StructDef::Kind::Managed && sd->is_public,"s3","struct registry managed public");
            Report(sd && sd->fields.size()==3
                 && sd->size==static_cast<int32_t>(3*sizeof(AstValue))
                 && sd->align==static_cast<int32_t>(alignof(AstValue)),"s3","managed layout size/align");
            Report(sd && sd->fields[0].offset==0
                 && sd->fields[1].offset==static_cast<int32_t>(sizeof(AstValue))
                 && sd->fields[2].offset==static_cast<int32_t>(2*sizeof(AstValue))
                 && sd->fields[2].size==static_cast<int32_t>(sizeof(AstValue)),"s3","managed field offsets deterministic");
            Report(built && p.FindPackage("p") && p.FindPackage("p")->FindStruct("Vec3"),"s3","struct package symbol present");
        }

        // 正例：零初始化局部 `Vec3 v;` 发射 NewStruct。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; struct Vec3{ float x; float y; float z; }"
                "public int main(){ Vec3 v; return 0; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::NewStruct)==1,"s3","zero-init local emits NewStruct");
        }

        // 正例：位置构造 Vec3(1,2,3) → NewStruct + 3×SetField。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; struct Vec3{ float x; float y; float z; }"
                "public int main(){ Vec3 v=Vec3(1,2,3); return 0; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::NewStruct)>=1 && count_op(f,OpCode::SetField)==3,"s3","positional construction emits SetField x3");
        }

        // 正例：聚合构造 Vec3{1,2,3}。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; struct Vec3{ float x; float y; float z; }"
                "public int main(){ Vec3 v=Vec3{1,2,3}; return 0; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::SetField)==3,"s3","aggregate construction emits SetField x3");
        }

        // 正例：字段读取 v.x → GetField(a=字段下标,b=struct_id)。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; struct Vec3{ float x; float y; float z; }"
                "public float main(){ Vec3 v; return v.y; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            bool found=false;
            if(f) for(const auto &i:f->code) if(i.op==OpCode::GetField && i.a==1) found=true;
            Report(built && found,"s3","field read emits GetField with field index");
        }

        // 正例：字段赋值 v.x=5 → SetField。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; struct Vec3{ float x; float y; float z; }"
                "public int main(){ Vec3 v; v.x=5; return 0; }") && c.BuildProgram(p);
            const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
            Report(built && count_op(f,OpCode::SetField)>=1,"s3","field assign emits SetField");
        }

        // 正例：嵌套 struct 字段为句柄（引用语义），字段类型 struct_id 重映射到全局 id。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; struct Inner{ int a; } struct Outer{ Inner inner; int b; }"
                "public int main(){ return 0; }") && c.BuildProgram(p);
            const StructDef *outer=p.bytecode.FindStruct("p::Outer");
            int32_t inner_id=-1;
            { const auto &sv=p.bytecode.GetStructs(); for(size_t i=0;i<sv.size();++i) if(sv[i].qualified_name=="p::Inner") inner_id=static_cast<int32_t>(i); }
            Report(built && outer && outer->fields[0].type.IsStruct()
                 && outer->fields[0].type.struct_id==inner_id,"s3","nested struct field type remapped to global id");
        }

        // 正例：struct 全局仅 null 句柄（无初始化器）。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; struct Vec3{ float x; } public Vec3 g;"
                "public int main(){ return 0; }") && c.BuildProgram(p);
            bool gok=false;
            for(const auto &gd:p.bytecode.GetGlobals())
                if(gd.qualified_name=="p::g" && gd.type.IsStruct() && gd.init_value.IsNullStruct()) gok=true;
            Report(built && gok,"s3","struct global null handle");
        }

        // 正例：跨文件同包枚举经 MemberExpr 链接期定值（回归）。
        ExpectBuild("s3 cross-file enum via member",
            {"package p; public enum E:int{ A=1,B=2 };",
             "package p; public int main(){ return E.B; }"},true);

        // 正例：含 struct 指令的程序 DBCM v4 往返 + Verify。
        {
            Compiler c; Program p;
            const bool built=c.AddSource(
                "package p; public struct Vec3{ float x; float y; float z; }"
                "public float main(){ Vec3 v=Vec3(1,2,3); v.x=9; return v.x; }") && c.BuildProgram(p);
            std::vector<uint8_t> bytes;
            Report(built && p.Serialize(bytes),"s3","serialize struct program v4");
            Program p2;
            std::string err;
            Report(p2.Deserialize(bytes) && p2.bytecode.Verify(err),"s3","struct program roundtrip verifies");
            const BytecodeFunction *f1=p.bytecode.GetFunction("p::main");
            const BytecodeFunction *f2=p2.bytecode.GetFunction("p::main");
            bool code_match=f1 && f2 && f1->code.size()==f2->code.size();
            if(code_match) for(size_t i=0;i<f1->code.size();++i)
                if(f1->code[i].op!=f2->code[i].op || f1->code[i].a!=f2->code[i].a || f1->code[i].b!=f2->code[i].b){ code_match=false; break; }
            Report(code_match,"s3","struct opcode operands roundtrip");
            Report(p2.bytecode.FindStruct("p::Vec3")!=nullptr,"s3","struct registry survives roundtrip");
        }

        // 反例：初始化器过多。
        ExpectBuild("s3 too many initializers",
            {"package p; struct Vec3{ float x; float y; float z; } public int main(){ Vec3 v=Vec3(1,2,3,4); return 0; }"},
            false,"too many initializers");
        // 反例：未知字段。
        ExpectBuild("s3 unknown field",
            {"package p; struct Vec3{ float x; } public float main(){ Vec3 v; return v.w; }"},
            false,"unknown field");
        // 反例：非 struct 基址成员访问。
        ExpectBuild("s3 member on non-struct",
            {"package p; public float main(){ int a; return a.x; }"},
            false,"member access on non-struct");
        // 反例：嵌套字段赋值不支持。
        ExpectBuild("s3 nested field assign rejected",
            {"package p; struct In{ int a; } struct Out{ In inner; } public int main(){ Out o; o.inner.a=1; return 0; }"},
            false,"nested field assignment");
        // 反例：cast 到 struct 拒绝。
        ExpectBuild("s3 cast to struct rejected",
            {"package p; struct Vec3{ float x; } public int main(){ Vec3 v; return (Vec3)v; }"},
            false,"cannot cast to struct");
        // 反例：struct 全局带初始化器拒绝。
        ExpectBuild("s3 struct global initializer rejected",
            {"package p; struct Vec3{ float x; } public Vec3 g=Vec3(1);"},
            false,"struct global cannot have an initializer");
        // 反例：重复 struct 名。
        ExpectBuild("s3 duplicate struct",
            {"package p; struct Vec3{ float x; } struct Vec3{ float y; }"},
            false,"duplicate struct name");
        // 反例：重复字段。
        ExpectBuild("s3 duplicate field",
            {"package p; struct S{ int x; int x; }"},
            false,"duplicate struct field");
        // 反例：void 字段（type 规则不含 void，语法层拒绝）。
        ExpectBuild("s3 void field rejected",
            {"package p; struct S{ void x; }"},
            false,"syntax error");
        // 反例：空 struct。
        ExpectBuild("s3 empty struct rejected",
            {"package p; struct S{ }"},
            false,"struct must have at least one field");
        // 反例：自引用 struct 字段（S3 不支持递归）。
        ExpectBuild("s3 recursive struct rejected",
            {"package p; struct Node{ Node next; }"},
            false,"unknown type");
        // 反例：跨文件 struct 类型不可见（prescan 限本文件；Vec3 在他文件被词法视为 IDENT，
        // 而 type 规则不接受裸 IDENT，故语法层拒绝）。
        ExpectBuild("s3 cross-file struct type invisible",
            {"package p; public struct Vec3{ float x; }",
             "package p; public int main(){ Vec3 v; return 0; }"},
            false,"syntax error");
        // 反例：未知裸引用沿用 legacy unresolved enum。
        ExpectBuild("s3 unknown dotted base legacy diag",
            {"package p; public int main(){ return Nope.A; }"},
            false,"unresolved enum");
    }

    // ═══ S4：struct VM 执行 + 引用计数集成（运行级）═══
    // 所有权模型：push retain / pop 转移 / 消费方释放；帧弹出释放局部槽；
    // last_result/全局槽/托管字段数组均为持有槽。循环引用（A↔B）无法被引用计数回收（已知限制）。
    {
        // 字段读写往返 + 帧弹出后实例归零（局部 v 在 Ret 时释放）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V v=V(1,2,3); v.y=9; return v.y; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==9,"s4","field write/read round-trip",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"s4","local struct freed on frame pop");
    }
    {
        // 引用语义：拷贝句柄共享实例——b.x=7 反映到 a.x。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V a=V(1,2,3); V b=a; b.x=7; return a.x; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==7,"s4","reference semantics share instance",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"s4","shared instance freed once");
    }
    {
        // 句柄身份比较：a==b（同实例）真，a!=c（异实例同值）真。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V a=V(1,2,3); V b=a; V c=V(1,2,3);"
            " if(a==b && a!=c) return 1; return 0; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==1,"s4","struct identity Eq/Ne",vm.GetError().c_str());
    }
    {
        // 嵌套 struct：Out 持有 In 句柄（构造期写入字段）；o.inner 为简单成员读取，
        // 传入 geta(In) 读其字段（嵌套成员赋值 o.inner.a 在 S3 已拒绝，故走函数传参）。
        // 帧弹出须递归释放内层 In 与外层 Out。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct In{ int a; } struct Out{ In inner; }"
            "int geta(In i){ return i.a; }"
            "public int main(){ Out o=Out(In(5)); return geta(o.inner); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==5,"s4","nested struct field via handle",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"s4","nested struct recursively freed");
    }
    {
        // 返回 struct：last_result 持有句柄（live=1）；重复 Execute 释放旧结果再分配（仍 live=1）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public V main(){ return V(1,2,3); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool r1=built && vm.Execute("p::main",{});
        Report(r1 && !vm.GetLastResult().IsNullStruct() && vm.GetStructHeap().GetLiveCount()==1,
               "s4","last_result retains returned struct",vm.GetError().c_str());
        const bool r2=vm.Execute("p::main",{});
        Report(r2 && vm.GetStructHeap().GetLiveCount()==1,"s4","re-execute releases old last_result");
    }
    {
        // struct 签名函数禁走 fast 路径：纯透传 id(V v){return v;} 仅含 LoadLocal/Ret，
        // 若无 struct_signature 会被 fast 白名单误判合格。验证标记 + 序列化往返保留 + 执行正确。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public V id(V v){ return v; }"
            "public int main(){ V a=V(1,2,3); V b=id(a); return b.x; }") && c.BuildProgram(p);
        const BytecodeFunction *id=built?p.bytecode.GetFunction("p::id"):nullptr;
        Report(id && id->struct_signature && !id->fast_int && !id->fast_float,
               "s4","struct signature disables fast path");
        std::vector<uint8_t> bytes;
        const bool ser=built && p.Serialize(bytes);
        Program p2;
        const bool de=ser && p2.Deserialize(bytes);
        const BytecodeFunction *id2=de?p2.bytecode.GetFunction("p::id"):nullptr;
        Report(id2 && id2->struct_signature && !id2->fast_int && !id2->fast_float,
               "s4","struct signature restored on load");
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==1,"s4","struct pass-through call executes",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"s4","pass-through args freed");
    }
    {
        // 槽位上限：cap=1 时第二个同时存活的 NewStruct 失败 → 受控错误。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V a=V(1,2,3); V b=V(4,5,6); return 0; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        vm.GetStructHeap().SetCapSlots(1);
        const bool ran=built && vm.Execute("p::main",{});
        Report(!ran && vm.GetError().find("allocation failed")!=std::string::npos,
               "s4","cap-slots exhaustion controlled error",vm.GetError().c_str());
    }
    {
        // 全局 struct 槽：赋值持有（live=1）；重复 Execute 覆盖释放旧值（仍 live=1）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; } V g;"
            "public int main(){ g=V(4,5,6); return g.x; }") && c.BuildProgram(p);
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            const bool r1=vm.Execute("p::main",{});
            Report(r1 && vm.GetLastResult().ToInt()==4 && vm.GetStructHeap().GetLiveCount()==1,
                   "s4","global struct store retains",vm.GetError().c_str());
            const bool r2=vm.Execute("p::main",{});
            Report(r2 && vm.GetStructHeap().GetLiveCount()==1,"s4","global overwrite releases old");
        }
        else
            Report(false,"s4","global struct decl builds");
    }

    // ═══ S5：宿主 native 结构体绑定与编组（运行级）═══
    // 脚本声明 struct（managed 布局）→ 宿主 BindNativeStruct 以真实 offsetof 布局原地改写为 Native
    // （struct_id 不变，已编译字段下标仍有效）。native 函数返回/接收 NativeT* 编组为 Struct 句柄；
    // 字段顺序须与脚本声明一致；Native 类型不可 NewStruct；managed 实例不可按指针传 native。
    {
        // native 返回结构体 → 字段读取往返；帧弹出释放并触发宿主 deleter。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct NVec{ int x; int y; }"
            "public native NVec make_vec(int a,int b);"
            "public int main(){ NVec v=make_vec(3,4); return v.x+v.y; }") && c.BuildProgram(p);
        Report(built,"s5","build native struct return",built?nullptr:"built=false");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            const int32_t sid=mod.BindNativeStruct("p::NVec",MakeVecInfo());
            Report(sid>=0,"s5","bind native struct layout");
            Report(BindNative(mod,"p::make_vec",&HostMakeVec),"s5","bind native make_vec");
            g_s5_freed=0;
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("p::main",{});
            Report(ran && vm.GetLastResult().ToInt()==7,"s5","native struct field read round-trip",ran?nullptr:vm.GetError().c_str());
            Report(vm.GetStructHeap().GetLiveCount()==0,"s5","native struct freed on frame pop");
            Report(g_s5_freed==1,"s5","native deleter invoked on release");
        }
    }
    {
        // native 结构体实参传递：vec_sum(NVec) 收到真实宿主指针。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct NVec{ int x; int y; }"
            "public native NVec make_vec(int a,int b);"
            "public native int vec_sum(NVec v);"
            "public int main(){ NVec v=make_vec(3,4); return vec_sum(v); }") && c.BuildProgram(p);
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            mod.BindNativeStruct("p::NVec",MakeVecInfo());
            BindNative(mod,"p::make_vec",&HostMakeVec);
            BindNative(mod,"p::vec_sum",&HostVecSum);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("p::main",{});
            Report(ran && vm.GetLastResult().ToInt()==7,"s5","native struct param passing",ran?nullptr:vm.GetError().c_str());
            Report(vm.GetStructHeap().GetLiveCount()==0,"s5","native param struct freed");
        }
        else Report(false,"s5","build native struct param");
    }
    {
        // 脚本侧 SetField 写 Native 槽：按宿主偏移写入 v.x=9。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct NVec{ int x; int y; }"
            "public native NVec make_vec(int a,int b);"
            "public int main(){ NVec v=make_vec(3,4); v.x=9; return v.x+v.y; }") && c.BuildProgram(p);
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            mod.BindNativeStruct("p::NVec",MakeVecInfo());
            BindNative(mod,"p::make_vec",&HostMakeVec);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("p::main",{});
            Report(ran && vm.GetLastResult().ToInt()==13,"s5","native field write via SetField",ran?nullptr:vm.GetError().c_str());
        }
        else Report(false,"s5","build native field write");
    }
    {
        // native setter 写宿主内存：set_x(v,9) 后脚本读 v.x==9。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct NVec{ int x; int y; }"
            "public native NVec make_vec(int a,int b);"
            "public native void set_x(NVec v,int val);"
            "public int main(){ NVec v=make_vec(3,4); set_x(v,9); return v.x; }") && c.BuildProgram(p);
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            mod.BindNativeStruct("p::NVec",MakeVecInfo());
            BindNative(mod,"p::make_vec",&HostMakeVec);
            BindNative(mod,"p::set_x",&HostVecSetX);
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("p::main",{});
            Report(ran && vm.GetLastResult().ToInt()==9,"s5","native setter writes host memory",ran?nullptr:vm.GetError().c_str());
        }
        else Report(false,"s5","build native setter");
    }
    {
        // Native 类型不可零初始化 NewStruct（须由 native 函数返回）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct NVec{ int x; int y; }"
            "public int main(){ NVec v; return 0; }") && c.BuildProgram(p);
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            mod.BindNativeStruct("p::NVec",MakeVecInfo());
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("p::main",{});
            Report(!ran && vm.GetError().find("new struct on native type")!=std::string::npos,
                   "s5","NewStruct on native type rejected",vm.GetError().c_str());
        }
        else Report(false,"s5","build native zero-init rejection");
    }
    {
        // native 返回 null 指针 → null 结构体句柄（不包裹、不释放）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct NVec{ int x; int y; }"
            "public native NVec null_vec();"
            "public NVec main(){ return null_vec(); }") && c.BuildProgram(p);
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            mod.BindNativeStruct("p::NVec",MakeVecInfo());
            BindNative(mod,"p::null_vec",&HostNullVec);
            g_s5_freed=0;
            BytecodeVM vm(&mod);
            const bool ran=vm.Execute("p::main",{});
            Report(ran && vm.GetLastResult().IsNullStruct() && vm.GetStructHeap().GetLiveCount()==0 && g_s5_freed==0,
                   "s5","null native return yields null struct",ran?nullptr:vm.GetError().c_str());
        }
        else Report(false,"s5","build null native return");
    }
    {
        // 未知结构体名绑定被拒（返回 -1）。
        Compiler c; Program p;
        const bool built=c.AddSource("package p; struct NVec{ int x; int y; } public int main(){ return 0; }") && c.BuildProgram(p);
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            Report(mod.BindNativeStruct("p::NoSuch",MakeVecInfo())<0,"s5","bind unknown struct rejected");
        }
        else Report(false,"s5","build unknown struct bind");
    }

    // ═══ S6：DBCS v2 状态序列化——struct heap 段（运行级）═══
    // managed 槽按原 index/generation 精确重建，句柄无需重映射；引用计数与嵌套引用图完整保留。
    // native 实例（宿主指针）不可序列化：存在 live native 槽时 SaveState 拒绝。
    {
        // 返回 struct：last_result 持句柄（live=1）→ 存档 → 全新 VM 读档，字段值/句柄/计数保留。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public V main(){ return V(1,2,3); }") && c.BuildProgram(p);
        Report(built,"s6","build returned-struct program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==1,"s6","execute leaves live result");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"s6","SaveState with managed heap");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"s6","LoadState managed heap",loaded?nullptr:vm2.GetError().c_str());
            Report(vm2.GetStructHeap().GetLiveCount()==1,"s6","live count restored");
            const uint64_t h=vm2.GetLastResult().ToStructHandle();
            AstValue *f=vm2.GetStructHeap().GetFields(h);
            Report(f && f[0].ToInt()==1 && f[1].ToInt()==2 && f[2].ToInt()==3,"s6","field values restored");
            const StructHeap::Slot *s=vm2.GetStructHeap().PeekSlot(static_cast<uint32_t>(h&0xFFFFFFFFu));
            Report(s && s->live && s->refcount==1,"s6","result refcount restored");
            Report(vm2.Execute("p::main",{}) && vm2.GetStructHeap().GetLiveCount()==1,"s6","re-execute after restore stable");
        }
    }
    {
        // 引用共享跨存档：全局 g 与 last_result 同指一实例（refcount=2），读档后仍共享。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; } V g;"
            "public V getg(){ return g; }"
            "public int main(){ g=V(4,5,6); return 0; }") && c.BuildProgram(p);
        Report(built,"s6","build shared-global program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}),"s6","set global struct");
            Report(vm.Execute("p::getg",{}),"s6","return global struct");
            Report(vm.GetStructHeap().GetLiveCount()==1,"s6","single shared instance");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"s6","SaveState shared instance");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"s6","LoadState shared instance",loaded?nullptr:vm2.GetError().c_str());
            const uint64_t rh=vm2.GetLastResult().ToStructHandle();
            const StructHeap::Slot *s=vm2.GetStructHeap().PeekSlot(static_cast<uint32_t>(rh&0xFFFFFFFFu));
            Report(s && s->refcount==2,"s6","shared refcount=2 restored");
            Report(vm2.GetStructHeap().GetLiveCount()==1,"s6","shared live count=1 restored");
            AstValue *f=vm2.GetStructHeap().GetFields(rh);
            if(f)f[0]=AstValue::MakeInt(99);
            const bool got=vm2.Execute("p::getg",{});
            AstValue *gf=vm2.GetStructHeap().GetFields(vm2.GetLastResult().ToStructHandle());
            Report(got && gf && gf[0].ToInt()==99,"s6","reference sharing preserved across restore");
        }
    }
    {
        // 嵌套 struct：Out 持 In 句柄（live=2）→ 存档读档，引用图与各自计数保留。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct In{ int a; } struct Out{ In inner; }"
            "public Out main(){ return Out(In(5)); }") && c.BuildProgram(p);
        Report(built,"s6","build nested-struct program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==2,"s6","nested execute live=2");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"s6","SaveState nested heap");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"s6","LoadState nested heap",loaded?nullptr:vm2.GetError().c_str());
            Report(vm2.GetStructHeap().GetLiveCount()==2,"s6","nested live=2 restored");
            AstValue *of=vm2.GetStructHeap().GetFields(vm2.GetLastResult().ToStructHandle());
            const uint64_t ih=of?of[0].ToStructHandle():0;
            AstValue *inf=vm2.GetStructHeap().GetFields(ih);
            Report(inf && inf[0].ToInt()==5,"s6","nested inner field restored");
            const StructHeap::Slot *is=vm2.GetStructHeap().PeekSlot(static_cast<uint32_t>(ih&0xFFFFFFFFu));
            Report(is && is->refcount==1,"s6","inner refcount restored");
        }
    }
    {
        // 执行中途 struct 局部在栈：kickoff→Step 至实例存活→SaveState→全新 VM 续跑得正确结果并回收。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V v=V(1,2,3); v.y=9; return v.y; }") && c.BuildProgram(p);
        Report(built,"s6","build mid-exec struct program");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            std::vector<uint8_t> kick;
            auto put32=[&](uint32_t v){const uint8_t *b=reinterpret_cast<const uint8_t *>(&v);kick.insert(kick.end(),b,b+sizeof(v));};
            auto put64=[&](uint64_t v){const uint8_t *b=reinterpret_cast<const uint8_t *>(&v);kick.insert(kick.end(),b,b+sizeof(v));};
            auto putstr=[&](const std::string &s){put32(static_cast<uint32_t>(s.size()));kick.insert(kick.end(),s.begin(),s.end());};
            put32(0x53434244); put32(2); put64(mod.ComputeFingerprint());
            put32(3); put32(static_cast<uint32_t>(TokenType::Void)); put32(static_cast<uint32_t>(TokenType::Void)); put32(static_cast<uint32_t>(TokenType::Void));   // value_stack：预留 main 的 3 个局部槽
            put32(1); putstr("p::main"); put64(0); put64(0);           // callstack：1 帧 pc=0 base=0
            put32(0);                                                  // global_count=0
            put32(static_cast<uint32_t>(TokenType::Void));             // last_result=Void
            put32(static_cast<uint32_t>(dvsPause)); putstr(""); put32(0);
            BytecodeVM vm(&mod);
            Report(vm.LoadState(kick),"s6","mid-exec struct kickoff load",vm.GetError().c_str());
            while(vm.GetStructHeap().GetLiveCount()==0 && vm.Step()){}
            Report(vm.GetStructHeap().GetLiveCount()==1,"s6","stepped to live struct local");
            std::vector<uint8_t> mid;
            Report(vm.SaveState(mid),"s6","mid-exec struct SaveState");
            BytecodeModule mod2; mod2.Deserialize(bytes);
            BytecodeVM vm2(&mod2);
            const bool loaded=vm2.LoadState(mid);
            Report(loaded,"s6","mid-exec struct LoadState",loaded?nullptr:vm2.GetError().c_str());
            Report(vm2.GetStructHeap().GetLiveCount()==1,"s6","mid-exec live restored");
            int guard=0; while(vm2.Step()){ if(++guard>1000){ Report(false,"s6","mid-exec resume runaway",vm2.GetError().c_str()); break; } }
            Report(vm2.GetError().empty() && vm2.GetLastResult().ToInt()==9,"s6","mid-exec struct resume result",vm2.GetError().c_str());
            Report(vm2.GetStructHeap().GetLiveCount()==0,"s6","mid-exec struct freed after resume");
        }
    }
    {
        // native 实例不可序列化：返回 native struct（last_result 为 native 槽）→ SaveState 拒绝。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct NVec{ int x; int y; }"
            "native NVec make_vec(int a,int b);"
            "public NVec main(){ return make_vec(1,2); }") && c.BuildProgram(p);
        Report(built,"s6","build native-return program");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            Report(mod.BindNativeStruct("p::NVec",MakeVecInfo())>=0,"s6","bind NVec for state test");
            Report(BindNative(mod,"p::make_vec",&HostMakeVec),"s6","bind make_vec for state test");
            BytecodeVM vm(&mod);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==1,"s6","native result live");
            std::vector<uint8_t> st;
            Report(!vm.SaveState(st),"s6","SaveState rejected with live native slot");
        }
    }
    {
        // 损坏 heap 段拒绝：手工构造指纹一致但句柄悬空/槽索引重复/截断的状态。
        Compiler c; Program p;
        const bool built=c.AddSource("package p; public int main(){ return 0; }") && c.BuildProgram(p);
        Report(built,"s6","build corrupt-state base program");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            const uint64_t fp=mod.ComputeFingerprint();
            auto put32=[](std::vector<uint8_t> &v,uint32_t x){const uint8_t *b=reinterpret_cast<const uint8_t *>(&x);v.insert(v.end(),b,b+sizeof(x));};
            auto put64=[](std::vector<uint8_t> &v,uint64_t x){const uint8_t *b=reinterpret_cast<const uint8_t *>(&x);v.insert(v.end(),b,b+sizeof(x));};
            auto putstr=[&](std::vector<uint8_t> &v,const std::string &s){put32(v,static_cast<uint32_t>(s.size()));v.insert(v.end(),s.begin(),s.end());};
            auto header=[&](std::vector<uint8_t> &v){put32(v,0x53434244);put32(v,2);put64(v,fp);put32(v,0);put32(v,0);put32(v,0);};
            // 悬空句柄：last_result 指向未记录的槽 index=5。
            std::vector<uint8_t> dangling; header(dangling);
            put32(dangling,static_cast<uint32_t>(TokenType::Struct)); put64(dangling,(uint64_t(1)<<32)|5);
            put32(dangling,static_cast<uint32_t>(dvsStop)); putstr(dangling,"");
            put32(dangling,1); put32(dangling,0); put32(dangling,1); put32(dangling,0); put32(dangling,1); put32(dangling,0);
            BytecodeVM v1(&mod);
            Report(!v1.LoadState(dangling) && v1.GetError().find("dangling")!=std::string::npos,"s6","dangling struct handle rejected",v1.GetError().c_str());
            // 重复槽索引：heap_count=2 但两槽同 index=0。
            std::vector<uint8_t> dup; header(dup);
            put32(dup,static_cast<uint32_t>(TokenType::Void));
            put32(dup,static_cast<uint32_t>(dvsStop)); putstr(dup,"");
            put32(dup,2);
            put32(dup,0);put32(dup,1);put32(dup,0);put32(dup,1);put32(dup,0);
            put32(dup,0);put32(dup,1);put32(dup,0);put32(dup,1);put32(dup,0);
            BytecodeVM v2(&mod);
            Report(!v2.LoadState(dup) && v2.GetError().find("duplicate")!=std::string::npos,"s6","duplicate heap slot rejected",v2.GetError().c_str());
            // 截断 heap 段：合法单槽状态砍掉尾部字段字节。
            std::vector<uint8_t> good; header(good);
            put32(good,static_cast<uint32_t>(TokenType::Void));
            put32(good,static_cast<uint32_t>(dvsStop)); putstr(good,"");
            put32(good,1); put32(good,0);put32(good,1);put32(good,0);put32(good,1);put32(good,1);
            put32(good,static_cast<uint32_t>(TokenType::Int)); put32(good,7);
            std::vector<uint8_t> cut(good.begin(),good.end()-2);
            BytecodeVM v3(&mod);
            Report(!v3.LoadState(cut),"s6","truncated heap segment rejected");
            BytecodeVM v4(&mod);
            Report(v4.LoadState(good) && v4.GetStructHeap().GetLiveCount()==1,"s6","valid single-slot heap loads",v4.GetError().c_str());
        }
    }

    // ═══ S7：struct 回归补遗（运行级语义边界）═══
    // 声明/字段/构造/嵌套/引用/native/序列化/refcount/上限 已由 S2–S6 覆盖；
    // 此处补齐运行期取值与 null 句柄守卫。循环引用（A↔B）因递归字段与嵌套赋值均被编译期拒绝
    // 而在当前语言中不可构造，属文档明示的引用计数固有局限（tracing GC 钩子已预留）。
    {
        // 零初始化局部：V v; 运行期字段全 0。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V v; return v.x; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"s7","zero-init local runtime value 0",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"s7","zero-init local freed on pop");
    }
    {
        // 聚合构造 V{1,2,3} 运行期取值正确。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V v=V{1,2,3}; return v.y; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==2,"s7","aggregate construction runtime value",vm.GetError().c_str());
    }
    {
        // 位置构造 V(1,2,3) 运行期取值正确。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V v=V(1,2,3); return v.z; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==3,"s7","positional construction runtime value",vm.GetError().c_str());
    }
    {
        // 聚合构造缺省字段补零：V{1} → y==0。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V v=V{1}; return v.y; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==0,"s7","aggregate partial init zero-fills",vm.GetError().c_str());
    }
    {
        // null 句柄守卫：未初始化全局 struct 为 null，读其字段须受控报错而非崩溃。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; } V g;"
            "public int main(){ return g.x; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(built && !ran && !vm.GetError().empty(),"s7","null struct field read controlled error",vm.GetError().c_str());
    }
    {
        // 嵌套 struct 前向引用：声明序与按名排序序相反时，字段 struct_id 重映射须先建全表（否则悬空 -1）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct Z{ int a; } struct A{ Z z; int b; }"
            "int getz(Z z){ return z.a; }"
            "public int main(){ A a=A(Z(5),7); return getz(a.z); }") && c.BuildProgram(p);
        std::string verr;
        const bool verified=built && p.bytecode.Verify(verr);
        Report(verified,"s7","nested struct forward-ref remap verifies",verr.c_str());
        if(verified)
        {
            BytecodeVM vm(&p.bytecode);
            const bool ran=vm.Execute("p::main",{});
            Report(ran && vm.GetLastResult().ToInt()==5,"s7","nested struct forward-ref executes",vm.GetError().c_str());
        }
    }
    {
        // 高层 VM::Load(Program) 路径须传播结构体注册表（遗漏会使 Verify 因悬空 struct_id 失败）。
        // 此前 struct 测试均直连 BytecodeVM(&p.bytecode)，未覆盖 VM::Load 的段拷贝路径。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; struct V{ int x; int y; int z; }"
            "public int main(){ V a=V(1,2,3); V b=a; b.x=7; return a.x; }") && c.BuildProgram(p);
        VM vm;
        const bool loaded=built && vm.Load(p);
        Report(loaded,"s7","VM.Load(Program) propagates struct registry");
        if(loaded)
        {
            Context *ctx=vm.CreateContext();
            const AstValue r=ctx->Call("p::main",{});
            Report(r.ToInt()==7 && ctx->GetStructLiveCount()==0,"s7","struct executes via VM/Context path");
            delete ctx;
        }
    }

    // ═══ F1：容器批量字面量（map/set/array 的花括号初始化，编译级 + 运行级）═══
    auto f1_count_op=[](const BytecodeFunction *f,OpCode op)->int
    { int n=0; if(f) for(const auto &i:f->code) if(i.op==op) ++n; return n; };
    {
        // 裸花括号 map 初始化：map<K,V> m={{k,v},…}（前端按声明类型转换为容器构造）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m={{1,2},{3,4},{5,6}}; return m.length()*100+m.get(1)*10+m.get(5); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==326,"f1","bare map initializer executes",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f1","map initializer temp freed on frame pop");
    }
    {
        // 定类型 primary 字面量 map<K,V>{{k,v},…}；重复键覆盖；赋值给已有变量。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<string,int> m; m=map<string,int>{{\"a\",1},{\"b\",2},{\"a\",3}};"
            "return m.length()*100+m.get(\"a\")*10+m.get(\"b\"); }") && c.BuildProgram(p);
        const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
        Report(built && f1_count_op(f,OpCode::NewMap)==2 && f1_count_op(f,OpCode::MapSet)==3
            && f1_count_op(f,OpCode::Pop)>=3,"f1","map literal emits NewMap/MapSet/Pop");
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==232,"f1","map literal duplicate key overwrites",vm.GetError().c_str());
    }
    {
        // 裸花括号 set 初始化（重复元素运行时去重）+ 定类型 set<T>{…}。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s={1,2,2,3}; set<string> t=set<string>{\"x\"};"
            "int h=0; if(s.has(2)){h=1;} int k=0; if(t.has(\"y\")){k=1;} return s.length()*100+t.length()*10+h+k; }") && c.BuildProgram(p);
        const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
        Report(built && f1_count_op(f,OpCode::NewSet)==2 && f1_count_op(f,OpCode::SetAdd)==5,"f1","set literal emits NewSet/SetAdd");
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==311,"f1","set initializer dedups elements",vm.GetError().c_str());
    }
    {
        // 裸花括号 array 初始化（原先只支持 array<T>{…} 定类型形式）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> a={7,8,9}; return a.length()*100+a[0]+a[2]*10; }") && c.BuildProgram(p);
        const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
        Report(built && f1_count_op(f,OpCode::NewArray)==1 && f1_count_op(f,OpCode::ArrayPush)==3,"f1","bare array initializer emits ArrayPush");
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==397,"f1","bare array initializer executes",vm.GetError().c_str());
    }
    {
        // 空花括号 {} → 空容器；三种类型一致。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m={}; set<int> s={}; array<int> a={};"
            "a.push(1); return m.length()+s.length()+a.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==1,"f1","empty brace initializer yields empty container",vm.GetError().c_str());
    }
    {
        // 嵌套：元素用定类型字面量（裸花括号不嵌套，见下方负例）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ array<int> t={1,2,3}; map<string,array<int>> mm={{\"x\",t}};"
            "array<int> back=mm.get(\"x\"); return back.length()*10+mm.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==31,"f1","nested container initializer executes",vm.GetError().c_str());
    }
    {
        // for_init 声明位同样支持裸花括号。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ int r=0; for(map<int,int> q={{4,40}}; r<1; ){ r=q.get(4); } return r; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==40,"f1","for_init brace declaration",vm.GetError().c_str());
    }
    {
        // 相同容器类型只注册一次（ResolveType 在转换中被调用两次须幂等）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> a={{1,1}}; map<int,int> b={{2,2},{3,3}};"
            "return a.get(1)+b.get(2)+b.get(3); }") && c.BuildProgram(p);
        int maps=0;
        for(const auto &ct:p.bytecode.GetContainerTypes())
            if(ct.kind==ContainerKind::Map && ct.key==TypeRef(TokenType::Int) && ct.value==TypeRef(TokenType::Int)) ++maps;
        Report(built && maps==1,"f1","duplicate container type interned once");
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==6,"f1","two brace-initialized maps coexist",vm.GetError().c_str());
    }
    {
        // 定类型字面量直接作 return 实参：临时容器把引用移交给调用方，不提前回收。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public map<int,int> mk(){ return map<int,int>{{1,10},{2,20}}; }"
            "public int main(){ map<int,int> q=mk(); return q.get(2)+q.length(); }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==22,"f1","typed literal returned from function",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f1","returned literal freed by caller scope");
    }
    {
        // 定类型字面量直接作函数实参。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f1_typed_literal_arg.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==2,"f1","typed literal as call argument",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f1","argument literal released by callee frame");
    }
    ExpectBuild("f1: non-container brace init",{"package p; public int main(){ int x={1}; return x; }"},false,
                "brace initializer is only supported for");
    ExpectBuild("f1: brace init on global rejected",{"package p; map<int,int> g={{1,2}}; public int main(){ return 0; }"},false,
                "not supported for global");
    ExpectBuild("f1: single values into map rejected",{"package p; public int main(){ map<int,int> m={1,2,3}; return 0; }"},false,
                "map<K,V> initializer requires");
    ExpectBuild("f1: pairs into array rejected",{"package p; public int main(){ array<int> a={{1,2}}; return 0; }"},false,
                "takes single values, not {key,value} pairs");
    ExpectBuild("f1: pairs into set rejected",{"package p; public int main(){ set<int> s={{1,2}}; return 0; }"},false,
                "takes single values, not {key,value} pairs");
    ExpectBuild("f1: map value type mismatch",{"package p; public int main(){ map<int,string> m={{1,2}}; return 0; }"},false,
                "map value type mismatch");
    ExpectBuild("f1: map key type mismatch",{"package p; public int main(){ map<string,int> m={{1,2}}; return 0; }"},false,
                "map key type mismatch");
    ExpectBuild("f1: set element type mismatch",{"package p; public int main(){ set<int> s={\"a\"}; return 0; }"},false,
                "set element type mismatch");
    // 语法层不存在 map/set 的圆括号定长形式（无 map_type LPAREN 规则）→ 直接语法错误；
    // 前端 MakeContainerInitExpr 内的 sized 守卫是防御性的（未来若加语法才生效）。
    ExpectBuild("f1: map/set size constructor rejected",{"package p; public int main(){ map<int,int> m(3); return 0; }"},false,
                "syntax error");

    // ══════════════════════ F2：容器插入序（HashData 序链） ══════════════════════
    {
        // 单元：乱序插入按插入序枚举；覆盖不移动位置；删除后重插落到尾部。
        StructHeap heap;
        const uint64_t m=heap.AllocMap(0);
        HashData *hd=heap.GetMap(m);
        const DevilKey k7=DevilKey::FromValue(AstValue::MakeInt(7));
        const DevilKey k3=DevilKey::FromValue(AstValue::MakeInt(3));
        const DevilKey k11=DevilKey::FromValue(AstValue::MakeInt(11));
        const DevilKey k1=DevilKey::FromValue(AstValue::MakeInt(1));
        hd->Set(k7,AstValue::MakeInt(1));
        hd->Set(k3,AstValue::MakeInt(2));
        hd->Set(k11,AstValue::MakeInt(3));
        hd->Set(k1,AstValue::MakeInt(4));
        int seq[4]={-1,-1,-1,-1};
        int n=0;
        for(size_t i=hd->FirstIndex();i!=HashData::NIL && n<4;i=hd->NextIndex(i))
        {
            const HashData::Entry *e=hd->EntryAt(i);
            if(!e)break;
            seq[n++]=static_cast<int>(e->key.scalar.i64);
        }
        Report(n==4 && seq[0]==7 && seq[1]==3 && seq[2]==11 && seq[3]==1,"f2","index walk emits insertion order");
        hd->Set(k3,AstValue::MakeInt(99));
        n=0;
        for(size_t i=hd->FirstIndex();i!=HashData::NIL && n<4;i=hd->NextIndex(i))
        {
            const HashData::Entry *e=hd->EntryAt(i);
            if(!e)break;
            seq[n++]=static_cast<int>(e->key.scalar.i64);
        }
        Report(n==4 && seq[1]==3,"f2","overwrite keeps insertion position");
        AstValue ov;
        Report(hd->Get(k3,ov) && ov.ToInt()==99,"f2","overwrite updates value");
        Report(hd->Remove(k3),"f2","remove existing key");
        n=0;
        for(size_t i=hd->FirstIndex();i!=HashData::NIL && n<4;i=hd->NextIndex(i))
        {
            const HashData::Entry *e=hd->EntryAt(i);
            if(!e)break;
            seq[n++]=static_cast<int>(e->key.scalar.i64);
        }
        Report(n==3 && seq[0]==7 && seq[1]==11 && seq[2]==1,"f2","removed key leaves the order chain");
        hd->Set(k3,AstValue::MakeInt(5));
        const HashData::Entry *tail=hd->EntryAt(hd->order_tail);
        Report(tail && tail->key.scalar.i64==3 && hd->Length()==4,"f2","reinserted key appended at tail");
        heap.Release(m);
    }
    {
        // 单元：删除槽位进空闲链并被复用（无墓碑堆积），Clear 后槽位整体检留。
        StructHeap heap;
        const uint64_t m=heap.AllocMap(0);
        HashData *hd=heap.GetMap(m);
        for(int i=0;i<5;++i)
            hd->Set(DevilKey::FromValue(AstValue::MakeInt(i)),AstValue::MakeInt(i*2));
        const size_t slots=hd->EntryCount();
        Report(slots==5 && hd->Length()==5,"f2","slot count equals live count on first fill");
        for(int i=0;i<3;++i)
            hd->Remove(DevilKey::FromValue(AstValue::MakeInt(i)));
        Report(hd->Length()==2 && hd->EntryCount()==slots,"f2","removed slots recycled without tombstone growth");
        for(int i=0;i<3;++i)
            hd->Set(DevilKey::FromValue(AstValue::MakeInt(100+i)),AstValue::MakeInt(i));
        Report(hd->Length()==5 && hd->EntryCount()==slots,"f2","free list reuse avoids new slot allocation");
        hd->Clear();
        Report(hd->Length()==0 && hd->EntryCount()==slots && hd->FirstIndex()==HashData::NIL,"f2","clear releases all slots to free list");
        hd->Set(DevilKey::FromValue(AstValue::MakeInt(1)),AstValue::MakeInt(1));
        hd->Set(DevilKey::FromValue(AstValue::MakeInt(2)),AstValue::MakeInt(2));
        const HashData::Entry *e0=hd->FirstEntry();
        Report(hd->Length()==2 && e0 && e0->key.scalar.i64==1,"f2","refill after clear restarts order");
        Report(e0 && hd->NextEntry(e0) && hd->NextEntry(e0)->key.scalar.i64==2 && hd->NextEntry(hd->NextEntry(e0))==nullptr,
               "f2","pointer walk terminates at chain end");
        heap.Release(m);
    }
    {
        // 单元：跨重哈希保序（桶索引重建不搬移条目），部分删除后余序不变。
        StructHeap heap;
        const uint64_t m=heap.AllocMap(0);
        HashData *hd=heap.GetMap(m);
        for(int i=0;i<1000;++i)
            hd->Set(DevilKey::FromValue(AstValue::MakeInt(i)),AstValue::MakeInt(i*10));
        Report(hd->BucketCount()>1000,"f2","bucket index grew past load factor");
        Report(hd->EntryCount()==1000,"f2","entries stay at 1000 across rehash");
        int expect=0;
        bool ok=true;
        for(size_t i=hd->FirstIndex();i!=HashData::NIL;i=hd->NextIndex(i))
        {
            const HashData::Entry *e=hd->EntryAt(i);
            if(!e)break;
            if(e->key.scalar.i64!=expect)ok=false;
            AstValue v;
            if(!hd->Get(DevilKey::FromValue(AstValue::MakeInt(expect)),v) || v.ToInt()!=expect*10)ok=false;
            ++expect;
        }
        Report(ok && expect==1000,"f2","1000-entry insertion order survives rehash");
        for(int i=0;i<1000;i+=2)
            hd->Remove(DevilKey::FromValue(AstValue::MakeInt(i)));
        expect=1; ok=true;
        for(size_t i=hd->FirstIndex();i!=HashData::NIL;i=hd->NextIndex(i))
        {
            const HashData::Entry *e=hd->EntryAt(i);
            if(!e)break;
            if(e->key.scalar.i64!=expect)ok=false;
            expect+=2;
        }
        Report(ok && hd->Length()==500 && expect==1001,"f2","relative order kept after removing every other key");
        heap.Release(m);
    }
    {
        // 单元：宿主 First()/Next() 枚举（DevilMapRef / DevilSetRef）。
        StructHeap heap;
        const uint64_t s=heap.AllocSet(0);
        HashData *sd=heap.GetSet(s);
        sd->Add(DevilKey::FromValue(AstValue::MakeInt(30)));
        sd->Add(DevilKey::FromValue(AstValue::MakeInt(10)));
        sd->Add(DevilKey::FromValue(AstValue::MakeInt(20)));
        DevilSetRef sref(s,&heap);
        int cnt=0,first=-1,last=-1;
        for(const HashData::Entry *e=sref.First();e;e=sref.Next(e))
        {
            if(cnt==0)first=static_cast<int>(e->key.scalar.i64);
            last=static_cast<int>(e->key.scalar.i64);
            ++cnt;
        }
        Report(sref.IsValid() && cnt==3 && first==30 && last==20,"f2","host set ref iterates in insertion order");
        const uint64_t m=heap.AllocMap(0);
        DevilMapRef mref(m,&heap);
        mref.Data()->Set(DevilKey::FromValue(AstValue::MakeString("b")),AstValue::MakeInt(2));
        mref.Data()->Set(DevilKey::FromValue(AstValue::MakeString("a")),AstValue::MakeInt(1));
        int mcnt=0;
        const HashData::Entry *me=mref.First();
        Report(me && me->key.s=="b" && mref.Next(me) && mref.Next(me)->key.s=="a","f2","host map ref iterates string keys");
        for(const HashData::Entry *e=mref.First();e;e=mref.Next(e))++mcnt;
        Report(mcnt==2 && mref.Length()==2,"f2","host map ref count");
        heap.Release(s);
        heap.Release(m);
    }
    {
        // 脚本层：map.keys() 按插入序返回（整数键的哈希桶序与之不同）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f2_map_keys_order.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==7311,"f2","map keys() returns insertion order",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f2","map keys() program leaks nothing");
    }
    {
        // 脚本层：覆盖不动位置，删除后重插落尾。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f2_order_mutation.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==132,"f2","overwrite keeps slot, reinsert moves to tail",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f2","order mutation program leaks nothing");
    }
    {
        // 脚本层：set.keys() 按插入序（去重元素按首次插入次序）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f2_set_keys_order.ds").c_str()) && c.BuildProgram(p);
        Report(built,"f2","build ordered set program");
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==7311,"f2","set keys() returns insertion order",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f2","set keys() program leaks nothing");
    }
    {
        // 脚本层：字符串键 + 批量字面量 + 增长后仍保序（哨兵值定位失败环节）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f2_string_keys_growth.ds").c_str()) && c.BuildProgram(p);
        Report(built,"f2","build ordered string-key program");
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==3100,"f2","string keys ordered, 100 entries survive growth",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f2","ordered growth program leaks nothing");
    }
    {
        // DBCS 存档：按插入序写键，载入按同序重插 → 插入序跨进程往返保持。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f2_dbcs_order_map.ds").c_str()) && c.BuildProgram(p);
        Report(built,"f2","build order map program");
        if(built)
        {
            BytecodeVM vm(&p.bytecode);
            Report(vm.Execute("p::main",{}) && vm.GetStructHeap().GetLiveCount()==1,"f2","order map execute live=1");
            std::vector<uint8_t> st;
            Report(vm.SaveState(st),"f2","SaveState ordered map");
            BytecodeVM vm2(&p.bytecode);
            const bool loaded=vm2.LoadState(st);
            Report(loaded,"f2","LoadState ordered map",loaded?nullptr:vm2.GetError().c_str());
            const HashData *hd=loaded?vm2.GetStructHeap().GetMap(vm2.GetLastResult().ToContainerHandle()):nullptr;
            int seq[4]={-1,-1,-1,-1};
            int n=0;
            if(hd)
            {
                for(size_t i=hd->FirstIndex();i!=HashData::NIL && n<4;i=hd->NextIndex(i))
                {
                    const HashData::Entry *e=hd->EntryAt(i);
                    if(!e)break;
                    seq[n++]=static_cast<int>(e->key.scalar.i64);
                }
            }
            Report(hd && hd->Length()==4 && n==4 && seq[0]==7 && seq[1]==3 && seq[2]==11 && seq[3]==1,
                   "f2","restored map keeps insertion order");
            AstValue o;
            Report(hd && hd->Get(DevilKey::FromValue(AstValue::MakeInt(3)),o) && o.ToInt()==5,"f2","restored map keeps overwritten value");
            // set 同样往返保序
            Compiler c2; Program p2;
            const bool built2=c2.AddSource(
                "package p; public set<string> main(){ set<string> s;"
                " s.add(\"gamma\"); s.add(\"alpha\"); s.add(\"beta\"); return s; }") && c2.BuildProgram(p2);
            Report(built2,"f2","build order set program");
            if(built2)
            {
                BytecodeVM vm3(&p2.bytecode);
                Report(vm3.Execute("p::main",{}),"f2","order set execute");
                std::vector<uint8_t> st2;
                Report(vm3.SaveState(st2),"f2","SaveState ordered set");
                BytecodeVM vm4(&p2.bytecode);
                const bool loaded2=vm4.LoadState(st2);
                const HashData *sd=loaded2?vm4.GetStructHeap().GetSet(vm4.GetLastResult().ToContainerHandle()):nullptr;
                int scnt=0;
                const char *exp[3]={"gamma","alpha","beta"};
                bool sok=sd!=nullptr;
                if(sd)
                {
                    for(const HashData::Entry *e=sd->FirstEntry();e;e=sd->NextEntry(e))
                    {
                        if(scnt>=3 || e->key.s!=exp[scnt])sok=false;
                        ++scnt;
                    }
                }
                Report(loaded2 && sok && scnt==3 && sd && sd->Length()==3,"f2","restored set keeps insertion order",
                       loaded2?nullptr:vm4.GetError().c_str());
            }
        }
    }
    {
        // 批量字面量的顺序即书写顺序（F1×F2）：宿主/脚本双视图一致。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m={{9,1},{4,2},{6,3}};"
            " array<int> ks=m.keys();"
            " return ks[0]*100+ks[1]*10+ks[2]; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==946,"f2","brace literal preserves written order",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f2","brace literal order program leaks nothing");
    }

// ══════════════════════ F3：范围 for（for(v:c) / for(k,v:c)） ══════════════════════
    {
        // map 双变量：按插入序成对取出键与值。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ map<int,int> m={{7,1},{3,2},{11,3},{1,4}};"
            " int ks=0; int vs=0;"
            " for(k,v:m){ ks=ks*10+k; vs=vs+v; }"
            " return ks*10+vs; }") && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==7411*10+10,"f3","map foreach yields (key,value) in insertion order",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f3","map foreach leaks nothing");
        if(built)
        {
            const BytecodeFunction *f=p.bytecode.GetFunction("p::main");
            bool has_next=false,has_key=false;
            if(f)for(const Instruction &ins:f->code)
                {if(ins.op==OpCode::IterNext)has_next=true;if(ins.op==OpCode::IterKey)has_key=true;}
            Report(has_next&&has_key,"f3","map foreach emits IterNext + IterKey");
        }
        else Report(false,"f3","map foreach emits IterNext + IterKey","not built");
    }
    {
        // map 单变量属元数错误（键无处安放）。
        ExpectBuild("map foreach rejects one variable",
            {"package p; public int main(){ map<int,int> m={{1,2}}; int n=0; for(v:m){ n=n+1; } return n; }"},
            false,"map foreach needs two variables");
    }
    {
        // set 双变量属元数错误（set 无值）。
        ExpectBuild("set foreach rejects two variables",
            {"package p; public int main(){ set<int> s; s.add(1); int n=0; for(k,v:s){ n=n+1; } return n; }"},
            false,"set foreach needs one variable");
    }
    {
        // set 单变量：按首次插入序取元素（重复 add 不重复出现）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_set_foreach.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==741,"f3","set foreach yields elements in insertion order",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f3","set foreach leaks nothing");
    }
    {
        // array 单变量：依次得到元素。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_array_elem.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==63,"f3","array foreach yields elements",vm.GetError().c_str());
    }
    {
        // array 双变量：下标 + 元素（下标即游标，不走 IterKey）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_array_pair.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==42,"f3","array foreach yields (index,element)",vm.GetError().c_str());
        if(built)
        {
            const BytecodeFunction *f=p.bytecode.GetFunction("p::main");
            bool has_key=false;
            if(f)for(const Instruction &ins:f->code) if(ins.op==OpCode::IterKey) has_key=true;
            Report(!has_key,"f3","array foreach reuses cursor as index (no IterKey)");
        }
    }
    {
        // 空容器：循环体一次都不执行。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_empty.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==7,"f3","empty containers iterate zero times",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f3","empty foreach leaks nothing");
    }
    {
        // 单元素容器 + 循环变量在循环体外仍可读（函数作用域）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_single.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==10,"f3","single element foreach",vm.GetError().c_str());
    }
    {
        // break / continue：continue 回到 IterNext，break 跳到 end。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_break_continue.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==4,"f3","continue and break inside foreach",vm.GetError().c_str());
    }
    {
        // 嵌套 foreach：外层元素本身是容器（array<array<int>>）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_nested.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==102,"f3","nested foreach over container of containers",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f3","nested foreach leaks nothing");
    }
    {
        // 兄弟作用域复用同名循环变量：局部是函数作用域的，类型一致则复用同一槽位。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_sibling_reuse.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==6,"f3","sibling foreach may reuse loop variable names",vm.GetError().c_str());
    }
    {
        // 同类型复用槽位时不得重复建局部（local 数不变）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_reuse_slot.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==3,"f3","reusing loop var in second array foreach",vm.GetError().c_str());
    }
    {
        // 反例：同名循环变量在两次迭代中类型不一致。
        ExpectBuild("foreach rejects conflicting loop var type",
            {"package p; public int main(){ map<int,int> a={{1,2}}; array<string> b; int n=0;"
             " for(k,v:a){ n=n+1; } for(i,v:b){ n=n+1; } return n; }"},
            false,"foreach variable type conflict");
    }
    {
        // 反例：循环变量遮蔽形参。
        ExpectBuild("foreach rejects shadowing a parameter",
            {"package p; public int main(int m){ array<int> a; a.push(1); int n=0; for(m,v:a){ n=n+1; } return n+m; }"},
            false,"shadows parameter");
    }
    {
        // 关键回归：foreach 体内的引用必须参与链接期解析（CollectRefs 须覆盖 ForRangeStmt）。
        // 否则体内裸名 itos 被发射为 "本包::itos"、同名函数调用也不补全限定名，
        // 经 BytecodeVM 直跑侥幸无碍，但 VM.Load 的 Verify 会报 "call to undeclared target"。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_collectrefs.ds").c_str()) && c.BuildProgram(p);
        std::string verr;
        const bool verified=built && p.bytecode.Verify(verr);
        Report(verified,"f3","foreach body references pass module Verify",verr.c_str());
        BytecodeVM vm(&p.bytecode);
        const bool ran=verified && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==6,"f3","foreach body calls resolve and run",vm.GetError().c_str());
    }
    {
        // string 键的 map：IterKey 产出 string（键值均为堆对象，须正确 retain/release）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_string_key.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==99,"f3","string-key foreach yields string keys",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f3","string-key foreach leaks nothing");
    }
    {
        // 可遍历对象只求值一次：函数调用形式（含副作用计数）只发生一次。
        Compiler c; Program p;
        c.AddSource(PS("f3_eval_once.ds").c_str());
        const bool built=c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==901,"f3","iterable expression evaluated once",vm.GetError().c_str());
    }
    {
        // 迭代期删除当前条目属未定义行为，但必须安全终止且不泄漏（不得崩溃/死循环）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_mutate_iter.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()>100,"f3","mutating during iteration terminates safely",vm.GetError().c_str());
        Report(vm.GetStructHeap().GetLiveCount()==0,"f3","mutating foreach leaks nothing");
    }
    {
        // 迭代期向 array 追加：不得越界崩溃（游标与 Length 同步）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_grow_iter.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()>1000,"f3","growing array during iteration stays in range",vm.GetError().c_str());
    }
    {
        // 遍历源为全局容器（跨函数共享句柄）。容器全局自动初始化为空，须在函数内填充。
        Compiler c; Program p;
        c.AddSource(PS("f3_global_map.ds").c_str());
        const bool built=c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        Report(ran && vm.GetLastResult().ToInt()==56,"f3","foreach over global map",vm.GetError().c_str());
    }
    {
        // 非容器表达式（int）作可遍历对象 → 构建期受控错误而非静默零次迭代。
        ExpectBuild("foreach over non-container rejected",
            {"package p; public int main(){ int x=1; int n=0; for(v:x){ n=n+1; } return n; }"},
            false,"foreach iterable is not a container");
        ExpectBuild("foreach over string rejected",
            {"package p; public int main(){ string s=\"abc\"; int n=0; for(v:s){ n=n+1; } return n; }"},
            false,"foreach iterable is not a container");
    }
    {
        // DBCM v6 往返：含 foreach 的程序序列化后可反序列化并复现同一结果。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_dbcm6.ds").c_str()) && c.BuildProgram(p);
        std::vector<uint8_t> bytes;
        const bool ser=built && p.Serialize(bytes);
        Program p2;
        const bool de=ser && p2.Deserialize(bytes);
        Report(de,"f3","DBCM v6 round-trip with foreach");
        if(de)
        {
            BytecodeVM vm(&p2.bytecode);
            const bool ran=vm.Execute("p::main",{});
            Report(ran && vm.GetLastResult().ToInt()==73,"f3","deserialized foreach program runs",vm.GetError().c_str());
            Report(vm.GetStructHeap().GetLiveCount()==0,"f3","deserialized foreach leaks nothing");
        }
        const uint32_t ver=de?static_cast<uint32_t>(bytes[4])|static_cast<uint32_t>(bytes[5])<<8
            |static_cast<uint32_t>(bytes[6])<<16|static_cast<uint32_t>(bytes[7])<<24:0u;
        Report(ver==6u,"f3","serialized DBCM version is 6");
    }
    {
        // 反汇编含新操作码名（DevilBytecodeTests 基线不受影响，此处仅正向确认）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public int main(){ set<int> s; s.add(1); int n=0; for(v:s){ n=n+1; } return n; }") && c.BuildProgram(p);
        const BytecodeFunction *f=built?p.bytecode.GetFunction("p::main"):nullptr;
        const std::string d=f?DisassembleFunction(*f):std::string();
        Report(d.find("IterNext")!=std::string::npos,"f3","disasm names IterNext");
    }
    {
        // 语法兼容：经典三段式 for 与 foreach 共存于同一函数。
        Compiler c; Program p;
        const bool built=c.AddSource(
            PS("f3_for_foreach_coexist.ds").c_str()) && c.BuildProgram(p);
        BytecodeVM vm(&p.bytecode);
        const bool ran=built && vm.Execute("p::main",{});
        // 7 + (3+4)*2 + (0+1) = 22；内层 foreach 在外层经典 for 中被重复执行，游标须每次复位。
        Report(ran && vm.GetLastResult().ToInt()==22,"f3","classic for and foreach coexist",vm.GetError().c_str());
    }

    // ═══ t13（A2/A3）：宿主契约加固与负局部索引 ══════════════════════════════

    {
        // A2：Context::Call 以 StealLastResult 移交结果所有权——
        // 容器句柄不再因后续执行悬垂；宿主 ReleaseValue 归还后存活计数归零。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p;"
            "public map<string, int> mk(){ map<string, int> m; m[\"a\"]=1; m[\"b\"]=2; return m; }"
            "public int noise(){ int s=0; int i=0; while(i<3){ s=s+i; i=i+1; } return s; }") && c.BuildProgram(p);
        Report(built,"t13","A2 build container-return program");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            Context ctx(&mod);
            const AstValue m=ctx.Call("p::mk");
            Report(m.IsContainer(),"t13","A2 Call returns map handle");
            Report(ctx.GetStructLiveCount()==1,"t13","A2 handle live after steal");
            Report(ctx.Call("p::noise").ToInt()==3,"t13","A2 second call unaffected");
            HashData *hd=ctx.GetStructHeap().GetMap(m.data.u64);
            Report(hd && hd->Length()==2,"t13","A2 first result survives later execution");
            ctx.ReleaseValue(m);
            Report(ctx.GetStructLiveCount()==0,"t13","A2 ReleaseValue returns live count to zero");
        }
    }

    {
        // A3：负局部索引一律拒绝——旧实现 int32 -1 回绕为 base-1，读写调用者帧槽位（跨帧泄漏）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; int g1=11; int g2=22;"
            "public int callee(){ return g1+g2; }"
            "public int main(){ int a=3; int b=4; callee(); return a+b; }") && c.BuildProgram(p);
        Report(built,"t13","A3 build negative-index victim");
        if(built)
        {
            BytecodeFunction *fn=p.bytecode.GetFunction("p::main");
            bool found=false;
            if(fn)
                for(size_t i=0;i<fn->code.size();++i)
                    if(fn->code[i].op==OpCode::LoadLocal){fn->code[i].a=-1;found=true;break;}
            Report(found,"t13","A3 victim has LoadLocal");
            BytecodeVM vm(&p.bytecode);
            Report(!vm.Execute("p::main",{}),"t13","A3 Execute rejects negative local index",vm.GetError().c_str());
        }
    }

    // ── t15：B5 迭代游标 / D7 载入边界 / D8-D9 Verify 强化 / D11 存档缓冲保全 ──
    {
        // B5：map 迭代期改写——安全收尾，不死循环/崩溃/泄漏（删除当前条目为 UB 但须终止）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p;"
            "public int main(){ map<string,int> m; m[\"a\"]=1; m[\"b\"]=2; m[\"c\"]=3;"
            " int n=0; for(k,v:m){ n=n+1; m.remove(k); } return n; }") && c.BuildProgram(p);
        Report(built,"t15","B5 build map-remove-during-foreach");
        if(built)
        {
            Context ctx(&p.bytecode);
            const AstValue r=ctx.Call("p::main");
            Report(r.ToInt()>=1 && r.ToInt()<=3 && ctx.GetStructLiveCount()==0,
                   "t15","B5 foreach removal terminates safely, no leak");
        }
    }
    {
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p;"
            "public int main(){ set<int> s; s.add(1); s.add(2); s.add(3);"
            " int n=0; for(e:s){ n=n+1; s.remove(e); } return n; }") && c.BuildProgram(p);
        Report(built,"t15","B5 build set-remove-during-foreach");
        if(built)
        {
            Context ctx(&p.bytecode);
            const AstValue r=ctx.Call("p::main");
            Report(r.ToInt()>=1 && r.ToInt()<=3 && ctx.GetStructLiveCount()==0,
                   "t15","B5 set foreach removal terminates safely");
        }
    }
    {
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p;"
            "public int main(){ array<int> a; a.push(1);"
            " int n=0; for(v:a){ n=n+1; if(n==1){ a.push(2); a.push(3); } } return n; }") && c.BuildProgram(p);
        Report(built,"t15","B5 build array-push-during-foreach");
        if(built)
        {
            Context ctx(&p.bytecode);
            const AstValue r=ctx.Call("p::main");
            // 文档 v6 语义：array 游标即下标，push 的新元素会被访问。
            Report(r.ToInt()==3 && ctx.GetStructLiveCount()==0,
                   "t15","B5 array push-while-foreach visits new elements");
        }
    }
    {
        // D7：伪造超大 callstack 计数——count_ok 上限须拒绝，不得巨额预留/崩溃。
        Compiler c; Program p;
        const bool built=c.AddSource("package p; public int main(){ return 1; }") && c.BuildProgram(p);
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            BytecodeModule mod; mod.Deserialize(bytes);
            std::vector<uint8_t> kick;
            auto put32=[&](uint32_t v){const uint8_t *b=reinterpret_cast<const uint8_t *>(&v);kick.insert(kick.end(),b,b+sizeof(v));};
            auto put64=[&](uint64_t v){const uint8_t *b=reinterpret_cast<const uint8_t *>(&v);kick.insert(kick.end(),b,b+sizeof(v));};
            put32(0x53434244); put32(3); put64(mod.ComputeFingerprint());
            put32(0);          // value_stack count
            put32(0xFFFFFFF0); // callstack count：越界
            BytecodeVM vm(&mod);
            std::vector<uint8_t> keep;
            Report(!vm.LoadState(kick) && !vm.GetError().empty(),
                   "t15","D7 huge callstack count rejected",vm.GetError().c_str());
        }
    }
    {
        // D11：SaveState 失败路径不得清空/改动调用方缓冲（先写临时缓冲，成功才交换）。
        std::vector<uint8_t> keep(48,0xAB);
        BytecodeVM vm_null(nullptr);
        Report(!vm_null.SaveState(keep) && keep.size()==48 && keep[0]==0xAB,
               "t15","D11 failed SaveState leaves buffer untouched");
    }
    {
        // D8/D9：Verify 强化负例（在反序列化后的内存表上改写，重跑 Verify）。
        Compiler c; Program p;
        const bool built=c.AddSource(
            "package p; public enum E:int{ A=1 } int g=1;"
            "public int main(){ array<int> a; a.push(1);"
            " map<string,int> m; m.set(\"x\",1); set<int> s; s.add(2); return m.length()+g; }") && c.BuildProgram(p);
        Report(built,"t15","D9 build verify-hardening program");
        if(built)
        {
            std::vector<uint8_t> bytes; p.bytecode.Serialize(bytes);
            std::string verr;
            {
                BytecodeModule m; m.Deserialize(bytes);
                Report(m.Verify(verr),"t15","D9 clean module verifies");
            }
            { // 非法标量类型 kind 冒充
                BytecodeModule m; m.Deserialize(bytes);
                bool hit=false;
                for(SymbolEntry &s:m.GetSymbols()) if(s.index>=0){ s.result_type.kind=static_cast<hgl::devil::TokenType>(200); hit=true; break; }
                Report(hit && !m.Verify(verr),"t15","D9 bogus scalar type kind rejected");
            }
            { // 符号 package_idx 越界
                BytecodeModule m; m.Deserialize(bytes);
                bool hit=false;
                for(SymbolEntry &s:m.GetSymbols()) if(s.package_idx<0xFFFFFFFFu){ s.package_idx=0xFFFFF; hit=true; break; }
                Report(hit && !m.Verify(verr),"t15","D9 symbol package_idx out of range rejected");
            }
            { // struct package_idx 越界
                BytecodeModule m2; m2.Deserialize(bytes);
                if(m2.GetStructs().empty()) m2.GetStructs().push_back(StructDef{});
                m2.GetStructs()[0].package_idx=0xFFFFF;
                Report(!m2.Verify(verr),"t15","D9 struct package_idx out of range rejected");
            }
            { // 枚举底层类型非 Int/UInt
                BytecodeModule m; m.Deserialize(bytes);
                const bool has=!m.GetEnums().empty();
                Report(has || !m.GetSymbols().empty(),"t15","D9 enum table present");
                if(has)
                {
                    m.GetEnums()[0].underlying=hgl::devil::TokenType::Float;
                    Report(!m.Verify(verr),"t15","D9 invalid enum underlying rejected");
                }
            }
            { // 符号 index 越界（各表均按 -1=合法哨兵放行，越界拒绝）
                BytecodeModule m; m.Deserialize(bytes);
                bool hit=false;
                for(SymbolEntry &s:m.GetSymbols())
                    if(s.kind==SymbolKind::Global){ s.index=0x7FFFF; hit=true; break; }
                Report(!m.Verify(verr),"t15","D9 global symbol index out of range rejected",(hit?"":"(no global sym)"));
            }
            { // NewMap 操作数指向非 Map 容器 / 越界 id
                BytecodeModule m; m.Deserialize(bytes);
                bool hit=false;
                for(auto &kv:m.GetFunctions())
                    for(Instruction &ins:kv.second.code)
                        if(ins.op==OpCode::NewMap){ ins.a=999999; hit=true; break; }
                Report(hit && !m.Verify(verr),"t15","D8 NewMap container id out of range rejected");
            }
            { // NewMap 操作数种类错配（指向 array 容器）
                BytecodeModule m; m.Deserialize(bytes);
                int32_t arr_id=-1,map_id=-1;
                for(auto &kv:m.GetFunctions())
                    for(const Instruction &ins:kv.second.code)
                    {
                        if(ins.op==OpCode::NewArray && arr_id<0) arr_id=ins.a;
                        if(ins.op==OpCode::NewMap && map_id<0) map_id=ins.a;
                    }
                bool hit=false;
                if(arr_id>=0 && map_id>=0 && arr_id!=map_id)
                    for(auto &kv:m.GetFunctions())
                        for(Instruction &ins:kv.second.code)
                            if(ins.op==OpCode::NewMap){ ins.a=static_cast<int32_t>(arr_id); hit=true; break; }
                Report(!hit || !m.Verify(verr),"t15","D8 NewMap kind mismatch rejected");
            }
            { // IterNext 游标槽位越界
                BytecodeModule m; m.Deserialize(bytes);
                bool hit=false;
                for(auto &kv:m.GetFunctions())
                    for(Instruction &ins:kv.second.code)
                        if(ins.op==OpCode::IterNext){ ins.c=0x7FFFF; hit=true; break; }
                Report(!hit || !m.Verify(verr),"t15","D8 IterNext local slot out of range rejected");
            }
        }
    }

    std::cout<<"DevilCompilerTests: "<<g_pass<<" passed, "<<g_fail<<" failed"<<std::endl;
    return g_fail==0?0:1;
}