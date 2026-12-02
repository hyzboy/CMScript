/*
    DevilParser.y
    DevilVM flex/bison 前端语法文件（路线1：替换手写递归下降解析器 DevilParse.cpp）。

    严格类 C 语法（从零实现，不兼容旧前端的任何容忍行为）：
    - LALR(1)，C++ skeleton（lalr1.cc），api.value.type variant + api.token.constructor。
    - 分号、花括号、圆括号全部强制；非法 token 一律语法错误，无跳过/容忍。
    - 枚举名由预扫描识别为 ENUMTYPE token：可出现在类型位置、E::V 作用域引用、调用位置；
      裸枚举名作为表达式值非法。
    - label 仅允许出现在函数体顶层块（含其内嵌 top 块）——DevilVM 的 goto 按函数体
      直接子语句建标签表，这是语言限制而非容忍。
    - 支持：不带小数点的指数（2e3 / 1e3f）、字符字面量、表达式内十六进制、heredoc 字符串。
    - ^^ 无 AST/VM 支持，不接受；关键字 xor 按 C iso646 映射为 ^。
*/

%skeleton "lalr1.cc"
%require "3.8"
%defines
%define api.namespace {hgl::devil}
%define api.parser.class {DevilParser}
%define api.value.type variant
%define api.token.constructor
%define parse.assert
%define parse.error verbose
%locations

%param {void *yyscanner} {hgl::devil::DevilParseDriver *drv}

%code requires {
    #include <string>
    #include <vector>
    #include <memory>
    #include "DevilAst.h"

    namespace hgl::devil
    {
        class Module;
        class Func;
        class DevilParseDriver;

        // 类型说明符：raw 为关键字对应 TokenType（枚举名为 Identifier），name 为文本
        struct TypeSpec
        {
            TokenType raw=TokenType::Void;
            std::string name;
            // C3：泛型实参（array<T> → [T]；map<K,V> → [K,V]；set<T> → [T]）。标量类型为空。
            std::vector<TypeSpec> args;
        };

        // 语句序列（与旧 BlockStmt 的 stmts+locations 平行数组对应）
        struct StmtSeq
        {
            std::vector<std::unique_ptr<Stmt>> stmts;
            std::vector<SourceLocation> locs;

            void Push(std::unique_ptr<Stmt> s,const SourceLocation &loc)
            {
                stmts.push_back(std::move(s));
                locs.push_back(loc);
            }
        };

        // enum 项值：kind 0=无值(自增) 1=十进制文本 2=十六进制文本 3=作用域引用
        struct EnumValueSpec
        {
            int kind=0;
            bool negative=false;
            std::string text;
            std::string ref_enum;
            std::string ref_value;
        };

        struct ParamList
        {
            std::vector<TypeSpec> types;
            std::vector<std::string> names;
        };

        struct SwitchData
        {
            std::vector<SwitchCase> cases;
            std::unique_ptr<BlockStmt> default_block;
        };
    }
}

%{
    #include "DevilFrontend.h"

    /* flex 扫描器入口（prefix="devil_"）；生成解析器内的 yylex 调用经宏转接。
       C3：经 DevilLexWrapped 包装——泛型闭合 `>>`/`>>>` 被词法拆分为多个 GT，
       多余 GT 暂存 drv->pending_gt，由包装器在后续调用逐个补发（flex 无法主动注入 token）。 */
    extern hgl::devil::DevilParser::symbol_type devil_lex(void *yyscanner,hgl::devil::DevilParseDriver *drv);
    extern hgl::devil::DevilParser::symbol_type DevilLexWrapped(void *yyscanner,hgl::devil::DevilParseDriver *drv);
    #define yylex DevilLexWrapped
%}

/* ───────────────────────── token 声明 ───────────────────────── */

%token <std::string> IDENT "identifier"
%token <std::string> ENUMTYPE "enum type name"
%token <std::string> STRUCTTYPE "struct type name"
%token <std::string> INTCONST "integer constant"
%token <std::string> BITSCONST "bit constant"
%token <std::string> FLOATCONST "float constant"
%token <std::string> DOUBLECONST "double constant"
%token <std::string> INT64CONST "int64 constant"
%token <std::string> UINT64CONST "uint64 constant"
%token <std::string> STRCONST "string constant"
%token <std::string> HEREDOC "heredoc string"
%token <int>         CHARCODE "character constant"

/* 运算符 */
%token PLUS "+" MINUS "-" STAR "*" SLASH "/" PERCENT "%" ASSIGN "=" DOT "."
%token EQ "==" NE "!=" LT "<" GT ">" LE "<=" GE ">="
%token SHL "<<" SHR ">>" SHRA ">>>"
%token AMP "&" BITOR "|" BITXOR "^" TILDE "~"
%token LOGAND "&&" LOGOR "||" LOGXOR "^^" NOT "!"
%token INC "++" DEC "--" QMARK "?" HANDLE "@" COLON ":" SEMI ";" COMMA ","
%token SCOPE "::" LBRACE "{" RBRACE "}" LPAREN "(" RPAREN ")" LBRACK "[" RBRACK "]"
%token ADDASS "+=" SUBASS "-=" MULASS "*=" DIVASS "/=" MODASS "%="
%token ORASS "|=" ANDASS "&=" XORASS "^=" SHLASS "<<=" SHRASS ">>=" SHRAASS ">>>="

