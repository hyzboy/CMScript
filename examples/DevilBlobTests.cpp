// DevilBlobTests —— t11：DBCS 状态 blob 解析加固回归（D1 计数预检 / D2 槽索引上限 / D3 事务化提交 / try-catch 兜底）。
// t12 追加 I 组：DBCM 模块层加固（D4 字段偏移/尺寸校验 / D5 重载清空 native_structs /
// D6 磁盘制品句柄 null-only / D12b VM::Load 事务式，坏制品不影响原模块）。
// 手工构造恶意/畸形 blob 验证 BytecodeVM::LoadState 全部安全失败且不破坏现有状态；
// 另含真实 SaveState→新 VM 往返、v2 兼容路径、以及 D3“失败后堆完好/成功后句柄可用”的事务性行为。
// 配套脚本：tests/ds/blob/blob_state.ds（全局 map 由 EnsureGlobals 惰性分配 2 个 live 容器槽）。

#include <hgl/devil/DevilModule.h>
#include <hgl/devil/DevilBytecode.h>
#include <hgl/devil/DevilRuntime.h>
#include "DevilTestKit.h"
#include "DevilBytecodeBuilder.h"
#include "DevilFunc.h"
#include "DevilBytecodeIO.h"
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#ifndef DEVIL_DS_DIR
#define DEVIL_DS_DIR "../tests/ds"
#endif

using namespace hgl::devil;

static int g_pass=0;
static int g_fail=0;

static void Check(bool ok,const char *what)
{
    if(ok)++g_pass;
    else {++g_fail;std::cout<<"FAIL: "<<what<<std::endl;}
}

static bool Has(const std::string &s,const char *sub){return s.find(sub)!=std::string::npos;}

// ── blob 构造原语（与 bytecode_io 小端编码一致）──────────────────────────
static void W32(std::vector<uint8_t> &d,uint32_t v){bytecode_io::WriteBytes(d,&v,4);}
static void W64(std::vector<uint8_t> &d,uint64_t v){bytecode_io::WriteBytes(d,&v,8);}

// 最小合法 blob：各段计数全 0 + Void 结果 + dvsStop + 空 error + 空堆 = 44 字节。
// 段偏移（供篡改用例引用）：magic=0 ver=4 fp=8 vs=16 cs=20 gl=24 result=28 state=32 err=36 heap=40
static std::vector<uint8_t> MakeValidBlob(BytecodeModule *bc,uint32_t version=3)
{
    std::vector<uint8_t> d;
    W32(d,0x53434244);
    W32(d,version);
    W64(d,bc->ComputeFingerprint());
    W32(d,0);                                       // vs_count
    W32(d,0);                                       // cs_count
    W32(d,0);                                       // gl_count
    bytecode_io::WriteValue(d,AstValue::MakeVoid());// last_result（4B tag）
    W32(d,static_cast<uint32_t>(dvsStop));          // state
    bytecode_io::WriteString(d,"");                 // error（4B 长度域）
    W32(d,0);                                       // heap_count
    return d;
}

static std::vector<uint8_t> Tamper32(const std::vector<uint8_t> &b,size_t off,uint32_t v)
{
    std::vector<uint8_t> d=b;
    std::memcpy(&d[off],&v,4);
    return d;
}

// v3 heap 记录：idx gen tid rc kind + fc/cnt（本用例只构造空载荷记录，够 D1/D2/头校验用）
static void WHeapRec(std::vector<uint8_t> &d,uint32_t idx,uint32_t gen,uint32_t tid,
                     uint32_t rc,uint32_t kind,uint32_t fc_or_cnt)
{
    W32(d,idx);W32(d,gen);W32(d,tid);W32(d,rc);W32(d,kind);W32(d,fc_or_cnt);
}

// 带 blob 的加载断言：期望失败且错误前缀正确（防“崩溃式通过”与静默成功）
static void ExpectLoadFail(BytecodeVM &vm,const std::vector<uint8_t> &blob,
                           const char *what,const char *err_sub=nullptr)
{
    const bool ok=vm.LoadState(blob);
    Check(!ok,what);
    if(!ok&&err_sub)Check(Has(vm.GetError(),err_sub),(std::string(what)+" [err:"+vm.GetError()+"]").c_str());
}

