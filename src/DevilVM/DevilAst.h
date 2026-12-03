#pragma once

#include <hgl/devil/DevilToken.h>
#include <hgl/devil/DevilType.h>
#include <hgl/devil/DevilValue.h>
#include <hgl/devil/DevilSourceLocation.h>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace hgl::devil
{
    // AST 节点仅承载语法结构：解析器构建、BytecodeBuilder 遍历发射字节码。
    // 执行一律走纯字节码 VM（阶段7 已删除 AST 解释器）。
    class Expr
    {
    public:
        virtual ~Expr()=default;
    };

    class Stmt
    {
    public:
        virtual ~Stmt()=default;
    };

    class LiteralExpr final:public Expr
    {
        AstValue value;

    public:
        explicit LiteralExpr(AstValue v):value(std::move(v)){}
        const AstValue &GetValue() const{return value;}
    };

    class EnumValueExpr final:public Expr
    {
        std::string enum_name;
        std::string value_name;
        std::string package;   // 限定包前缀（空=本包）；跨包成员值在链接期解析
        AstValue value;

    public:
        EnumValueExpr(std::string e,std::string v,AstValue av)
            : enum_name(std::move(e)), value_name(std::move(v)), value(std::move(av)){}
        const std::string &GetEnumName() const{return enum_name;}
        const std::string &GetValueName() const{return value_name;}
        const std::string &GetPackage() const{return package;}
        void SetPackage(std::string p){package=std::move(p);}
        const AstValue &GetValue() const{return value;}
        void SetValue(AstValue v){value=std::move(v);}
    };

    class IdentifierExpr final:public Expr
    {
        std::string name;
        std::string package;   // 限定包前缀（空=本包）；跨包全局在阶段9解析

    public:
        explicit IdentifierExpr(std::string n):name(std::move(n)){}
        const std::string &GetName() const{return name;}
        const std::string &GetPackage() const{return package;}
        void SetPackage(std::string p){package=std::move(p);}
    };

    class UnaryExpr final:public Expr
    {
        TokenType op;
        std::unique_ptr<Expr> expr;

    public:
        UnaryExpr(TokenType o,std::unique_ptr<Expr> e)
            : op(o), expr(std::move(e)){}
        TokenType GetOp() const{return op;}
        const Expr *GetExpr() const{return expr.get();}
    };

    class BinaryExpr final:public Expr
    {
        TokenType op;
        std::unique_ptr<Expr> left;
        std::unique_ptr<Expr> right;

    public:
        BinaryExpr(TokenType o,std::unique_ptr<Expr> l,std::unique_ptr<Expr> r)
            : op(o), left(std::move(l)), right(std::move(r)){}
        TokenType GetOp() const{return op;}
        const Expr *GetLeft() const{return left.get();}
        const Expr *GetRight() const{return right.get();}
    };

    class AssignExpr final:public Expr
    {
        std::string name;
        std::unique_ptr<Expr> value;

    public:
        AssignExpr(std::string n,std::unique_ptr<Expr> v)
            : name(std::move(n)), value(std::move(v)){}
        const std::string &GetName() const{return name;}
        const Expr *GetValue() const{return value.get();}
        std::unique_ptr<Expr> ReleaseValue(){return std::move(value);}
    };

    class CastExpr final:public Expr
    {
        TypeRef target_type;
        std::unique_ptr<Expr> value;

    public:
        CastExpr(TypeRef type,std::unique_ptr<Expr> v)
            : target_type(type), value(std::move(v)){}
        TypeRef GetTargetType() const{return target_type;}
        const Expr *GetValue() const{return value.get();}
    };

    class CallExpr final:public Expr
    {
        std::string name;
        std::string package;   // 限定包前缀（空=本包）；跨包 public+import 门禁在链接期校验
        std::vector<std::unique_ptr<Expr>> args;

    public:
        CallExpr(std::string n,std::vector<std::unique_ptr<Expr>> a)
            : name(std::move(n)), args(std::move(a)){}
        const std::string &GetName() const{return name;}
        const std::string &GetPackage() const{return package;}
        void SetPackage(std::string p){package=std::move(p);}
        const std::vector<std::unique_ptr<Expr>> &GetArgs() const{return args;}
    };

    class BlockStmt;

    // 成员读取 base.member。base 非解析期已知枚举时产生此节点（结构体字段或跨文件枚举占位）。
    // 链接期若 base 解析为枚举则置 is_enum/enum_value；否则构建期按 base 局部/全局的结构体类型解析字段。
    class MemberExpr final:public Expr
    {
        std::string base;
        std::string member;
        std::string package;   // 限定包前缀（空=本包）
        bool is_enum=false;
        AstValue enum_value=AstValue::MakeVoid();

    public:
        MemberExpr(std::string b,std::string m):base(std::move(b)),member(std::move(m)){}
        const std::string &GetBase() const{return base;}
        const std::string &GetMember() const{return member;}
        const std::string &GetPackage() const{return package;}
        void SetPackage(std::string p){package=std::move(p);}
        bool IsEnum() const{return is_enum;}
        const AstValue &GetEnumValue() const{return enum_value;}
        void SetEnumValue(AstValue v){is_enum=true;enum_value=std::move(v);}
    };

    // 字段赋值 base.member = value（S3 仅单层：base 为简单标识符）。
    class FieldAssignExpr final:public Expr
    {
        std::string base;
        std::string member;
        std::unique_ptr<Expr> value;

    public:
        FieldAssignExpr(std::string b,std::string m,std::unique_ptr<Expr> v)
            : base(std::move(b)),member(std::move(m)),value(std::move(v)){}
        const std::string &GetBase() const{return base;}
        const std::string &GetMember() const{return member;}
        const Expr *GetValue() const{return value.get();}
        std::unique_ptr<Expr> ReleaseValue(){return std::move(value);}
    };

    // 结构体构造 TypeName(args) 位置 / TypeName{args} 聚合（均按字段声明顺序）。
    // struct_id 为本模块局部 id，构建期经重映射表转全局 id。
    class StructInitExpr final:public Expr
    {
        std::string struct_name;
        int32_t struct_id;
        bool aggregate;
        std::vector<std::unique_ptr<Expr>> args;

    public:
        StructInitExpr(std::string n,int32_t id,bool agg,std::vector<std::unique_ptr<Expr>> a)
            : struct_name(std::move(n)),struct_id(id),aggregate(agg),args(std::move(a)){}
        const std::string &GetStructName() const{return struct_name;}
        int32_t GetStructId() const{return struct_id;}
        bool IsAggregate() const{return aggregate;}
        const std::vector<std::unique_ptr<Expr>> &GetArgs() const{return args;}
    };

    // F1：裸花括号批量初始化的单项。b 为空 → 单项 `{expr}`；b 非空 → 配对 `{a,b}`。
    struct BracePair
    {
        std::unique_ptr<Expr> a;
        std::unique_ptr<Expr> b;
    };

    // F1：裸花括号批量初始化 `map<K,V> m = {{1,2},{3,4}};`。仅在声明初始化位产生，
    // MakeVarDecl 依声明类型将其转换为 ContainerInitExpr（map→交错 args、array/set→
    // 单项 args），因此构建器与链接期永远见不到本节点。
    class BraceInitExpr final:public Expr
    {
        std::vector<BracePair> elems;

    public:
        explicit BraceInitExpr(std::vector<BracePair> e):elems(std::move(e)){}
        std::vector<BracePair> TakeElems(){return std::move(elems);}
        const std::vector<BracePair> &GetElems() const{return elems;}
    };

    // C3：容器构造 array<T>(n) 定长零初始化 / array<T>{…} 聚合；F1 扩展到
    // map<K,V>{…}（args 为交错的 k,v,k,v…）与 set<T>{…}（args 为元素列表）。
    // container_type 携带局部 container_id（构建期重映射为全局 id）。
    // aggregate=false 时 args 恰为 [n]（长度表达式，仅 array）；aggregate=true 时
    // array/set 的 args 为元素列表，map 的 args 为交错的键值序列 [k0,v0,k1,v1,…]。
    // 空构造（array<T> a; / map<K,V> m; / set<T> s;）不经此节点，由 VarDecl 零初始化发射 New*。
    class ContainerInitExpr final:public Expr
    {
        TypeRef container_type;
        bool aggregate;
        std::vector<std::unique_ptr<Expr>> args;

    public:
        ContainerInitExpr(TypeRef t,bool agg,std::vector<std::unique_ptr<Expr>> a)
            : container_type(t),aggregate(agg),args(std::move(a)){}
        TypeRef GetContainerType() const{return container_type;}
        bool IsAggregate() const{return aggregate;}
        const std::vector<std::unique_ptr<Expr>> &GetArgs() const{return args;}
    };

    // C3：下标读取 base[index]（array 索引为 int；map 索引为键类型 K）。
    class IndexExpr final:public Expr
    {
        std::unique_ptr<Expr> base;
        std::unique_ptr<Expr> index;

    public:
        IndexExpr(std::unique_ptr<Expr> b,std::unique_ptr<Expr> i)
            : base(std::move(b)),index(std::move(i)){}
        const Expr *GetBase() const{return base.get();}
        const Expr *GetIndex() const{return index.get();}
    };

    // C3：下标赋值 base[index] = value（产出 value，表达式语义）。
    class IndexAssignExpr final:public Expr
    {
        std::unique_ptr<Expr> base;
        std::unique_ptr<Expr> index;
        std::unique_ptr<Expr> value;

    public:
        IndexAssignExpr(std::unique_ptr<Expr> b,std::unique_ptr<Expr> i,std::unique_ptr<Expr> v)
            : base(std::move(b)),index(std::move(i)),value(std::move(v)){}
        const Expr *GetBase() const{return base.get();}
        const Expr *GetIndex() const{return index.get();}
        const Expr *GetValue() const{return value.get();}
    };

    class VarDeclStmt final:public Stmt
    {
        TypeRef type;
        std::string name;
        std::unique_ptr<Expr> init;

    public:
        VarDeclStmt(TypeRef t,std::string n,std::unique_ptr<Expr> i)
            : type(t), name(std::move(n)), init(std::move(i)){}
        TypeRef GetType() const{return type;}
        const std::string &GetName() const{return name;}
        const Expr *GetInit() const{return init.get();}
        bool HasInit() const{return static_cast<bool>(init);}
    };

    class AssignStmt final:public Stmt
    {
        std::string name;
        std::unique_ptr<Expr> value;

    public:
        AssignStmt(std::string n,std::unique_ptr<Expr> v)
            : name(std::move(n)), value(std::move(v)){}
        const std::string &GetName() const{return name;}
        const Expr *GetValue() const{return value.get();}
    };

    class ExprStmt final:public Stmt
    {
        std::unique_ptr<Expr> expr;

    public:
        explicit ExprStmt(std::unique_ptr<Expr> e):expr(std::move(e)){}
        const Expr *GetExpr() const{return expr.get();}
    };

    class ReturnStmt final:public Stmt
    {
        std::unique_ptr<Expr> expr;

    public:
        explicit ReturnStmt(std::unique_ptr<Expr> e):expr(std::move(e)){}
        const Expr *GetExpr() const{return expr.get();}
        bool HasExpr() const{return static_cast<bool>(expr);}
    };

    class GotoStmt final:public Stmt
    {
        std::string label;

    public:
        explicit GotoStmt(std::string l):label(std::move(l)){}
        const std::string &GetLabel() const{return label;}
    };

    class LabelStmt final:public Stmt
    {
        std::string label;

    public:
        explicit LabelStmt(std::string l):label(std::move(l)){}
        const std::string &GetLabel() const{return label;}
    };

    class IfStmt final:public Stmt
    {
        std::unique_ptr<Expr> cond;
        std::unique_ptr<BlockStmt> then_block;
        std::unique_ptr<BlockStmt> else_block;

    public:
        IfStmt(std::unique_ptr<Expr> c,std::unique_ptr<BlockStmt> t,std::unique_ptr<BlockStmt> e)
            : cond(std::move(c)), then_block(std::move(t)), else_block(std::move(e)){}
        const Expr *GetCond() const{return cond.get();}
        const BlockStmt *GetThen() const{return then_block.get();}
        const BlockStmt *GetElse() const{return else_block.get();}
    };

    class WhileStmt final:public Stmt
    {
        std::unique_ptr<Expr> cond;
        std::unique_ptr<BlockStmt> body;

    public:
        WhileStmt(std::unique_ptr<Expr> c,std::unique_ptr<BlockStmt> b)
            : cond(std::move(c)), body(std::move(b)){}
        const Expr *GetCond() const{return cond.get();}
        const BlockStmt *GetBody() const{return body.get();}
    };

    class DoWhileStmt final:public Stmt
    {
        std::unique_ptr<BlockStmt> body;
        std::unique_ptr<Expr> cond;

    public:
        DoWhileStmt(std::unique_ptr<BlockStmt> b,std::unique_ptr<Expr> c)
            : body(std::move(b)), cond(std::move(c)){}
        const BlockStmt *GetBody() const{return body.get();}
        const Expr *GetCond() const{return cond.get();}
    };

    class ForStmt final:public Stmt
    {
        std::unique_ptr<Stmt> init;
        std::unique_ptr<Expr> cond;
        std::unique_ptr<Expr> post;
        std::unique_ptr<BlockStmt> body;

    public:
        ForStmt(std::unique_ptr<Stmt> i,std::unique_ptr<Expr> c,std::unique_ptr<Expr> p,std::unique_ptr<BlockStmt> b)
            : init(std::move(i)), cond(std::move(c)), post(std::move(p)), body(std::move(b)){}
        const Stmt *GetInit() const{return init.get();}
        const Expr *GetCond() const{return cond.get();}
        const Expr *GetPost() const{return post.get();}
        const BlockStmt *GetBody() const{return body.get();}
    };

    // F3：范围 for —— for(v:容器){} / for(k,v:容器){}。var2 为空即单变量形式。
    // 可遍历对象只求值一次；元素/键的取法与元数校验由 BytecodeBuilder 按容器类型脱糖
    // （array: 1=元素 2=下标+元素；map: 必须 2=键+值；set: 必须 1=元素）。
    class ForRangeStmt final:public Stmt
    {
        std::string var1;
        std::string var2;
        std::unique_ptr<Expr> iterable;
        std::unique_ptr<BlockStmt> body;

    public:
        ForRangeStmt(std::string v1,std::string v2,std::unique_ptr<Expr> it,std::unique_ptr<BlockStmt> b)
            : var1(std::move(v1)), var2(std::move(v2)), iterable(std::move(it)), body(std::move(b)){}
        const std::string &GetVar1() const{return var1;}
        const std::string &GetVar2() const{return var2;}
        const Expr *GetIterable() const{return iterable.get();}
        const BlockStmt *GetBody() const{return body.get();}
    };

    struct SwitchCase
    {
        std::unique_ptr<Expr> expr;
        std::unique_ptr<BlockStmt> block;
    };

    class SwitchStmt final:public Stmt
    {
        std::unique_ptr<Expr> expr;
        std::vector<SwitchCase> cases;
        std::unique_ptr<BlockStmt> default_block;

    public:
        SwitchStmt(std::unique_ptr<Expr> e,std::vector<SwitchCase> c,std::unique_ptr<BlockStmt> d)
            : expr(std::move(e)), cases(std::move(c)), default_block(std::move(d)){}

        const Expr *GetExpr() const{return expr.get();}
        const std::vector<SwitchCase> &GetCases() const{return cases;}
        const BlockStmt *GetDefault() const{return default_block.get();}
    };

    class BreakStmt final:public Stmt
    {
    };

    class ContinueStmt final:public Stmt
    {
    };

    class EnumDeclStmt final:public Stmt
    {
    };

    // 结构体声明占位语句（定义已登记进 Module；函数体内出现时构建为空操作，与 EnumDeclStmt 一致）。
    class StructDeclStmt final:public Stmt
    {
    };

    class BlockStmt final:public Stmt
    {
        std::vector<std::unique_ptr<Stmt>> statements;
        std::vector<SourceLocation> statement_locations;

    public:
        explicit BlockStmt(std::vector<std::unique_ptr<Stmt>> stmts)
            : statements(std::move(stmts)){}

        BlockStmt(std::vector<std::unique_ptr<Stmt>> stmts,std::vector<SourceLocation> locations)
            : statements(std::move(stmts)), statement_locations(std::move(locations)){}

        const std::vector<std::unique_ptr<Stmt>> &GetStatements() const{return statements;}
        const std::vector<SourceLocation> &GetLocations() const{return statement_locations;}
    };
}