/* 关键字（and/or/not/xor 由词法映射为对应运算符 token，与旧 tokenizer 一致） */
%token CAST "cast" IF "if" ELSE "else" WHILE "while" DO "do" FOR "for"
%token SWITCH "switch" CASE "case" DEFAULT "default" ENUM "enum" KW_STRUCT "struct"
%token RETURN "return" GOTO "goto" BREAK "break" CONTINUE "continue"
%token KW_TRUE "true" KW_FALSE "false" FUNC "func"

/* 类型关键字 */
%token KW_BOOL "bool" KW_STRING "string" KW_INT "int" KW_UINT "uint"
%token KW_INT8 "int8" KW_UINT8 "uint8" KW_INT16 "int16" KW_UINT16 "uint16"
%token KW_FLOAT "float" KW_VOID "void" KW_DOUBLE "double"
%token KW_INT64 "int64" KW_UINT64 "uint64"
/* C3：容器关键字（上下文关键字：词法仅在紧随 `<` 时返回这些 token，否则按 IDENT，
   以保留既有脚本中名为 set/map/array 的标识符，如 native void set(int)）。 */
%token KW_ARRAY "array" KW_MAP "map" KW_SET "set"
%token KW_PACKAGE "package" KW_IMPORT "import" KW_PUBLIC "public" KW_NATIVE "native"
%token KW_CONST "const" KW_CLASS "class" KW_INTERFACE "interface"
%token KW_PRIVATE "private" KW_IN "in" KW_INOUT "inout" KW_OUT "out" KW_NULL "null"

/* 优先级从低到高（C 风格；赋值右结合，单目/ casts 高于乘除） */
%precedence ASSIGN
%left LOGOR
%left LOGAND
%left BITOR
%left BITXOR
%left AMP
%left EQ NE
%left LT GT LE GE
%left SHL SHR SHRA
%left PLUS MINUS
%left STAR SLASH PERCENT
%precedence NOT
%precedence NEG
%precedence CASTP
/* 悬挂 else：无 else 规则 %prec NOELSE 低于 ELSE token → 就近匹配（与旧 if 递归一致） */
%precedence NOELSE
%precedence ELSE

/* ───────────────────────── 非终结符 ───────────────────────── */

%type <std::unique_ptr<hgl::devil::Expr>> expr unary_expr primary postfix_expr
%type <std::vector<std::unique_ptr<hgl::devil::Expr>>> args arg_list
/* F1：裸花括号批量初始化。brace_elem 既可是单表达式（array/set 项）也可是 {k,v} 配对
   （map 项）；map_pairs 只收配对，供定类型 map<K,V>{...} 字面量使用。 */
%type <std::vector<hgl::devil::BracePair>> brace_init brace_elems brace_elem_list map_pairs
%type <hgl::devil::BracePair> brace_elem map_pair
%type <std::unique_ptr<hgl::devil::Stmt>> stmt stmt_common top_stmt
%type <std::unique_ptr<hgl::devil::Stmt>> enum_decl var_decl expr_stmt struct_decl
%type <std::unique_ptr<hgl::devil::Stmt>> if_stmt while_stmt do_stmt for_stmt switch_stmt
%type <std::unique_ptr<hgl::devil::Stmt>> return_stmt goto_stmt break_stmt continue_stmt label_stmt
%type <std::unique_ptr<hgl::devil::Stmt>> for_init
%type <std::unique_ptr<hgl::devil::Expr>> opt_init for_cond for_post
%type <std::unique_ptr<hgl::devil::BlockStmt>> block top_block case_body
%type <hgl::devil::StmtSeq> stmt_seq top_stmt_seq
%type <hgl::devil::TypeSpec> type ftype array_type map_type set_type
%type <std::string> ident_like dotted_name struct_name
%type <hgl::devil::ParamList> params param_list
%type <hgl::devil::EnumValueSpec> enum_value
%type <std::unique_ptr<hgl::devil::SwitchData>> case_seq
%type <std::unique_ptr<SwitchCase>> case_clause
%type <std::unique_ptr<hgl::devil::BlockStmt>> default_clause
%type <int> enum_utype

%start program

