#pragma once

// DevilVM flex/bison 前端驱动：
// 语法动作通过本类构建 AST、注册脚本枚举/函数，并统一报告带源码位置的诊断。
// 词法（DevilLexer.l）与语法（DevilParser.y）生成的代码位于 generated/，随仓库提交，
// 默认构建不需要 flex/bison；仅在 DEVIL_REGEN_PARSER=ON 时重新生成。

#include "DevilAst.h"
#include "DevilFunc.h"
#include "generated/DevilParser.hpp"

#include <hgl/devil/DevilModule.h>
#include <hgl/log/Log.h>

#include <deque>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

namespace hgl::devil
{
    // 顶层声明可见性：默认包内可见，public 跨包/宿主可见。
    enum class DevilVisibility { Package, Public };

    class DevilParseDriver
    {
        OBJECT_LOGGER

    public:
        Module *module=nullptr;
        const char *source=nullptr;
        int source_length=0;
        bool has_error=false;
        std::string first_error;        // 首个错误文案（供 Compiler 诊断透传）

        // ── 包 / 导入 / 可见性状态 ────────────────────────────────────
        std::string package_name;
        bool package_set=false;
        DevilVisibility cur_visibility=DevilVisibility::Package;

        // ── 词法状态（YY_USER_ACTION 维护）────────────────────────────
        int lex_line=1;                 // 当前扫描位置（1 基）
        int lex_col=1;
        int tok_line=1;                 // 当前 token 起始位置
        int tok_col=1;
        bool prescan=false;             // 枚举名预扫描阶段
        bool prescan_expect_name=false;
        bool prescan_expect_struct=false;
        // C3：泛型嵌套深度（容器关键字+`<` 后递增，闭合 GT 后递减）。词法据此把
        // `>>`/`>>>` 拆成独立 GT；多余 GT 暂存 pending_gt，由 DevilLexWrapped 补发。
        int generic_depth=0;
        int pending_gt=0;
        // C9：词法前瞻规则“容器关键字+`<`”会把 `if (set < 3)` 之类表达式误判为
        // KW_ARRAY/KW_MAP/KW_SET。DevilLexWrapped 额外预读 1-2 个 token 判型：
        // `X < 类型token` 保留关键字，否则降级为 IDENT；预读多余 token 暂存队列按序补发。
        // 仅在正式解析阶段维护（预扫描直接调用 devil_lex，不经包装器）。
        std::deque<DevilParser::symbol_type> lex_queue; // symbol_type 不可拷贝，vector 扩容不兼容
        std::unordered_set<std::string> enum_names;
        std::unordered_set<std::string> struct_names;
        std::string heredoc_buf;

        // ── 函数构建状态 ──────────────────────────────────────────────
        Func *cur_func=nullptr;

        // ── 枚举构建状态 ──────────────────────────────────────────────
        bool in_enum=false;
        std::string enum_name;
        ScriptEnum enum_builder;
        int64_t enum_next=0;            // 自增游标（上一项值 + 1，首项为 0）

        // ── 结构体构建状态 ────────────────────────────────────────────
        bool in_struct=false;
        std::string struct_name;
        ScriptStruct struct_builder;

        explicit DevilParseDriver(Module *m):module(m){}

        using location_type=DevilParser::location_type;

        // ── 词法辅助 ──────────────────────────────────────────────────
        void LexAdvance(const char *text,int len);
        location_type TokLoc() const;
        std::string TakeHeredoc();
        bool DecodeEscapes(const char *body,int len,std::string &out,const location_type &loc);

        // ── 诊断 ──────────────────────────────────────────────────────
        SourceLocation MakeLoc(const location_type &loc);
        void Error(const location_type &loc,const std::string &msg);
        void Warning(const location_type &loc,const std::string &msg);
        void WarnCast(const location_type &loc);

        // ── 类型 ──────────────────────────────────────────────────────
        TypeSpec MakeType(TokenType raw,std::string name);
        TypeRef ResolveType(const TypeSpec &spec,const location_type &loc);

        // ── 包 / 导入 / 可见性 / native ───────────────────────────────
        bool SetPackage(const location_type &loc,const std::string &name);
        bool AddImport(const location_type &loc,const std::string &name);
        bool CheckPackagePrefix(const location_type &loc,const std::string &pkg);
        bool DeclareNative(const location_type &loc,const TypeSpec &ret,const std::string &name,ParamList params);
        bool DeclareGlobal(const location_type &loc,const TypeSpec &type,const std::string &name,std::unique_ptr<Expr> init);

