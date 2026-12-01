/* DevilVM 词法分析器（flex 输入）。
 *
 * 严格类 C 词法：
 *   - 关键字含 enum/cast/goto 等；and/or/not/xor 为逻辑/位运算别名；
 *     int32/uint32 归一为 int/uint；func/const/class/interface/import/in/inout/out/null
 *     保留但语法层拒绝（func 给出明确诊断）。
 *   - 数字：十进制整数、0x 十六进制、float（f/F 后缀）、double（默认）、指数形式；
 *     不支持八进制字面量（0123 按十进制 123）。
 *   - 字符串支持转义（\n \r \t \0 \\ \' \" \xNN）与 \"\"\"heredoc\"\"\"；
 *     字符字面量 'a' / '\n' / '\xNN' 解析为 int 码点。
 *   - 未识别字符、未闭合字符串/字符/注释/heredoc 一律报错（严格模式，无容忍）。
 *
 * token 构造函数由 bison（api.token.constructor）生成；本扫描器不使用 bison-bridge。
 * 生成物 generated/DevilLexer.cpp 随仓库提交，默认构建无需 flex。
 */

%option reentrant noyywrap nounistd never-interactive 8bit nodefault
%option prefix="devil_"
%option nounput noinput

%{
#include "DevilFrontend.h"
#include "DevilNumber.h"

#include <string>
#include <unordered_map>

#define YY_DECL hgl::devil::DevilParser::symbol_type devil_lex(void *yyscanner,hgl::devil::DevilParseDriver *drv)

using hgl::devil::DevilParser;
using hgl::devil::DevilParseDriver;

#define YY_USER_ACTION drv->LexAdvance(yytext,yyleng);

/* 关键字表：返回 bison token 编号；-1 表示普通标识符 */
static int DevilKeywordToken(const std::string &text)
{
    static const std::unordered_map<std::string,int> table=
    {
        {"if",          DevilParser::token::IF},
        {"else",        DevilParser::token::ELSE},
        {"while",       DevilParser::token::WHILE},
        {"do",          DevilParser::token::DO},
        {"for",         DevilParser::token::FOR},
        {"switch",      DevilParser::token::SWITCH},
        {"case",        DevilParser::token::CASE},
        {"default",     DevilParser::token::DEFAULT},
        {"enum",        DevilParser::token::ENUM},
        {"struct",      DevilParser::token::KW_STRUCT},
        {"return",      DevilParser::token::RETURN},
        {"goto",        DevilParser::token::GOTO},
        {"break",       DevilParser::token::BREAK},
        {"continue",    DevilParser::token::CONTINUE},
        {"true",        DevilParser::token::KW_TRUE},
        {"false",       DevilParser::token::KW_FALSE},
        {"cast",        DevilParser::token::CAST},
        {"func",        DevilParser::token::FUNC},
        {"const",       DevilParser::token::KW_CONST},
        {"class",       DevilParser::token::KW_CLASS},
        {"interface",   DevilParser::token::KW_INTERFACE},
        {"import",      DevilParser::token::KW_IMPORT},
        {"package",     DevilParser::token::KW_PACKAGE},
        {"public",      DevilParser::token::KW_PUBLIC},
        {"private",     DevilParser::token::KW_PRIVATE},
        {"native",      DevilParser::token::KW_NATIVE},
        {"in",          DevilParser::token::KW_IN},
        {"inout",       DevilParser::token::KW_INOUT},
        {"out",         DevilParser::token::KW_OUT},
        {"null",        DevilParser::token::KW_NULL},
        {"bool",        DevilParser::token::KW_BOOL},
        {"string",      DevilParser::token::KW_STRING},
        {"int",         DevilParser::token::KW_INT},
        {"uint",        DevilParser::token::KW_UINT},
        {"int8",        DevilParser::token::KW_INT8},
        {"uint8",       DevilParser::token::KW_UINT8},
        {"int16",       DevilParser::token::KW_INT16},
        {"uint16",      DevilParser::token::KW_UINT16},
        {"int32",       DevilParser::token::KW_INT},
        {"uint32",      DevilParser::token::KW_UINT},
        {"int64",       DevilParser::token::KW_INT64},
        {"uint64",      DevilParser::token::KW_UINT64},
        {"float",       DevilParser::token::KW_FLOAT},
        {"void",        DevilParser::token::KW_VOID},
        {"double",      DevilParser::token::KW_DOUBLE},
        {"and",         DevilParser::token::LOGAND},
        {"or",          DevilParser::token::LOGOR},
        {"not",         DevilParser::token::NOT},
        {"xor",         DevilParser::token::BITXOR},
    };

    auto it=table.find(text);
    return it==table.end()?-1:it->second;
}

/* 浮点字面量：带 f/F 后缀 → FLOATCONST，否则 DOUBLECONST */
static DevilParser::symbol_type DevilFloatToken(const char *text,int len,DevilParseDriver *drv)
{
    std::string s(text,(size_t)len);
    auto loc=drv->TokLoc();
    if(!s.empty() && (s.back()=='f'||s.back()=='F'))
        return DevilParser::make_FLOATCONST(std::move(s),loc);
    return DevilParser::make_DOUBLECONST(std::move(s),loc);
}
%}

