#pragma once

// DevilScript 两段式编译器（阶段 2：单包符号模型）。
//   Compiler.AddSource  —— 逐源解析 + 收集符号（语法错误在此报）
//   Compiler.BuildProgram —— 整程序语义链接（查重/可见性/import 门禁/引用解析）+ 字节码发射
// 产物 Program 为内存态制品；版本化二进制格式（DBCM v4）在阶段 4 落地。
// 本阶段保留既有 AST/字节码引擎，Compiler 与其并行存在，示例在阶段 6 迁移到新 API。

#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include <ankerl/unordered_dense.h>
#include <hgl/devil/DevilToken.h>
#include <hgl/devil/DevilValue.h>
#include <hgl/devil/DevilSourceLocation.h>
#include <hgl/devil/DevilBytecode.h>

namespace hgl::devil
{
    class Module;

    // 诊断：语法错误（AddSource）与链接错误（BuildProgram）共用载体。
    struct Diagnostic
    {
        enum class Severity { Error, Warning };

        Severity severity=Severity::Error;
        std::string message;
        std::string package;
        std::string symbol;
        SourceLocation loc;
    };

    // 符号：函数/native/枚举/全局，附包归属与可见性。
    struct Symbol
    {
        enum class Kind { Func, Native, Enum, Global, Struct };

        Kind kind=Kind::Func;
        std::string name;             // 裸名
        std::string qualified_name;   // pkg::name
        std::string package;
        bool is_public=false;
        TypeRef result_type=TokenType::Void;
        std::vector<TypeRef> param_types;
        SourceLocation loc;
        ankerl::unordered_dense::map<std::string,AstValue> enum_members; // 仅 Enum：成员名→值（跨包解析）
        AstValue global_init=AstValue::MakeVoid();                       // 仅 Global：常量初始化值（解析期求值）
        std::vector<FieldDef> struct_fields;                             // 仅 Struct：字段定义（链接期布局）
    };

    // 包 = 命名空间。可调用(func/native)、枚举、全局各自独立命名空间。
    struct Package
    {
        std::string name;
        std::vector<std::string> imports;
        ankerl::unordered_dense::map<std::string,Symbol> callables;
        ankerl::unordered_dense::map<std::string,Symbol> enums;
        ankerl::unordered_dense::map<std::string,Symbol> globals;
        ankerl::unordered_dense::map<std::string,Symbol> structs;   // S1：结构体类型独立命名空间

        const Symbol *FindCallable(const std::string &name) const;
        const Symbol *FindEnum(const std::string &name) const;
        const Symbol *FindStruct(const std::string &name) const;
    };

    // 编译产物（内存态）。当前 DBCM v6 段布局：包/符号/native 导入/全局/枚举/函数表/结构体类型表/容器类型表。
    class Program
    {
    public:
        std::vector<Package> packages;
        BytecodeModule bytecode;

        const Package *FindPackage(const std::string &name) const;
        const Symbol *FindSymbol(const std::string &pkg,const std::string &name) const;
        void Clear();

        // DBCM v6 制品读写（段表 + 结构体类型表 + 容器类型表）。Deserialize 后运行期信息在 bytecode。
        bool Serialize(std::vector<uint8_t> &out) const;
        bool Deserialize(const std::vector<uint8_t> &data);
    };

    class Compiler
    {
        std::vector<std::unique_ptr<Module>> sources_;
        std::vector<std::string> filenames_;
        std::vector<Diagnostic> diagnostics_;

    public:
        Compiler();
        ~Compiler();

        // 阶段一：解析单个源文件并收集符号；语法错误立即返回 false。
        bool AddSource(const char *src,int len=-1,const char *filename=nullptr);

        // 阶段二：整程序链接 + 发射。零源失败；链接错误聚合于 GetDiagnostics()。
        bool BuildProgram(Program &out);

        const std::vector<Diagnostic> &GetDiagnostics() const{return diagnostics_;}
        size_t GetSourceCount() const{return sources_.size();}
        void Clear();
    };
}//namespace hgl::devil