/* 说明：`(枚举类型名)` 既可视为 cast 也可视为括号表达式，产生唯一的 reduce/reduce
   冲突。LALR 按声明顺序归约为 type（cast 路径，type 规则先于 ident_like），与旧语法
   一致：裸枚举名不是表达式值（MakePathExpr 另行拒绝裸枚举名）。此冲突良性且确定。
   另：字段赋值 `dotted_name DOT ident_like ASSIGN expr` 不新增冲突——ASSIGN 不在
   `dotted_name`（→primary→expr）的 follow 集中（无 `expr ASSIGN` 规则），故 lookahead
   ASSIGN 时确定移进字段赋值。STRUCTTYPE 为独立 token，不进入 ident_like/表达式值路径，
   故不新增 cast/paren reduce/reduce。
   C3 容器下标：`postfix_expr [ expr ]`（读取）与 `postfix_expr [ expr ] = expr`（下标赋值）
   共享前缀，使 `unary_expr: postfix_expr .` 状态的 LALR 前瞻集并入 "["，新增 1 个
   shift/reduce 冲突（lookahead "["）。默认移进＝继续后缀下标链（a[i][j]），正是所需：
   "[" 只能延续下标，不存在先归约 unary_expr 再跟 "[" 的合法句型，故良性且确定。
   合计：1 shift/reduce（下标，良性）+ 1 reduce/reduce（cast/paren，良性）。 */

%%

program
    : package_decl import_list top_items
    ;

package_decl
    : KW_PACKAGE dotted_name SEMI
      {
          if(!drv->SetPackage(@2, $2))
              YYABORT;
      }
    ;

import_list
    : %empty
    | import_list import_decl
    ;

import_decl
    : KW_IMPORT dotted_name SEMI
      {
          if(!drv->AddImport(@2, $2))
              YYABORT;
      }
    ;

top_items
    : %empty
    | top_items top_item
    ;

top_item
    : { drv->cur_visibility = DevilVisibility::Package; } top_decl
    | KW_PUBLIC { drv->cur_visibility = DevilVisibility::Public; } top_decl
    ;

top_decl
    : func_def
    | enum_decl   {}   /* 顶层 enum：注册在动作内完成；结果语句丢弃（与旧 AddScript 一致） */
    | struct_decl {}   /* 顶层 struct：注册在动作内完成；结果语句丢弃 */
    | native_decl
    | global_var_decl
    ;

/* 顶层全局变量声明：与 func_def 共享 ftype IDENT 前缀，由 IDENT 后的
   LPAREN（函数）vs ASSIGN/SEMI（全局）区分，LALR(1) 无新增冲突。
   常量初始化在 DeclareGlobal 内求值；void 类型被拒绝。 */
global_var_decl
    : ftype IDENT opt_init SEMI
      {
          if(!drv->DeclareGlobal(@2, $1, $2, std::move($3)))
              YYABORT;
      }
    ;

/* native 声明：仅记录签名与可见性，不生成可执行函数体；
   运行时绑定与空指针守卫在字节码 VM 阶段实现。 */
native_decl
    : KW_NATIVE ftype IDENT LPAREN params RPAREN SEMI
      {
          if(!drv->DeclareNative(@3, $2, $3, std::move($5)))
              YYABORT;
      }
    ;

/* 点分名字：包路径 / 限定名前缀 / 枚举成员引用统一用此左递归非终结符，
   避免 DOT 与 SCOPE 在 LALR 上的移进-归约冲突。 */
dotted_name
    : ident_like                    { $$ = std::move($1); }
    | dotted_name DOT ident_like    { $$ = $1 + "." + $3; }
    ;

/* ───────────────────────── 函数定义 ─────────────────────────
   BeginFunc：函数名查重 + 参数查重/类型解析；EndFunc：标签收集查重 +
   注册到 Module（可选字节码编译）。 */

func_def
    : ftype IDENT LPAREN params RPAREN
      {
          if(!drv->BeginFunc(@2, $1, $2, std::move($4)))
              YYABORT;
      }
      top_block
      {
          if(!drv->EndFunc(@7,std::move($7)))
              YYABORT;
      }
    ;

/* ───────────────────────── enum ───────────────────────── */

enum_decl
    : ENUM ident_like COLON enum_utype
      {
          if(!drv->BeginEnum(@2, $2, static_cast<TokenType>($4)))
              YYABORT;
      }
      LBRACE enum_items RBRACE opt_semi
      {
          if(!drv->EndEnum(@1))
              YYABORT;
          $$ = drv->MakeEnumDeclStmt();
      }
    ;

enum_utype
    : KW_INT  { $$ = static_cast<int>(TokenType::Int); }
    | KW_UINT { $$ = static_cast<int>(TokenType::UInt); }
    ;

/* ───────────────────────── struct ─────────────────────────
   顶层结构体声明：BeginStruct 查重/可见性，AddStructField 解析字段类型，
   EndStruct 登记进 Module（局部 struct_id）。字段类型可为已声明的其它结构体。 */
struct_decl
    : KW_STRUCT struct_name LBRACE
      {
          if(!drv->BeginStruct(@2, $2))
              YYABORT;
      }
      struct_fields RBRACE opt_semi
      {
          if(!drv->EndStruct(@1))
              YYABORT;
          $$ = drv->MakeStructDeclStmt();
      }
    ;

struct_fields
    : %empty
    | struct_field_list
    ;

