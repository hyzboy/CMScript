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
        bool switch_auto_break=false;
        bool qualify_calls=false;   // 编译器产物：调用操作数用限定名 pkg::name（默认旧引擎裸名）
        // 全程序 native 限定名集合（跨包 native 也走 CallNative）；为空时仅按宿主裸名判定。
        const ankerl::unordered_dense::set<std::string> *native_names=nullptr;
        // S3：模块局部 struct_id → 全程序全局 struct_id 重映射表（编译器收集期建立）。
        const std::vector<int32_t> *struct_remap=nullptr;

        int32_t AddLocal(const std::string &name);
        int32_t AddLocal(const std::string &name,TypeRef type);
        int32_t GetLocal(const std::string &name) const;
        int32_t MapStructId(int32_t local_id) const;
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
        const std::string &GetError() const{return error;}

        bool BuildFunction(const Func *func,BytecodeFunction &out_func);
        bool BuildAndAdd(const Func *func);
    };
}