%x COMMENT HEREDOC

%%

[ \t\r\n]+              { /* 跳过空白 */ }
\xEF\xBB\xBF            { /* 跳过 UTF-8 BOM */ }

"//"[^\n]*              { /* 行注释 */ }
"/*"                    { BEGIN(COMMENT); }
<COMMENT>{
    [^*\n]+             { /* 注释内容 */ }
    "*"+[^*/\n]*        { /* 注释中的星号 */ }
    \n                  { /* 换行（位置由 YY_USER_ACTION 跟踪） */ }
    "*"+"/"             { BEGIN(INITIAL); }
    <<EOF>>             {
                            drv->Error(drv->TokLoc(),"unterminated comment");
                            BEGIN(INITIAL);
                            return DevilParser::make_YYEOF(drv->TokLoc());
                        }
}

\"\"\"                  { drv->heredoc_buf.clear(); BEGIN(HEREDOC); }
<HEREDOC>{
    \"\"\"              {
                            BEGIN(INITIAL);
                            return DevilParser::make_HEREDOC(drv->TakeHeredoc(),drv->TokLoc());
                        }
    [^"]+               { drv->heredoc_buf.append(yytext,(size_t)yyleng); }
    \"                  { drv->heredoc_buf.push_back('"'); }
    <<EOF>>             {
                            drv->Error(drv->TokLoc(),"unterminated heredoc string");
                            BEGIN(INITIAL);
                            return DevilParser::make_YYEOF(drv->TokLoc());
                        }
}

0[xX][0-9a-fA-F]+                       { return DevilParser::make_BITSCONST(std::string(yytext,(size_t)yyleng),drv->TokLoc()); }
0[xX][0-9a-fA-F]+[lL]                   { return DevilParser::make_INT64CONST(std::string(yytext,(size_t)yyleng),drv->TokLoc()); }
0[xX][0-9a-fA-F]+([uU][lL]|[lL][uU])    { return DevilParser::make_UINT64CONST(std::string(yytext,(size_t)yyleng),drv->TokLoc()); }
[0-9]+"."[0-9]+([eE][+-]?[0-9]+)?[fF]?  { return DevilFloatToken(yytext,yyleng,drv); }
[0-9]+"."([eE][+-]?[0-9]+)?[fF]?        { return DevilFloatToken(yytext,yyleng,drv); }
"."[0-9]+([eE][+-]?[0-9]+)?[fF]?        { return DevilFloatToken(yytext,yyleng,drv); }
[0-9]+[eE][+-]?[0-9]+[fF]?              { return DevilFloatToken(yytext,yyleng,drv); }
[0-9]+([uU][lL]|[lL][uU])               { return DevilParser::make_UINT64CONST(std::string(yytext,(size_t)yyleng),drv->TokLoc()); }
[0-9]+[lL]                              { return DevilParser::make_INT64CONST(std::string(yytext,(size_t)yyleng),drv->TokLoc()); }
[0-9]+                                  { return DevilParser::make_INTCONST(std::string(yytext,(size_t)yyleng),drv->TokLoc()); }