struct_field_list
    : struct_field
    | struct_field_list struct_field
    ;

struct_field
    : type IDENT SEMI
      {
          if(!drv->AddStructField(@2, $1, $2))
              YYABORT;
      }
    ;

enum_items
    : %empty
    | enum_item_list
    ;

enum_item_list
    : enum_item
    | enum_item_list COMMA enum_item
    | enum_item_list COMMA          /* C 允许枚举尾逗号 */
    ;

enum_item
    : ident_like
      {
          EnumValueSpec none;
          if(!drv->AddEnumItem(@$, $1, none))
              YYABORT;
      }
    | ident_like ASSIGN enum_value
      {
          if(!drv->AddEnumItem(@$, $1, std::move($3)))
              YYABORT;
      }
    ;

enum_value
    : INTCONST
      {
          EnumValueSpec v; v.kind=1; v.text=std::move($1);
          $$ = std::move(v);
      }
    | MINUS INTCONST
      {
          EnumValueSpec v; v.kind=1; v.negative=true; v.text=std::move($2);
          $$ = std::move(v);
      }
    | BITSCONST
      {
          EnumValueSpec v; v.kind=2; v.text=std::move($1);
          $$ = std::move(v);
      }
    | MINUS BITSCONST
      {
          EnumValueSpec v; v.kind=2; v.negative=true; v.text=std::move($2);
          $$ = std::move(v);
      }
    | dotted_name
      {
          EnumValueSpec v; v.kind=3;
          const std::string &path=$1;
          auto pos=path.find('.');
          if(pos==std::string::npos || path.find('.',pos+1)!=std::string::npos)
          {
              drv->Error(@1, "enum value reference must be Enum.member");
              YYABORT;
          }
          v.ref_enum=path.substr(0,pos);
          v.ref_value=path.substr(pos+1);
          $$ = std::move(v);
      }
    | dotted_name SCOPE ident_like DOT ident_like
      {
          if(!drv->CheckPackagePrefix(@1, $1))
              YYABORT;
          EnumValueSpec v; v.kind=3; v.ref_enum=std::move($3); v.ref_value=std::move($5);
          $$ = std::move(v);
      }
    ;

/* ───────────────────────── 语句 ───────────────────────── */

top_block
    : LBRACE top_stmt_seq RBRACE
      {
          $$ = drv->MakeBlock(std::move($2));
      }
    ;

block
    : LBRACE stmt_seq RBRACE
      {
          $$ = drv->MakeBlock(std::move($2));
      }
    ;

top_stmt_seq
    : %empty    { $$ = StmtSeq(); }
    | top_stmt_seq top_stmt
      {
          $1.Push(std::move($2), drv->MakeLoc(@2));
          $$ = std::move($1);
      }
    ;

stmt_seq
    : %empty    { $$ = StmtSeq(); }
    | stmt_seq stmt
      {
          $1.Push(std::move($2), drv->MakeLoc(@2));
          $$ = std::move($1);
      }
    ;

top_stmt
    : stmt_common   { $$ = std::move($1); }
    | label_stmt    { $$ = std::move($1); }
    | top_block     { $$ = std::move($1); }   /* top 块中嵌套 {}：label 仍允许 */
    ;

stmt
    : stmt_common   { $$ = std::move($1); }
    | block         { $$ = std::move($1); }
    ;

label_stmt
    : IDENT COLON opt_semi
      {
          $$ = drv->MakeLabelStmt($1);
      }
    ;

stmt_common
    : var_decl      { $$ = std::move($1); }
    | expr_stmt     { $$ = std::move($1); }
    | if_stmt       { $$ = std::move($1); }
    | while_stmt    { $$ = std::move($1); }
    | do_stmt       { $$ = std::move($1); }
    | for_stmt      { $$ = std::move($1); }
    | switch_stmt   { $$ = std::move($1); }
    | enum_decl     { $$ = std::move($1); }
    | return_stmt   { $$ = std::move($1); }
    | goto_stmt     { $$ = std::move($1); }
    | break_stmt    { $$ = std::move($1); }
    | continue_stmt { $$ = std::move($1); }
    ;

var_decl
    : type IDENT opt_init SEMI
      {
          $$ = drv->MakeVarDecl(@$, $1, $2, std::move($3));
      }
    ;

opt_init
    : %empty        { $$ = nullptr; }
    | ASSIGN expr   { $$ = std::move($2); }
    /* F1：`type name = {…};` 裸花括号形式。ASSIGN 后的 LBRACE 不可能是语句块起始，
       且 expr 永不以 LBRACE 开头，故与 `ASSIGN expr` 无冲突。转换在 MakeVarDecl 完成。 */
    | ASSIGN brace_init { $$ = drv->MakeBraceInit(@$, std::move($2)); }
    ;

/* ── F1：批量初始化列表 ─────────────────────────────────────────────────
   brace_init 只出现在声明初始化位（opt_init），依声明类型在语义层校验形状：
     map<K,V> → 每项必须是 {k,v}；array<T>/set<T> → 每项必须是单个表达式。
   注意：不支持嵌套裸初始化（如 map<int,map<int,int>> 里的 {{1,{2,3}}}），
   内层请写完整形式 map<int,int>{{2,3}}。 */