        // ── 函数 ──────────────────────────────────────────────────────
        bool BeginFunc(const location_type &loc,const TypeSpec &ret,const std::string &name,ParamList params);
        bool EndFunc(const location_type &loc,std::unique_ptr<BlockStmt> body);

        // ── 枚举 ──────────────────────────────────────────────────────
        bool BeginEnum(const location_type &loc,const std::string &name,TokenType underlying);
        bool AddEnumItem(const location_type &loc,const std::string &name,EnumValueSpec spec);
        bool EndEnum(const location_type &loc);
        std::unique_ptr<Stmt> MakeEnumDeclStmt();

        // ── 结构体 ────────────────────────────────────────────────────
        bool BeginStruct(const location_type &loc,const std::string &name);
        bool AddStructField(const location_type &loc,const TypeSpec &type,const std::string &name);
        bool EndStruct(const location_type &loc);
        std::unique_ptr<Stmt> MakeStructDeclStmt();

        // ── 语句 ──────────────────────────────────────────────────────
        std::unique_ptr<BlockStmt> MakeBlock(StmtSeq seq);
        std::unique_ptr<BlockStmt> WrapInBlock(std::unique_ptr<Stmt> stmt,const location_type &loc);
        std::unique_ptr<Stmt> MakeVarDecl(const location_type &loc,const TypeSpec &type,const std::string &name,std::unique_ptr<Expr> init);
        std::unique_ptr<Stmt> MakeForVarDecl(const location_type &loc,const TypeSpec &type,const std::string &name,std::unique_ptr<Expr> init);
        std::unique_ptr<Stmt> MakeStmtFromExpr(const location_type &loc,std::unique_ptr<Expr> expr);
        std::unique_ptr<Stmt> MakeExprStmt(std::unique_ptr<Expr> expr);
        std::unique_ptr<Stmt> MakeReturnStmt(std::unique_ptr<Expr> expr);
        std::unique_ptr<Stmt> MakeGotoStmt(const std::string &label);
        std::unique_ptr<Stmt> MakeLabelStmt(const std::string &label);
        std::unique_ptr<Stmt> MakeBreakStmt();
        std::unique_ptr<Stmt> MakeContinueStmt();
        std::unique_ptr<Stmt> MakeIfStmt(const location_type &loc,std::unique_ptr<Expr> cond,std::unique_ptr<BlockStmt> then_block,std::unique_ptr<BlockStmt> else_block);
        std::unique_ptr<Stmt> MakeWhileStmt(const location_type &loc,std::unique_ptr<Expr> cond,std::unique_ptr<BlockStmt> body);
        std::unique_ptr<Stmt> MakeDoWhileStmt(const location_type &loc,std::unique_ptr<BlockStmt> body,std::unique_ptr<Expr> cond);
        std::unique_ptr<Stmt> MakeForStmt(const location_type &loc,std::unique_ptr<Stmt> init,std::unique_ptr<Expr> cond,std::unique_ptr<Expr> post,std::unique_ptr<BlockStmt> body);
        // F3：范围 for。v2 为空串表示单变量形式 for(v:c)
        std::unique_ptr<Stmt> MakeForRangeStmt(const location_type &loc,std::string v1,std::string v2,std::unique_ptr<Expr> iterable,std::unique_ptr<BlockStmt> body);
        std::unique_ptr<Stmt> MakeSwitchStmt(const location_type &loc,std::unique_ptr<Expr> expr,std::unique_ptr<SwitchData> data);