\"(\\.|[^"\\\n])*\"     {
                            auto loc=drv->TokLoc();
                            std::string out;
                            if(!drv->DecodeEscapes(yytext+1,yyleng-2,out,loc))
                                return DevilParser::make_YYEOF(loc);
                            return DevilParser::make_STRCONST(std::move(out),loc);
                        }
\"[^"\n]*               {
                            auto loc=drv->TokLoc();
                            drv->Error(loc,"unterminated string literal");
                            return DevilParser::make_YYEOF(loc);
                        }

'(\\.|[^'\\\n])*'       {
                            auto loc=drv->TokLoc();
                            std::string out;
                            if(!drv->DecodeEscapes(yytext+1,yyleng-2,out,loc))
                                return DevilParser::make_YYEOF(loc);
                            if(out.size()!=1)
                            {
                                drv->Error(loc,out.empty()?"empty character literal":"multi-character literal");
                                return DevilParser::make_YYEOF(loc);
                            }
                            return DevilParser::make_CHARCODE((int)(unsigned char)out[0],loc);
                        }
'[^'\n]*                {
                            auto loc=drv->TokLoc();
                            drv->Error(loc,"unterminated character literal");
                            return DevilParser::make_YYEOF(loc);
                        }

    /* C3：容器上下文关键字——仅当紧随 `<`（允许空白）时返回 KW_ARRAY/KW_MAP/KW_SET，
       否则落到下方标识符规则按 IDENT 处理（保留 native void set(int) 等既有用法）。
       置于标识符规则之前：等长匹配时 flex 取先出现的规则；arrayList 等更长匹配仍归 IDENT。 */
array[ \t]*/"<"         { return DevilParser::make_KW_ARRAY(drv->TokLoc()); }
map[ \t]*/"<"           { return DevilParser::make_KW_MAP(drv->TokLoc()); }
set[ \t]*/"<"           { return DevilParser::make_KW_SET(drv->TokLoc()); }

[A-Za-z_][A-Za-z0-9_]*  {
                            auto loc=drv->TokLoc();
                            std::string text(yytext,(size_t)yyleng);
                            int kw=DevilKeywordToken(text);

                            if(drv->prescan)
                            {
                                if(text=="enum")
                                {
                                    drv->prescan_expect_name=true;
                                    drv->prescan_expect_struct=false;
                                }
                                else if(text=="struct")
                                {
                                    drv->prescan_expect_struct=true;
                                    drv->prescan_expect_name=false;
                                }
                                else if(drv->prescan_expect_name && kw<0)
                                {
                                    drv->enum_names.insert(text);
                                    drv->prescan_expect_name=false;
                                }
                                else if(drv->prescan_expect_struct && kw<0)
                                {
                                    drv->struct_names.insert(text);
                                    drv->prescan_expect_struct=false;
                                }
                                else
                                {
                                    drv->prescan_expect_name=false;
                                    drv->prescan_expect_struct=false;
                                }
                            }

                            if(kw>=0)
                            {
                                if(kw==DevilParser::token::FUNC)
                                    drv->Error(loc,"'func' keyword is not supported. Use 'return_type name()' syntax.");
                                return DevilParser::symbol_type(kw,loc);
                            }

                            if(drv->enum_names.count(text) || drv->module->GetScriptEnum(text))
                                return DevilParser::make_ENUMTYPE(std::move(text),loc);
                            if(drv->struct_names.count(text) || drv->module->GetScriptStruct(text))
                                return DevilParser::make_STRUCTTYPE(std::move(text),loc);
                            return DevilParser::make_IDENT(std::move(text),loc);
                        }

">>>="                  { return DevilParser::make_SHRAASS(drv->TokLoc()); }
">>>"                   {
                            /* C3：泛型闭合嵌套（array<array<array<int>>>）拆为 3 个 GT，
                               多余 2 个暂存 pending_gt 由 DevilLexWrapped 补发。 */
                            if(drv->generic_depth>0){ drv->pending_gt+=2; return DevilParser::make_GT(drv->TokLoc()); }
                            return DevilParser::make_SHRA(drv->TokLoc());
                        }