brace_init
    : LBRACE brace_elems RBRACE   { $$ = std::move($2); }
    ;

brace_elems
    : %empty          { $$ = std::vector<hgl::devil::BracePair>(); }
    | brace_elem_list { $$ = std::move($1); }
    ;

brace_elem_list
    : brace_elem
      {
          $$ = std::vector<hgl::devil::BracePair>();
          $$.push_back(std::move($1));
      }
    | brace_elem_list COMMA brace_elem
      {
          $1.push_back(std::move($3));
          $$ = std::move($1);
      }
    ;

brace_elem
    : expr      { hgl::devil::BracePair p; p.a=std::move($1); $$ = std::move(p); }
    | map_pair  { $$ = std::move($1); }
    ;

/* 配对项 {k,v}：LBRACE ∉ first(expr)，故与 brace_elem : expr 分道明确 */
map_pair
    : LBRACE expr COMMA expr RBRACE
      {
          hgl::devil::BracePair p;
          p.a=std::move($2);
          p.b=std::move($4);
          $$ = std::move(p);
      }
    ;

map_pairs
    : map_pair
      {
          $$ = std::vector<hgl::devil::BracePair>();
          $$.push_back(std::move($1));
      }
    | map_pairs COMMA map_pair
      {
          $1.push_back(std::move($3));
          $$ = std::move($1);
      }
    ;

expr_stmt
    : expr SEMI
      {
          /* 语句级表达式；顶层 AssignExpr 转为 AssignStmt（与 VM 字节码路径对齐） */
          $$ = drv->MakeStmtFromExpr(@$, std::move($1));
      }
    ;

if_stmt
    : IF LPAREN expr RPAREN stmt %prec NOELSE
      {
          $$ = drv->MakeIfStmt(@$, std::move($3), drv->WrapInBlock(std::move($5), @5), nullptr);
      }
    | IF LPAREN expr RPAREN stmt ELSE stmt
      {
          $$ = drv->MakeIfStmt(@$, std::move($3),
              drv->WrapInBlock(std::move($5), @5),
              drv->WrapInBlock(std::move($7), @7));
      }
    ;

while_stmt
    : WHILE LPAREN expr RPAREN stmt
      {
          $$ = drv->MakeWhileStmt(@$, std::move($3), drv->WrapInBlock(std::move($5), @5));
      }
    ;

do_stmt
    : DO stmt WHILE LPAREN expr RPAREN SEMI
      {
          $$ = drv->MakeDoWhileStmt(@$, drv->WrapInBlock(std::move($2), @2), std::move($5));
      }
    ;

// F3：范围 for。头形如 `IDENT COLON expr` / `IDENT COMMA IDENT COLON expr`。
// 与经典三段式共享 FOR LPAREN 前缀：状态 {FOR LPAREN IDENT·} 同时含 primary: IDENT· 归约项，
// 与后随 COLON/COMMA 构成 shift/reduce 冲突，默认 shift 即所需解（此位置的 COLON/COMMA
// 只可能来自范围 for，三元/逗号表达式在 for 头不可能先行）；归约路径则服务 `for(i=0;...)`。
for_stmt
    : FOR LPAREN for_init SEMI for_cond SEMI for_post RPAREN stmt
      {
          $$ = drv->MakeForStmt(@$, std::move($3), std::move($5), std::move($7),
              drv->WrapInBlock(std::move($9), @9));
      }
    | FOR LPAREN IDENT COLON expr RPAREN stmt
      {
          $$ = drv->MakeForRangeStmt(@$, std::move($3), std::string(), std::move($5),
              drv->WrapInBlock(std::move($7), @7));
      }
    | FOR LPAREN IDENT COMMA IDENT COLON expr RPAREN stmt
      {
          $$ = drv->MakeForRangeStmt(@$, std::move($3), std::move($5), std::move($7),
              drv->WrapInBlock(std::move($9), @9));
      }
    ;

for_init
    : %empty                { $$ = nullptr; }
    | type IDENT opt_init   { $$ = drv->MakeForVarDecl(@$, $1, $2, std::move($3)); }
    | expr                  { $$ = drv->MakeExprStmt(std::move($1)); }
    ;

for_cond
    : %empty    { $$ = nullptr; }
    | expr      { $$ = std::move($1); }
    ;

for_post
    : %empty    { $$ = nullptr; }
    | expr      { $$ = std::move($1); }
    ;

switch_stmt
    : SWITCH LPAREN expr RPAREN LBRACE case_seq RBRACE
      {
          $$ = drv->MakeSwitchStmt(@$, std::move($3), std::move($6));
      }
    ;