        // ── 表达式 ────────────────────────────────────────────────────
        std::unique_ptr<Expr> MakeBinary(const location_type &loc,TokenType op,std::unique_ptr<Expr> left,std::unique_ptr<Expr> right);
        std::unique_ptr<Expr> MakeUnary(const location_type &loc,TokenType op,std::unique_ptr<Expr> expr);
        std::unique_ptr<Expr> MakeAssignExpr(const location_type &loc,const std::string &name,std::unique_ptr<Expr> value);
        std::unique_ptr<Expr> MakeCastExpr(const location_type &loc,const TypeSpec &type,std::unique_ptr<Expr> value);
        std::unique_ptr<Expr> MakeCallExpr(const location_type &loc,const std::string &name,std::vector<std::unique_ptr<Expr>> args);
        std::unique_ptr<Expr> MakeEnumRefExpr(const location_type &loc,const std::string &enum_name,const std::string &value_name);
        std::unique_ptr<Expr> MakeMemberExpr(const location_type &loc,const std::string &base,const std::string &member);
        std::unique_ptr<Expr> MakeFieldAssignExpr(const location_type &loc,const std::string &path,std::unique_ptr<Expr> value);
        std::unique_ptr<Expr> MakeStructInitExpr(const location_type &loc,const std::string &name,bool aggregate,std::vector<std::unique_ptr<Expr>> args);
        // C3：容器构造/下标。MakeContainerInitExpr 支持 array（sized/aggregate）、
        // map/set 的 aggregate 花括号形式（F1）；map/set 仍不接受圆括号 sized 形式。
        std::unique_ptr<Expr> MakeContainerInitExpr(const location_type &loc,const TypeSpec &spec,bool aggregate,std::vector<std::unique_ptr<Expr>> args);
        // F1：裸花括号批量初始化 `{…}` / `{{k,v},…}`。仅在声明初始化位出现（opt_init），
        // 先原样包成 BraceInitExpr，再由 MakeVarDecl 依声明类型转成 ContainerInitExpr。
        std::unique_ptr<Expr> MakeBraceInit(const location_type &loc,std::vector<BracePair> elems);
        // F1：把 BraceInitExpr 按声明类型转换为容器构造表达式；失败已记错误并返回 nullptr。
        std::unique_ptr<Expr> ConvertBraceInit(const location_type &loc,const TypeSpec &spec,BraceInitExpr &bi);
        std::unique_ptr<Expr> MakeIndexExpr(const location_type &loc,std::unique_ptr<Expr> base,std::unique_ptr<Expr> index);
        std::unique_ptr<Expr> MakeIndexAssignExpr(const location_type &loc,std::unique_ptr<Expr> base,std::unique_ptr<Expr> index,std::unique_ptr<Expr> value);
        std::unique_ptr<Expr> MakePathExpr(const location_type &loc,const std::string &path);
        std::unique_ptr<Expr> MakeQualifiedCallExpr(const location_type &loc,const std::string &pkg,const std::string &name,std::vector<std::unique_ptr<Expr>> args);
        std::unique_ptr<Expr> MakeQualifiedEnumRefExpr(const location_type &loc,const std::string &pkg,const std::string &enum_name,const std::string &value_name);
        std::unique_ptr<Expr> MakeQualifiedIdentExpr(const location_type &loc,const std::string &pkg,const std::string &name);
        std::unique_ptr<Expr> MakeIdentifierExpr(std::string name);
        std::unique_ptr<Expr> MakeIntLiteral(const location_type &loc,const std::string &text);
        std::unique_ptr<Expr> MakeHexLiteral(const location_type &loc,const std::string &text);
        std::unique_ptr<Expr> MakeInt64Literal(const location_type &loc,const std::string &text);
        std::unique_ptr<Expr> MakeUInt64Literal(const location_type &loc,const std::string &text);
        std::unique_ptr<Expr> MakeFloatLiteral(const location_type &loc,const std::string &text);
        std::unique_ptr<Expr> MakeDoubleLiteral(const location_type &loc,const std::string &text);
        std::unique_ptr<Expr> MakeStringLiteral(std::string text);
        std::unique_ptr<Expr> MakeCharLiteral(int code);
        std::unique_ptr<Expr> MakeBoolLiteral(bool value);
    };

    // C3：词法包装器。pending_gt>0 时补发拆分出的 GT，否则转调全局 ::devil_lex
    // （flex 生成物在全局命名空间定义，故不在此声明 devil_lex，避免 hgl::devil 内
    // 出现与定义不一致的声明）；解析器经 `#define yylex DevilLexWrapped` 使用它。
    DevilParser::symbol_type DevilLexWrapped(void *yyscanner,DevilParseDriver *drv);

    // 解析整段脚本（函数与枚举），成功时函数/枚举已注册进 module。
    // error_out 非空时回填首个错误文案（语法/语义），失败诊断不再只有泛型 syntax error。
    bool ParseScript(Module *module,const char *source,int source_length,std::string *error_out=nullptr);

    // ParseTypeAndName 已移至 DevilToken.h（devil_vm 侧，Module::MapProperty 用）。
}