int main(int,char **)
{
    std::string script;
    if(!deviltest::ReadFileToString(deviltest::fs::path(DEVIL_DS_DIR)/"blob"/"blob_state.ds",script))
    {
        std::cout<<"blob test: cannot load blob/blob_state.ds"<<std::endl;
        return -1;
    }

    // 走编译器管线（与 DevilDSTests 一致）：全局容器方法调用需要限定名解析（qualify_calls）。
    Compiler compiler;
    if(!compiler.AddSource(script.c_str(),-1,"blob_state.ds"))
    {
        std::cout<<"blob test: AddSource failed "<<deviltest::JoinDiagnostics(compiler)<<std::endl;
        return -1;
    }
    Program program;
    if(!compiler.BuildProgram(program))
    {
        std::cout<<"blob test: BuildProgram failed "<<deviltest::JoinDiagnostics(compiler)<<std::endl;
        return -1;
    }
    BytecodeModule &bc=program.bytecode;

    // ── A：最小合法 blob ──────────────────────────────────────────────
    const std::vector<uint8_t> valid=MakeValidBlob(&bc);
    Check(valid.size()==44,"valid blob is 44 bytes (encoding drift guard)");
    {
        BytecodeVM vm(&bc);
        Check(vm.LoadState(valid),"minimal valid blob loads");
        Check(vm.GetError().empty(),"load clears error on success");
    }

    // ── B：D1 计数字段篡改（恶意 blob 快速失败，不触发大分配）──────────
    {
        BytecodeVM vm(&bc);
        ExpectLoadFail(vm,Tamper32(valid,16,0xFFFFFFFF),"vs_count max-tampered rejected","value_stack count out of range");
        ExpectLoadFail(vm,Tamper32(valid,16,1u<<24),"vs_count at cap+ rejected");
        ExpectLoadFail(vm,Tamper32(valid,20,0xFFFFFFFF),"cs_count max-tampered rejected","callstack count out of range");
        ExpectLoadFail(vm,Tamper32(valid,24,0xFFFFFFFF),"gl_count max-tampered rejected");
        ExpectLoadFail(vm,Tamper32(valid,40,0xFFFFFFFF),"heap_count max-tampered rejected","heap count out of range");
    }

    // ── C：D2 槽索引上限（先过 count_ok，再触发索引防线）────────────────
    {
        BytecodeVM vm(&bc);
        std::vector<uint8_t> d=valid;
        d.resize(40);W32(d,1);WHeapRec(d,0xFFFFFFF0u,1,0,1,0,0);   // heap_count=1 + 24B 记录
        ExpectLoadFail(vm,d,"huge heap slot index rejected","heap slot index too large");
        std::vector<uint8_t> e=valid;
        e.resize(40);W32(e,1);WHeapRec(e,0,0,0,1,0,0);              // generation=0
        ExpectLoadFail(vm,e,"zero generation rejected","bad heap slot header");
        std::vector<uint8_t> f=valid;
        f.resize(40);W32(f,2);WHeapRec(f,0,1,0,1,0,0);WHeapRec(f,0,2,0,1,0,0); // 重复索引
        ExpectLoadFail(vm,f,"duplicate slot index rejected","duplicate heap slot index");
        std::vector<uint8_t> g=valid;
        g.resize(40);W32(g,1);WHeapRec(g,0,1,0,1,1,0);              // kind=Native
        ExpectLoadFail(vm,g,"native kind rejected","bad heap kind");
        std::vector<uint8_t> h=valid;
        h.resize(40);W32(h,1);WHeapRec(h,0,1,0,1,9,0);              // kind 越界
        ExpectLoadFail(vm,h,"out-of-range kind rejected","bad heap kind");
        std::vector<uint8_t> i=valid;
        i.resize(40);W32(i,1);WHeapRec(i,0,1,0,1,0,0x7FFFFFFF);     // managed 字段数爆炸
        ExpectLoadFail(vm,i,"huge field_count rejected","heap field count out of range");
        std::vector<uint8_t> j=valid;
        j.resize(40);W32(j,1);WHeapRec(j,0,1,0,1,3,0xFFFFFFF0);     // map 条目数爆炸
        ExpectLoadFail(vm,j,"huge map count rejected","container count out of range");
    }

    // ── D：悬空句柄 / 尾部字节 / state 域 ──────────────────────────────
    {
        BytecodeVM vm(&bc);
        std::vector<uint8_t> d;
        W32(d,0x53434244);W32(d,3);W64(d,bc.ComputeFingerprint());
        W32(d,1);                                                   // vs_count=1
        bytecode_io::WriteValue(d,AstValue::MakeStruct((1ull<<32)|0u)); // 悬空 struct 句柄
        W32(d,0);W32(d,0);                                          // cs=0 gl=0
        bytecode_io::WriteValue(d,AstValue::MakeVoid());
        W32(d,static_cast<uint32_t>(dvsStop));
        bytecode_io::WriteString(d,"");
        W32(d,0);                                                   // heap_count=0 → 句柄无归属
        ExpectLoadFail(vm,d,"dangling struct handle in stack rejected","dangling handle in stack");

        std::vector<uint8_t> e=valid;e.push_back(0x41);
        ExpectLoadFail(vm,e,"trailing byte rejected","trailing bytes");

        ExpectLoadFail(vm,Tamper32(valid,32,5),"bad state value rejected","bad state value");

        std::vector<uint8_t> f=MakeValidBlob(&bc);
        f.resize(28);                                               // result 段被截断
        ExpectLoadFail(vm,f,"truncated last_result rejected");
    }

    // ── E：头部魔数/版本/指纹 + 逐步截断 ───────────────────────────────
    {
        BytecodeVM vm(&bc);
        ExpectLoadFail(vm,Tamper32(valid,0,0x12345678),"bad magic rejected","bad magic/version");
        ExpectLoadFail(vm,Tamper32(valid,4,4),"bad version rejected","bad magic/version");
        std::vector<uint8_t> fp=valid;fp[12]^=0x01;
        ExpectLoadFail(vm,fp,"fingerprint bit-flip rejected","fingerprint mismatch");
        for(size_t cut:{4u,8u,12u,16u,20u,24u,28u,32u,36u,40u,43u})
        {
            std::vector<uint8_t> t=valid;t.resize(cut);
            ExpectLoadFail(vm,t,"progressive truncation rejected");
        }
    }

    // ── F：v2 旧格式兼容（无 kind 字段，恒 Managed）────────────────────
    {
        BytecodeVM vm(&bc);
        std::vector<uint8_t> d=MakeValidBlob(&bc,2);
        d.resize(40);W32(d,1);
        W32(d,0);W32(d,1);W32(d,0);W32(d,1);W32(d,1);               // idx gen tid rc fc=1
        bytecode_io::WriteValue(d,AstValue::MakeInt(7));            // 1 个字段
        Check(vm.LoadState(d),"v2 legacy blob loads");
    }

    // ── G：真实 SaveState → 新 VM LoadState 往返 + 字节级等价 ──────────
    std::vector<uint8_t> s1;
    {
        BytecodeVM vm1(&bc);
        Check(vm1.Execute("blob::main",{}),"script main executes");
        Check(vm1.SaveState(s1),"savestate of live heap succeeds");
        Check(s1.size()>44,"saved blob carries heap records");
        BytecodeVM vm2(&bc);
        Check(vm2.LoadState(s1),"real blob loads into fresh vm");
        std::vector<uint8_t> s2;
        Check(vm2.SaveState(s2),"resave immediately after load succeeds");
        Check(s1==s2,"save/load/save byte-identical roundtrip");
        Check(vm2.Execute("blob::check",{}) && vm2.GetLastResult().ToInt()==2,"loaded vm sees g1.length()==2");
    }

    // ── H：D3 事务化：cap 卡死恢复 → 原堆完好；放开 cap → 句柄仍可用 ───
    {
        BytecodeVM vm3(&bc);
        Check(vm3.Execute("blob::main",{}),"transactional vm main executes");
        std::vector<uint8_t> tx;
        Check(vm3.SaveState(tx),"transactional savestate succeeds");

        vm3.GetStructHeap().SetCapSlots(1);                          // 恢复期必失败（2 个 live 槽）
        ExpectLoadFail(vm3,tx,"heap-cap load fails after restore","heap restore failed");
        Check(vm3.Execute("blob::check",{}) && vm3.GetLastResult().ToInt()==2,
              "heap intact after failed load (original slots survive)");

        vm3.GetStructHeap().SetCapSlots(static_cast<size_t>(-1));
        Check(vm3.LoadState(tx),"load succeeds once cap lifted");
        Check(vm3.Execute("blob::check",{}) && vm3.GetLastResult().ToInt()==2,
              "restored handles readable (length)");
        Check(vm3.Execute("blob::bump",{}) && vm3.GetLastResult().ToInt()==3,
              "restored map writable (MoveFrom back-pointer fixup)");
    }

    // ── I：DBCM 模块层加固（t12：D4 字段布局 / D5 native 生命周期 / D6 句柄走私 / D12b 事务式）──
    {
        // D4：Native 结构字段越过声明尺寸 → 拒载（运行期以 native_ptr+offset 寻址，伪造即任意相对读写）
        BytecodeModule m1;
        StructDef sd;
        sd.qualified_name="N";
        sd.kind=StructDef::Kind::Native;
        sd.size=4; sd.align=4;
        FieldDef fd; fd.name="f"; fd.type=TokenType::Int; fd.offset=100; fd.size=4;
        sd.fields.push_back(fd);
        m1.GetStructs().push_back(sd);
        std::vector<uint8_t> b1;
        Check(m1.Serialize(b1),"D4 oversized-offset module serializes");
        BytecodeModule r1;
        Check(!r1.Deserialize(b1),"D4 native field beyond struct size rejected");

        // D4b：负字段尺寸（Managed 也拒绝，防溢出传播）
        BytecodeModule m2;
        StructDef sd2; sd2.qualified_name="M"; sd2.size=8; sd2.align=4;
        FieldDef fd2; fd2.name="f"; fd2.type=TokenType::Int; fd2.offset=0; fd2.size=-1;
        sd2.fields.push_back(fd2);
        m2.GetStructs().push_back(sd2);
        std::vector<uint8_t> b2;
        Check(m2.Serialize(b2),"D4b serializes");
        BytecodeModule r2;
        Check(!r2.Deserialize(b2),"D4b negative field size rejected");

        // D6：磁盘制品携带非零 struct 句柄 → 拒载（句柄只在进程内 DBCS 流合法）
        BytecodeModule m3;
        GlobalDef g3; g3.qualified_name="gx"; g3.type=TokenType::Int;
        g3.init_value=AstValue::MakeStruct(0x1ull<<32);
        m3.GetGlobals().push_back(g3);
        std::vector<uint8_t> b3;
        Check(m3.Serialize(b3),"D6 serializes");
        BytecodeModule r3;
        Check(!r3.Deserialize(b3),"D6 smuggled struct handle rejected");

        // D6b：非零容器句柄同样走私路径
        BytecodeModule m4;
        GlobalDef g4; g4.qualified_name="gy"; g4.type=TokenType::Int;
        g4.init_value=AstValue::MakeMap(7);
        m4.GetGlobals().push_back(g4);
        std::vector<uint8_t> b4;
        Check(m4.Serialize(b4),"D6b serializes");
        BytecodeModule r4;
        Check(!r4.Deserialize(b4),"D6b smuggled container handle rejected");

        // D5：重载成功后 native_structs 必须清空（否则旧宿主布局与新模块错位 → 悬空指针）
        BytecodeModule m5;
        StructDef sd5; sd5.qualified_name="P"; sd5.kind=StructDef::Kind::Managed;
        sd5.size=8; sd5.align=4;
        FieldDef fd5; fd5.name="x"; fd5.type=TokenType::Int;
        sd5.fields.push_back(fd5);
        m5.GetStructs().push_back(sd5);
        std::vector<uint8_t> b5; Check(m5.Serialize(b5),"D5 module serializes");
        VM v5;
        Check(v5.Load(b5),"D5 first load ok");
        NativeStructInfo info; info.size=8; info.align=4; info.fields=sd5.fields;
        int32_t nid=v5.GetBytecodeModule()->BindNativeStruct("P",info);
        Check(nid>=0 && v5.GetBytecodeModule()->GetNativeStructInfo(nid)!=nullptr,
              "D5 native struct bound before reload");
        Check(v5.Load(b5),"D5 reload ok");
        Check(v5.GetBytecodeModule()->GetNativeStructInfo(nid)==nullptr,
              "D5 reload wipes native_structs (host must re-bind)");

        // D12b：VM::Load(bytes) 事务式——坏制品加载失败后原模块完好
        VM v6;
        Check(v6.Load(b5),"D12b good module loaded");
        Check(!v6.Load(b3),"D12b bad module load fails");
        Check(v6.GetBytecodeModule()->FindStruct("P")!=nullptr,
              "D12b module intact after failed load");
    }

    std::cout<<"DevilBlobTests: "<<g_pass<<" pass, "<<g_fail<<" fail"<<std::endl;
    return g_fail?1:0;
}
