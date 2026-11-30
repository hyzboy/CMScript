// DevilParserTests —— flex/bison 严格类C前端的语法验收测试。
// 正例：AddScript 必须接受（部分用例执行 main 并校验返回值，含字节码模式）；
// 反例：AddScript 必须拒绝（严格模式，无容忍）。失败时进程返回非零。

#include <hgl/devil/DevilModule.h>
#include <hgl/devil/DevilBytecode.h>
#include <iostream>
#include <string>

using namespace hgl::devil;

namespace
{
    int g_pass=0;
    int g_fail=0;

    void PrintInt(int v)
    {
        std::cout<<"[script] int="<<v<<std::endl;
    }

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
            if(detail)
                std::cout<<" ("<<detail<<")";
            std::cout<<std::endl;
        }
    }

    // 期望接受；expect_result 非 nullopt 时执行 main 并校验 int 返回值
    // 默认自动补 `package test;` 头；需要自定义包/导入/native 语法时用 Raw 版本。
    void ExpectAcceptRaw(const char *name,const char *script,bool has_result=false,int expect_result=0,bool bytecode=false)
    {
        (void)bytecode;     //阶段6：执行一律走纯字节码，此参数仅为兼容保留

        Module module;
        module.MapFunc("print_int",&PrintInt);
        module.SetUseBytecode(false);       //仅解析；执行前统一 BuildBytecode

        if(!module.AddScript(script,-1))
        {
            Report(false,"accept",name,"AddScript rejected");
            return;
        }

        if(has_result)
        {
            if(!module.BuildBytecode())
            {
                Report(false,"accept",name,"BuildBytecode failed");
                return;
            }

            BytecodeVM vm(module.GetBytecodeModule());
            const std::vector<AstValue> args;
            if(!vm.Execute("main",args))
            {
                Report(false,"accept",name,("execute failed: "+vm.GetError()).c_str());
                return;
            }

            const AstValue result=vm.GetLastResult();
            if(result.ToInt()!=expect_result)
            {
                Report(false,"accept",name,("main returned "+result.ToString()+", expected "+std::to_string(expect_result)).c_str());
                return;
            }
        }

        Report(true,"accept",name);
    }

    void ExpectAccept(const char *name,const char *script,bool has_result=false,int expect_result=0,bool bytecode=false)
    {
        ExpectAcceptRaw(name,(std::string("package test;\n")+script).c_str(),has_result,expect_result,bytecode);
    }

    // 期望拒绝
    void ExpectRejectRaw(const char *name,const char *script)
    {
        Module module;
        module.SetUseBytecode(false);

        if(module.AddScript(script,-1))
        {
            Report(false,"reject",name,"AddScript accepted");
            return;
        }

        Report(true,"reject",name);
    }

    void ExpectReject(const char *name,const char *script)
    {
        ExpectRejectRaw(name,(std::string("package test;\n")+script).c_str());
    }
}