"<<="                   { return DevilParser::make_SHLASS(drv->TokLoc()); }
">>="                   { return DevilParser::make_SHRASS(drv->TokLoc()); }
"<<"                    { return DevilParser::make_SHL(drv->TokLoc()); }
">>"                    {
                            /* C3：泛型闭合嵌套（array<array<int>>）拆为 2 个 GT。 */
                            if(drv->generic_depth>0){ drv->pending_gt+=1; return DevilParser::make_GT(drv->TokLoc()); }
                            return DevilParser::make_SHR(drv->TokLoc());
                        }
"=="                    { return DevilParser::make_EQ(drv->TokLoc()); }
"!="                    { return DevilParser::make_NE(drv->TokLoc()); }
"<="                    { return DevilParser::make_LE(drv->TokLoc()); }
">="                    { return DevilParser::make_GE(drv->TokLoc()); }
"&&"                    { return DevilParser::make_LOGAND(drv->TokLoc()); }
"||"                    { return DevilParser::make_LOGOR(drv->TokLoc()); }
"^^"                    { return DevilParser::make_LOGXOR(drv->TokLoc()); }
"++"                    { return DevilParser::make_INC(drv->TokLoc()); }
"--"                    { return DevilParser::make_DEC(drv->TokLoc()); }
"+="                    { return DevilParser::make_ADDASS(drv->TokLoc()); }
"-="                    { return DevilParser::make_SUBASS(drv->TokLoc()); }
"*="                    { return DevilParser::make_MULASS(drv->TokLoc()); }
"/="                    { return DevilParser::make_DIVASS(drv->TokLoc()); }
"%="                    { return DevilParser::make_MODASS(drv->TokLoc()); }
"|="                    { return DevilParser::make_ORASS(drv->TokLoc()); }
"&="                    { return DevilParser::make_ANDASS(drv->TokLoc()); }
"^="                    { return DevilParser::make_XORASS(drv->TokLoc()); }
"::"                    { return DevilParser::make_SCOPE(drv->TokLoc()); }
"+"                     { return DevilParser::make_PLUS(drv->TokLoc()); }
"-"                     { return DevilParser::make_MINUS(drv->TokLoc()); }
"*"                     { return DevilParser::make_STAR(drv->TokLoc()); }
"/"                     { return DevilParser::make_SLASH(drv->TokLoc()); }
"%"                     { return DevilParser::make_PERCENT(drv->TokLoc()); }
"="                     { return DevilParser::make_ASSIGN(drv->TokLoc()); }
"."                     { return DevilParser::make_DOT(drv->TokLoc()); }
"<"                     { return DevilParser::make_LT(drv->TokLoc()); }
">"                     { return DevilParser::make_GT(drv->TokLoc()); }
"&"                     { return DevilParser::make_AMP(drv->TokLoc()); }
"|"                     { return DevilParser::make_BITOR(drv->TokLoc()); }
"^"                     { return DevilParser::make_BITXOR(drv->TokLoc()); }
"~"                     { return DevilParser::make_TILDE(drv->TokLoc()); }
"!"                     { return DevilParser::make_NOT(drv->TokLoc()); }
"?"                     { return DevilParser::make_QMARK(drv->TokLoc()); }
"@"                     { return DevilParser::make_HANDLE(drv->TokLoc()); }
":"                     { return DevilParser::make_COLON(drv->TokLoc()); }
";"                     { return DevilParser::make_SEMI(drv->TokLoc()); }
","                     { return DevilParser::make_COMMA(drv->TokLoc()); }
"{"                     { return DevilParser::make_LBRACE(drv->TokLoc()); }
"}"                     { return DevilParser::make_RBRACE(drv->TokLoc()); }
"("                     { return DevilParser::make_LPAREN(drv->TokLoc()); }
")"                     { return DevilParser::make_RPAREN(drv->TokLoc()); }
"["                     { return DevilParser::make_LBRACK(drv->TokLoc()); }
"]"                     { return DevilParser::make_RBRACK(drv->TokLoc()); }

<<EOF>>                 { return DevilParser::make_YYEOF(drv->TokLoc()); }

.                       {
                            auto loc=drv->TokLoc();
                            drv->Error(loc,std::string("unexpected character: '")+yytext[0]+"'");
                            return DevilParser::make_YYEOF(loc);
                        }

%%