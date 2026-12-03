#pragma once

#include <string>
#include <vector>
#include <ankerl/unordered_dense.h>
#include <hgl/devil/DevilBytecode.h>
#include "DevilAst.h"
#include "DevilFunc.h"

namespace hgl::devil
{
    class Module;

    class BytecodeBuilder
    {
        Module *host_module=nullptr;
        BytecodeModule *bytecode_module=nullptr;
        std::string error;

        ankerl::unordered_dense::map<std::string,int32_t> locals;
        ankerl::unordered_dense::map<std::string,TypeRef> local_types;   // S3：局部/参数类型（局部 struct_id）
        ankerl::unordered_dense::map<std::string,size_t> labels;

        struct PendingJump
        {
            size_t index=0;
            std::string label;
        };

        std::vector<PendingJump> pending_gotos;

        struct LoopContext
        {
            std::vector<size_t> breaks;
            std::vector<size_t> continues;
            size_t continue_target=0;
            bool allow_continue=true;
        };

        std::vector<LoopContext> loop_stack;
        int32_t param_local_count=0;   // F3：本函数形参占用的局部槽数（循环变量不得遮蔽形参）
        TypeRef cur_return_type;       // C3：当前函数声明返回类型（BuildFunction 进入时设置）
        bool switch_auto_break=false;
        bool qualify_calls=false;   // 编译器产物：调用操作数用限定名 pkg::name（默认旧引擎裸名）
        // 全程序 native 限定名集合（跨包 native 也走 CallNative）；为空时仅按宿主裸名判定。
        const ankerl::unordered_dense::set<std::string> *native_names=nullptr;
        // S3：模块局部 struct_id → 全程序全局 struct_id 重映射表（编译器收集期建立）。
        const std::vector<int32_t> *struct_remap=nullptr;
        // C3：模块局部 container_id → 全程序全局 container_id 重映射表。
        // C1/C2：构建期可能追加条目（晚 intern 的 keys() 结果数组、跨包容器类型本地化），故为非 const。
        std::vector<int32_t> *container_remap=nullptr;

        int32_t AddLocal(const std::string &name);
        int32_t AddLocal(const std::string &name,TypeRef type);
        int32_t GetLocal(const std::string &name) const;
        int32_t MapStructId(int32_t local_id) const;
        int32_t MapContainerId(int32_t local_id) const;
        // C3：把全局 id 空间的类型逆映射回模块局部 id 空间（供类型推断/检查一致比较）。
        TypeRef ToLocalType(TypeRef t) const;
        // C1：构建期晚 intern 的容器类型补齐 remap（沿用 0b 结构去重语义），返回全局 id。
        int32_t EnsureContainerRemap(int32_t local_id);
        // C2：全局 container_id → 本模块局部 id（必要时克隆进宿主表）；失败置 error 返回 -1。
        int32_t LocalizeContainer(int32_t global_id);
        // C2：跨包类型引用本地化（容器走 LocalizeContainer，结构走 ToLocalType）。
        TypeRef LocalizeType(TypeRef t);
        // C3：轻量类型推断（局部 id 空间）；无法确定时返回 Void 哨兵，检查处跳过而非误报。
        TypeRef InferType(const Expr *expr);
        // C3：解析容器方法/下标的基址（局部或全局），输出加载操作码与操作数、局部容器类型。
        bool LookupContainerBase(const std::string &base,const std::string &pkg,
                                 OpCode &load_op,int32_t &load_arg,TypeRef &ct);
        // C3：发射容器方法调用（基址已解析）；按 kind+method 校验元数/实参类型并选择 opcode。
        bool BuildContainerMethod(BytecodeFunction &func,OpCode load_op,int32_t load_arg,
                                  TypeRef ct,const ContainerTypeDef &def,const std::string &method,
                                  const std::vector<std::unique_ptr<Expr>> &args);
        // F3：声明范围 for 的循环变量（局部是函数作用域，故同名复用既有槽位并做类型一致检查，禁止遮蔽形参）。
        bool DeclareLoopVar(const std::string &name,TypeRef type,int32_t &out_local);
        // S3：解析成员基址（局部/全局 struct），输出加载操作码与操作数、全局 struct_id、字段下标；不发射指令。
        bool LookupMemberBase(const std::string &base,const std::string &member,const std::string &pkg,
                              OpCode &load_op,int32_t &load_arg,int32_t &sid,int32_t &fidx);
        // 阶段9：按限定名 pkg::name 在输出模块全局表中查槽位；未找到返回 -1。
        int32_t ResolveGlobal(const std::string &pkg,const std::string &name) const;

        int32_t AddConst(BytecodeFunction &func,AstValue value);
        size_t Emit(BytecodeFunction &func,OpCode op,int32_t a=0,int32_t b=0,int32_t c=0);

        bool BuildExpr(BytecodeFunction &func,const Expr *expr);
        bool BuildStmt(BytecodeFunction &func,const Stmt *stmt);
        bool BuildBlock(BytecodeFunction &func,const BlockStmt *block);

    public:
        BytecodeBuilder()=default;
        explicit BytecodeBuilder(Module *module,BytecodeModule *out)
            : host_module(module), bytecode_module(out){}

        void SetHostModule(Module *module){host_module=module;}
        void SetOutput(BytecodeModule *out){bytecode_module=out;}
        void SetSwitchAutoBreak(bool value){switch_auto_break=value;}
        void SetQualifyCalls(bool value){qualify_calls=value;}
        void SetNativeNames(const ankerl::unordered_dense::set<std::string> *names){native_names=names;}
        void SetStructIdRemap(const std::vector<int32_t> *remap){struct_remap=remap;}
        void SetContainerIdRemap(std::vector<int32_t> *remap){container_remap=remap;}
        const std::string &GetError() const{return error;}

        bool BuildFunction(const Func *func,BytecodeFunction &out_func);
        bool BuildAndAdd(const Func *func);
    };
}