int main(int,char **)
{
    // ── 正例：字面量与表达式 ──────────────────────────────────────────
    ExpectAccept("char_literal",        R"(int main(){ return 'A'; })",true,65);
    ExpectAccept("char_escape",         R"(int main(){ return '\n'; })",true,10);
    ExpectAccept("char_hex_escape",     R"(int main(){ return '\x41'; })",true,65);
    ExpectAccept("hex_expr",            R"(int main(){ int a=0x10+0xFF; return a; })",true,271);
    ExpectAccept("chained_assign",      R"(int main(){ int x; int y; x=y=3; return x+y; })",true,6);
    ExpectAccept("expr_stmt",           R"(int main(){ 1+2; return 7; })",true,7);
    ExpectAccept("string_escapes",      R"(int main(){ string s="a\nb\tc\\d\"e\x41"; return 0; })",true,0);
    ExpectAccept("heredoc",             "int main(){ string s=\"\"\"line1\nline2\"\"\"; return 0; }",true,0);
    ExpectAccept("float_scientific",    R"(int main(){ float f=2e3f; if(f>1999.0 && f<2001.0) return 1; return 0; })",true,1);
    ExpectAccept("double_literal_expr", R"(int main(){ float f=1.5; if(f>1.0 && f<2.0) return 1; return 0; })",true,1);
    ExpectAccept("comments",            "// line comment\nint main(){ /* block\ncomment */ return 3; }",true,3);
    ExpectAccept("unary_ops",           R"(int main(){ int a=5; return -a + +a + !0; })",true,1);
    ExpectAccept("bitwise_ops",         R"(int main(){ return (0xF0 & 0x3C) ^ (1 << 4); })",true,32);

    // ── 正例：枚举 ────────────────────────────────────────────────────
    ExpectAccept("enum_top_level",      R"(enum Color:int{Red,Green=3,Blue}; int main(){ return Color.Blue; })",true,4);
    ExpectAccept("enum_trailing_comma", R"(enum E:int{A,B,}; int main(){ return E.B; })",true,1);
    ExpectAccept("enum_negative",       R"(enum E:int{A=-2,B}; int main(){ return E.B; })",true,-1);
    ExpectAccept("enum_negative_cross_zero", R"(enum E:int{A=-1,B,C}; int main(){ return E.C; })",true,1);
    ExpectAccept("enum_hex_value",      R"(enum E:int{A=0x10}; int main(){ return E.A; })",true,16);
    ExpectAccept("enum_cross_ref",      R"(enum A:int{X=5}; enum B:int{Y=A.X}; int main(){ return B.Y; })",true,5);
    ExpectAccept("enum_uint",           R"(enum E:uint{A=4000000000,B}; int main(){ return 0; })",true,0);
    ExpectAccept("enum_in_func",        R"(int main(){ enum E:int{A,B=7}; return E.B; })",true,7);

    // ── 正例：语句与控制流 ────────────────────────────────────────────
    ExpectAccept("goto_loop",           R"(int main(){ int i=0; L: i=i+1; if(i<5) goto L; return i; })",true,5);
    ExpectAccept("for_empty_clauses",   R"(int main(){ int i=0; for(;;){ i=i+1; if(i>2) break; } return i; })",true,3);
    ExpectAccept("continue_stmt",       R"(int main(){ int s=0; for(int i=0;i<5;i=i+1){ if(i==2) continue; s=s+i; } return s; })",true,8);
    ExpectAccept("single_stmt_bodies",  R"(int main(){ int a=0; if(1) a=1; while(0) a=2; for(int i=0;i<1;i=i+1) a=a+3; return a; })",true,4);
    ExpectAccept("nested_blocks",       R"(int main(){ { int a=1; { int b=2; a=a+b; } return a; } })",true,3);
    ExpectAccept("do_while",            R"(int main(){ int i=0; do { i=i+1; } while(i<4); return i; })",true,4);
    ExpectAccept("switch_int",          R"(int main(){ int a=2; switch(a){ case 1: return 10; case 2: return 20; default: return 30; } })",true,20);
    ExpectAccept("label_empty_stmt",    R"(int main(){ int i=0; L:; i=i+1; if(i<3) goto L; return i; })",true,3);

    // ── 正例：字节码模式（解析 + 编译 + 执行）─────────────────────────
    ExpectAccept("bc_arith",            R"(int main(){ int a=1; int b=2; return a+b; })",true,3,true);
    ExpectAccept("bc_if_else",          R"(int main(){ int a=2; if(a>1){ return 1; } else { return 0; } })",true,1,true);
    ExpectAccept("bc_for",              R"(int main(){ int s=0; for(int i=0;i<4;i=i+1){ s=s+i; } return s; })",true,6,true);
    ExpectAccept("bc_switch",           R"(int main(){ int x=3; switch(x){ case 3: x=7; break; default: x=9; } return x; })",true,7,true);

    // ── 反例：严格语法拒绝 ────────────────────────────────────────────
    ExpectReject("missing_semi",        R"(int main(){ int a=1 return a; })");
    ExpectReject("missing_brace",       R"(int main(){ return 0;)");
    ExpectReject("missing_paren",       R"(int main({ return 0; })");
    ExpectReject("unclosed_paren_expr", R"(int main(){ return (1+2; })");
    ExpectReject("func_keyword",        R"(func int main(){ return 0; })");
    ExpectReject("const_keyword",       R"(const int A=1; int main(){ return 0; })");
    ExpectReject("class_keyword",       R"(class Foo{ }; int main(){ return 0; })");
    ExpectReject("unknown_type",        R"(long main(){ return 0; })");
    ExpectReject("unterminated_string", R"(int main(){ string s="abc; return 0; })");
    ExpectReject("unterminated_char",   R"(int main(){ int c='a; return 0; })");
    ExpectReject("unterminated_comment","int main(){ /* comment return 0; }");
    ExpectReject("unterminated_heredoc","int main(){ string s=\"\"\"abc; return 0; }");
    ExpectReject("bad_escape",          R"(int main(){ string s="\q"; return 0; })");
    ExpectReject("inc_rejected",        R"(int main(){ int a=0; a++; return a; })");
    ExpectReject("dec_rejected",        R"(int main(){ int a=0; a--; return a; })");
    ExpectReject("add_assign_rejected", R"(int main(){ int a=0; a+=1; return a; })");
    ExpectReject("ternary_rejected",    R"(int main(){ int a=1; int b=a>0?1:2; return b; })");
    ExpectReject("logxor_rejected",     R"(int main(){ return 1^^2; })");
    ExpectReject("assign_to_literal",   R"(int main(){ 1=2; return 0; })");
    ExpectReject("duplicate_default",   R"(int main(){ int a=1; switch(a){ default: a=1; default: a=2; } return a; })");
    ExpectReject("duplicate_func",      R"(int main(){ return 0; } int main(){ return 1; })");
    ExpectReject("enum_no_utype",       R"(enum E{A,B}; int main(){ return 0; })");
    ExpectReject("enum_bad_utype",      R"(enum E:float{A}; int main(){ return 0; })");
    ExpectReject("enum_uint_negative",  R"(enum E:uint{A=-1}; int main(){ return 0; })");
    ExpectReject("int_overflow",        R"(int main(){ return 99999999999999999999; })");
    ExpectReject("hex_overflow",        R"(int main(){ return 0x1FFFFFFFF; })");

    // ── 阶段1：包 / 导入 / 可见性 / native / 限定名 / 枚举点号 ──────────
    ExpectAcceptRaw("package_header",       R"(package test; int main(){ return 0; })",true,0);
    ExpectAcceptRaw("dotted_package",       R"(package a.b.c; int main(){ return 2; })",true,2);
    ExpectAcceptRaw("public_func",          R"(package test; public int main(){ return 5; })",true,5);
    ExpectAcceptRaw("default_package_func", R"(package test; int main(){ return 6; })",true,6);
    ExpectAcceptRaw("import_unused",        R"(package test; import other.pkg; int main(){ return 0; })",true,0);
    ExpectAcceptRaw("native_decl_call",     R"(package test; native int print_int(int x); int main(){ print_int(3); return 0; })",true,0);
    ExpectAcceptRaw("public_native",        R"(package test; public native int print_int(int x); int main(){ print_int(1); return 0; })",true,0);
    ExpectAcceptRaw("qualified_call",       R"(package test; int main(){ return test::helper(); } int helper(){ return 9; })",true,9);
    ExpectAcceptRaw("qualified_enum",       R"(package test; enum E:int{A=7}; int main(){ return test::E.A; })",true,7);
    ExpectAcceptRaw("enum_cast",            R"(package test; int main(){ enum E:int{A}; return (E)5; })",true,5);
    ExpectAcceptRaw("enum_paren",           R"(package test; int main(){ enum E:int{A=9}; return (E.A); })",true,9);

    ExpectRejectRaw("missing_package",      R"(int main(){ return 0; })");
    ExpectRejectRaw("package_not_first",    R"(int main(){ return 0; } package test;)");
    ExpectRejectRaw("import_before_package",R"(import other; package test; int main(){ return 0; })");
    ExpectRejectRaw("package_missing_semi", R"(package test int main(){ return 0; })");
    ExpectRejectRaw("self_import",          R"(package test; import test; int main(){ return 0; })");
    ExpectRejectRaw("import_wildcard",      R"(package test; import other.*; int main(){ return 0; })");
    ExpectRejectRaw("private_top_rejected", R"(package test; private int main(){ return 0; })");
    // 阶段3：`E::A` 不再是枚举作用域，而是包限定标识符（pkg::global，阶段9）；解析期接受，链接期解析。
    // 枚举成员访问统一用 `E.A`（见 enum_paren/qualified_enum）。
    ExpectAcceptRaw("qualified_ident_parse", R"(package test; enum E:int{A}; int main(){ return E::A; })",false);
    // 阶段3：跨包限定名解析期接受（存在性/import/public 门禁移到 BuildProgram 链接期，见 CompilerTests）。
    ExpectAcceptRaw("qualified_other_package_parse", R"(package test; int main(){ return other::f(); } int f(){ return 0; })",false);
    ExpectRejectRaw("native_dup",           R"(package test; native int f(); native int f(); int main(){ return 0; })");
    ExpectRejectRaw("enum_three_seg",       R"(package test; enum E:int{A}; int main(){ return E.A.B; })");
    ExpectRejectRaw("bare_enum_value",      R"(package test; enum E:int{A}; int main(){ return E; })");

    // ── MapProperty 引导串解析 ────────────────────────────────────────
    {
        Module module;
        int v=0;
        Report(module.MapProperty("int32 v",&v),  "accept","map_property_int32");
        Report(!module.MapProperty("long v",&v),  "reject","map_property_unknown_type");
        Report(!module.MapProperty("int",&v),     "reject","map_property_missing_name");
        Report(!module.MapProperty("int v",&v),   "reject","map_property_duplicate");
    }

    std::cout<<"parser tests: "<<g_pass<<" passed, "<<g_fail<<" failed"<<std::endl;
    return g_fail==0?0:1;
}