case_seq
    : %empty        { $$ = std::make_unique<SwitchData>(); }
    | case_seq case_clause
      {
          $1->cases.push_back(std::move(*$2));
          $$ = std::move($1);
      }
    | case_seq default_clause
      {
          if($1->default_block)
          {
              drv->Error(@2, "duplicate default in switch");
              YYABORT;
          }
          $1->default_block = std::move($2);
          $$ = std::move($1);
      }
    ;

case_clause
    : CASE expr COLON case_body
      {
          auto sc = std::make_unique<SwitchCase>();
          sc->expr = std::move($2);
          sc->block = std::move($4);
          $$ = std::move(sc);
      }
    ;

default_clause
    : DEFAULT COLON case_body
      {
          $$ = std::move($3);
      }
    ;

case_body
    : stmt_seq    { $$ = drv->MakeBlock(std::move($1)); }   /* 可为空序列 = 空 case */
    ;

return_stmt
    : RETURN SEMI
      {
          $$ = drv->MakeReturnStmt(std::unique_ptr<Expr>(nullptr));
      }
    | RETURN expr SEMI
      {
          $$ = drv->MakeReturnStmt(std::move($2));
      }
    ;

goto_stmt
    : GOTO ident_like SEMI
      {
          $$ = drv->MakeGotoStmt($2);
      }
    ;

break_stmt
    : BREAK SEMI    { $$ = drv->MakeBreakStmt(); }
    ;

continue_stmt
    : CONTINUE SEMI { $$ = drv->MakeContinueStmt(); }
    ;

opt_semi
    : %empty
    | SEMI
    ;

/* ───────────────────────── 类型 ───────────────────────── */

type
    : KW_BOOL   { $$ = drv->MakeType(TokenType::Bool,   "bool"); }
    | KW_STRING { $$ = drv->MakeType(TokenType::String, "string"); }
    | KW_INT    { $$ = drv->MakeType(TokenType::Int,    "int"); }
    | KW_UINT   { $$ = drv->MakeType(TokenType::UInt,   "uint"); }
    | KW_INT8   { $$ = drv->MakeType(TokenType::Int8,   "int8"); }
    | KW_UINT8  { $$ = drv->MakeType(TokenType::UInt8,  "uint8"); }
    | KW_INT16  { $$ = drv->MakeType(TokenType::Int16,  "int16"); }
    | KW_UINT16 { $$ = drv->MakeType(TokenType::UInt16, "uint16"); }
    | KW_INT64  { $$ = drv->MakeType(TokenType::Int64,  "int64"); }
    | KW_UINT64 { $$ = drv->MakeType(TokenType::UInt64, "uint64"); }
    | KW_FLOAT  { $$ = drv->MakeType(TokenType::Float,  "float"); }
    | KW_DOUBLE { $$ = drv->MakeType(TokenType::Double, "double"); }
    | ENUMTYPE  { $$ = drv->MakeType(TokenType::Identifier, $1); }
    | STRUCTTYPE { $$ = drv->MakeType(TokenType::Struct, $1); }
    | array_type { $$ = std::move($1); }
    | map_type   { $$ = std::move($1); }
    | set_type   { $$ = std::move($1); }
    ;

/* C3：容器泛型类型。KW_* 后的 mid-rule 动作递增 generic_depth，使词法把闭合
   `>>`/`>>>` 拆成独立 GT（嵌套泛型）；闭合 GT 后递减。深度仅在容器关键字+`<`
   之后增加，故普通比较 `a < b` 与 for 条件不受影响。 */
array_type
    : KW_ARRAY LT { drv->generic_depth++; } type GT
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Array;
          ts.name="array";
          ts.args.push_back(std::move($4));
          $$=std::move(ts);
      }
    ;

map_type
    : KW_MAP LT { drv->generic_depth++; } type COMMA type GT
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Map;
          ts.name="map";
          ts.args.push_back(std::move($4));
          ts.args.push_back(std::move($6));
          $$=std::move(ts);
      }
    ;

set_type
    : KW_SET LT { drv->generic_depth++; } type GT
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Set;
          ts.name="set";
          ts.args.push_back(std::move($4));
          $$=std::move(ts);
      }
    ;

ftype
    : type
    | KW_VOID   { $$ = drv->MakeType(TokenType::Void, "void"); }
    ;

/* ───────────────────────── 函数参数 ───────────────────────── */

params
    : %empty      { $$ = ParamList(); }
    | param_list
    ;

param_list
    : type IDENT
      {
          ParamList p;
          p.types.push_back($1);
          p.names.push_back(std::move($2));
          $$ = std::move(p);
      }
    | param_list COMMA type IDENT
      {
          $1.types.push_back($3);
          $1.names.push_back(std::move($4));
          $$ = std::move($1);
      }
    ;

ident_like
    : IDENT     { $$ = std::move($1); }
    | ENUMTYPE  { $$ = std::move($1); }
    ;

/* struct 声明名：prescan 已把结构体名登记为 STRUCTTYPE，故名字位须同时接受
   IDENT/ENUMTYPE/STRUCTTYPE（不并入 ident_like，避免 STRUCTTYPE 进入表达式值路径）。 */
struct_name
    : IDENT      { $$ = std::move($1); }
    | ENUMTYPE   { $$ = std::move($1); }
    | STRUCTTYPE { $$ = std::move($1); }
    ;

/* ───────────────────────── 表达式 ───────────────────────── */

expr
    : unary_expr { $$ = std::move($1); }
    | expr LOGOR expr   { $$ = drv->MakeBinary(@$, TokenType::Or,  std::move($1), std::move($3)); }
    | expr LOGAND expr  { $$ = drv->MakeBinary(@$, TokenType::And, std::move($1), std::move($3)); }
    | expr BITOR expr   { $$ = drv->MakeBinary(@$, TokenType::BitOr,  std::move($1), std::move($3)); }
    | expr BITXOR expr  { $$ = drv->MakeBinary(@$, TokenType::BitXor, std::move($1), std::move($3)); }
    | expr AMP expr     { $$ = drv->MakeBinary(@$, TokenType::Amp, std::move($1), std::move($3)); }
    | expr EQ expr      { $$ = drv->MakeBinary(@$, TokenType::Equal,   std::move($1), std::move($3)); }
    | expr NE expr      { $$ = drv->MakeBinary(@$, TokenType::NotEqual,std::move($1), std::move($3)); }
    | expr LT expr      { $$ = drv->MakeBinary(@$, TokenType::LessThan, std::move($1), std::move($3)); }
    | expr GT expr      { $$ = drv->MakeBinary(@$, TokenType::GreaterThan, std::move($1), std::move($3)); }
    | expr LE expr      { $$ = drv->MakeBinary(@$, TokenType::LessThanOrEqual, std::move($1), std::move($3)); }
    | expr GE expr      { $$ = drv->MakeBinary(@$, TokenType::GreaterThanOrEqual, std::move($1), std::move($3)); }
    | expr SHL expr     { $$ = drv->MakeBinary(@$, TokenType::BitShiftLeft, std::move($1), std::move($3)); }
    | expr SHR expr     { $$ = drv->MakeBinary(@$, TokenType::BitShiftRight, std::move($1), std::move($3)); }
    | expr SHRA expr    { $$ = drv->MakeBinary(@$, TokenType::BitShiftRightArith, std::move($1), std::move($3)); }
    | expr PLUS expr    { $$ = drv->MakeBinary(@$, TokenType::Plus,  std::move($1), std::move($3)); }
    | expr MINUS expr   { $$ = drv->MakeBinary(@$, TokenType::Minus, std::move($1), std::move($3)); }
    | expr STAR expr    { $$ = drv->MakeBinary(@$, TokenType::Star,   std::move($1), std::move($3)); }
    | expr SLASH expr   { $$ = drv->MakeBinary(@$, TokenType::Slash,  std::move($1), std::move($3)); }
    | expr PERCENT expr { $$ = drv->MakeBinary(@$, TokenType::Percent,std::move($1), std::move($3)); }
    | IDENT ASSIGN expr
      {
          /* 赋值是表达式：右结合，目标须为标识符 */
          $$ = drv->MakeAssignExpr(@2, $1, std::move($3));
      }
    | dotted_name DOT ident_like ASSIGN expr
      {
          /* 字段赋值 base.member = value（S3 单层）。 lookahead ASSIGN 时移进
             （优先于归约 dotted_name→primary），良性 shift/reduce，默认移进即所需。 */
          $$ = drv->MakeFieldAssignExpr(@2, $1 + "." + $3, std::move($5));
      }
    | postfix_expr LBRACK expr RBRACK ASSIGN expr
      {
          /* C3：下标赋值 base[index] = value。ASSIGN 不在 follow(postfix_expr)
             （无 `expr ASSIGN` 规则），故 RBRACK 后 lookahead ASSIGN 确定移进，无冲突。 */
          $$ = drv->MakeIndexAssignExpr(@$, std::move($1), std::move($3), std::move($6));
      }
    ;

/* C3：后缀下标读取 base[index]（左递归支持链式 a[i][j]）。下标赋值见 expr 的
   `postfix_expr LBRACK expr RBRACK ASSIGN expr`；二者共享前缀引入 1 个良性
   shift/reduce（lookahead "["，默认移进＝继续下标链），详见 %% 前说明。 */
postfix_expr
    : primary { $$ = std::move($1); }
    | postfix_expr LBRACK expr RBRACK
      {
          $$ = drv->MakeIndexExpr(@$, std::move($1), std::move($3));
      }
    ;

unary_expr
    : postfix_expr { $$ = std::move($1); }
    | MINUS unary_expr %prec NEG { $$ = drv->MakeUnary(@$, TokenType::Minus, std::move($2)); }
    | PLUS unary_expr  %prec NEG { $$ = drv->MakeUnary(@$, TokenType::Plus,  std::move($2)); }
    | NOT unary_expr   %prec NEG { $$ = drv->MakeUnary(@$, TokenType::Not,   std::move($2)); }
    | TILDE unary_expr %prec NEG { $$ = drv->MakeUnary(@$, TokenType::BitNot, std::move($2)); }
    ;

primary
    : INTCONST     { $$ = drv->MakeIntLiteral(@$, $1); }
    | BITSCONST    { $$ = drv->MakeHexLiteral(@$, $1); }
    | INT64CONST   { $$ = drv->MakeInt64Literal(@$, $1); }
    | UINT64CONST  { $$ = drv->MakeUInt64Literal(@$, $1); }
    | FLOATCONST   { $$ = drv->MakeFloatLiteral(@$, $1); }
    | DOUBLECONST  { $$ = drv->MakeDoubleLiteral(@$, $1); }
    | STRCONST     { $$ = drv->MakeStringLiteral(std::move($1)); }
    | HEREDOC      { $$ = drv->MakeStringLiteral(std::move($1)); }
    | CHARCODE     { $$ = drv->MakeCharLiteral($1); }
    | KW_TRUE      { $$ = drv->MakeBoolLiteral(true); }
    | KW_FALSE     { $$ = drv->MakeBoolLiteral(false); }
    | dotted_name
      {
          /* 1 段=标识符；2 段=枚举成员 E.V；3+ 段=错误 */
          $$ = drv->MakePathExpr(@$, $1);
      }
    | dotted_name LPAREN args RPAREN
      {
          $$ = drv->MakeCallExpr(@$, $1, std::move($3));
      }
    | STRUCTTYPE LPAREN args RPAREN
      {
          /* 位置构造 TypeName(a,b,c)：按字段声明顺序 */
          $$ = drv->MakeStructInitExpr(@$, $1, false, std::move($3));
      }
    | STRUCTTYPE LBRACE args RBRACE
      {
          /* 聚合构造 TypeName{a,b,c}：按字段声明顺序 */
          $$ = drv->MakeStructInitExpr(@$, $1, true, std::move($3));
      }
    | array_type LPAREN args RPAREN
      {
          /* C3：定长零初始化 array<T>(n)。LPAREN ∉ follow(type)，故 array_type 后
             lookahead LPAREN 移进构造路径（而非归约为 type），无冲突。 */
          $$ = drv->MakeContainerInitExpr(@$, std::move($1), false, std::move($3));
      }
    | array_type LBRACE args RBRACE
      {
          /* C3：聚合构造 array<T>{a,b,c}。 */
          $$ = drv->MakeContainerInitExpr(@$, std::move($1), true, std::move($3));
      }
    | map_type LBRACE map_pairs RBRACE
      {
          /* F1：定类型 map 字面量 map<K,V>{{k,v},...}。摊平成交错 args[k0,v0,k1,v1,...]
             以复用 ContainerInitExpr，构建器无需新增节点类型。 */
          std::vector<std::unique_ptr<hgl::devil::Expr>> flat;
          flat.reserve($3.size()*2);
          for(auto &p:$3)
          {
              flat.push_back(std::move(p.a));
              flat.push_back(std::move(p.b));
          }
          $$ = drv->MakeContainerInitExpr(@$, std::move($1), true, std::move(flat));
      }
    | set_type LBRACE args RBRACE
      {
          /* F1：定类型 set 字面量 set<T>{a,b,c}。 */
          $$ = drv->MakeContainerInitExpr(@$, std::move($1), true, std::move($3));
      }
    | dotted_name SCOPE ident_like LPAREN args RPAREN
      {
          /* 限定调用 pkg::func(...) */
          $$ = drv->MakeQualifiedCallExpr(@$, $1, $3, std::move($5));
      }
    | dotted_name SCOPE ident_like DOT ident_like
      {
          /* 限定枚举成员 pkg::Enum.member */
          $$ = drv->MakeQualifiedEnumRefExpr(@$, $1, $3, $5);
      }
    | dotted_name SCOPE ident_like
      {
          /* 限定标识符 pkg::name（全局量在后续阶段支持） */
          $$ = drv->MakeQualifiedIdentExpr(@$, $1, $3);
      }
    | LPAREN expr RPAREN
      {
          $$ = std::move($2);
      }
    | LPAREN type RPAREN unary_expr %prec CASTP
      {
          drv->WarnCast(@1);
          $$ = drv->MakeCastExpr(@$, $2, std::move($4));
      }
    | CAST LPAREN type COMMA expr RPAREN
      {
          drv->WarnCast(@1);
          $$ = drv->MakeCastExpr(@$, $3, std::move($5));
      }
    ;

args
    : %empty    { $$ = std::vector<std::unique_ptr<hgl::devil::Expr>>(); }
    | arg_list  { $$ = std::move($1); }
    ;

arg_list
    : expr
      {
          std::vector<std::unique_ptr<hgl::devil::Expr>> v;
          v.push_back(std::move($1));
          $$ = std::move(v);
      }
    | arg_list COMMA expr
      {
          $1.push_back(std::move($3));
          $$ = std::move($1);
      }
    ;

%%
