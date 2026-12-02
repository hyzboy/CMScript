// Devil map<K,V> 范例：演示空构造 + set/get/has/remove/clear/length 方法、
// 下标读写 m[k]/m[k]=v、get(k,default) 缺省回退、keys() 快照（array<K>，按插入序 F2）、
// 批量字面量 map<K,V> m={{k,v},…}、struct 值，以及宿主侧 DevilMapRef 按句柄读取与插入序枚举。
// 所有实例一律经 C++ 分配器/统一实例堆管理（引用计数即时回收，为 tracing GC 打地基）。
#include <iostream>
#include <memory>
#include <string>
#include <hgl/devil/DevilVM.h>
#include <hgl/devil/DevilStruct.h>

namespace
{
    void PrintStr(const char *text)
    {
        std::cout << (text ? text : "(null)") << std::endl;
    }
}

int main()
{
    const char *script = R"SCRIPT(
package demo;

public native void print(string s);

public struct Vec3 { int x; int y; int z; }

public int vx(Vec3 v) { return v.x; }
public int sumkeys(array<int> ks)      // keys() 快照求和
{
    int s = 0;
    for (int i = 0; i < ks.length(); i = i + 1) { s = s + ks[i]; }
    return s;
}
public map<string,int> makeScores()    // 返回容器（句柄）
{
    map<string,int> m;
    m.set("a", 1);
    m.set("b", 2);
    return m;
}

public void main()
{
    // 1) 空构造 + set / get / length
    map<string,int> scores;
    scores.set("alice", 90);
    scores.set("bob", 80);
    print("set/get   : alice = " + itos(scores.get("alice")) + ", len = " + itos(scores.length()));

    // 1b) F1：批量字面量（声明初始化直接写 {key,value} 配对，无需逐项 set）
    map<string,int> init = {{"x",1},{"y",2},{"z",3}};
    print("literal   : y = " + itos(init.get("y")) + ", len = " + itos(init.length()));

    // 2) 下标读写 m[k] / m[k]=v
    scores["carol"] = 70;
    print("index rw  : carol = " + itos(scores["carol"]));

    // 3) has / get(k,default)
    if (scores.has("bob")) { print("has       : bob present"); }
    print("default   : nobody = " + itos(scores.get("nobody", -1)));

    // 4) remove
    if (scores.remove("alice")) { print("remove    : alice removed, len = " + itos(scores.length())); }

    // 5) 覆盖更新
    scores.set("bob", 85);
    print("overwrite : bob = " + itos(scores.get("bob")));

    // 6) keys() 快照（array<string>）——F2：按插入序返回（覆盖不移动位置，删除后重插落到尾部）
    array<string> ks = scores.keys();
    print("keys      : count = " + itos(ks.length()));
    string korder = "";
    for (int i = 0; i < ks.length(); i = i + 1) { korder = korder + ks[i] + " "; }
    print("keyorder  : " + korder);

    // 7) map<int,int> + keys 求和
    map<int,int> nums;
    nums.set(10, 1);
    nums.set(20, 2);
    nums.set(30, 3);
    print("sumkeys   : " + itos(sumkeys(nums.keys())));

    // 8) struct 值（经函数读取内层字段）
    map<int,Vec3> pts;
    pts.set(1, Vec3(5, 6, 7));
    Vec3 v = pts.get(1);
    print("struct val: vx = " + itos(vx(v)));

    // 9) clear
    scores.clear();
    print("clear     : len = " + itos(scores.length()));
}
)SCRIPT";

    hgl::devil::Compiler compiler;
    if(!compiler.AddSource(script))
    {
        std::cerr << "AddSource failed." << std::endl;
        return 1;
    }

    hgl::devil::Program program;
    if(!compiler.BuildProgram(program))
    {
        std::cerr << "BuildProgram failed." << std::endl;
        return 1;
    }

    hgl::devil::VM vm;
    if(!vm.Load(program))
    {
        std::cerr << "VM.Load failed." << std::endl;
        return 1;
    }
    if(!vm.BindNative("demo::print", &PrintStr))
    {
        std::cerr << "BindNative failed." << std::endl;
        return 1;
    }

    const std::unique_ptr<hgl::devil::Context> ctx(vm.CreateContext());
    ctx->SetStructCapSlots(1024);

    if(!ctx->Start("demo::main"))
    {
        std::cerr << "Script execution failed." << std::endl;
        return 1;
    }

    // 局部容器在帧弹出时即时回收，main 返回后存活计数归零。
    std::cout << "live after main = " << ctx->GetStructLiveCount() << std::endl;

    // 宿主返回 map + DevilMapRef 按句柄读取（managed 无宿主内存布局，不能按指针编组）。
    const hgl::devil::AstValue mp = ctx->Call("demo::makeScores", {});
    const hgl::devil::DevilMapRef ref(mp.ToContainerHandle(), &ctx->GetStructHeap());
    if(ref.IsValid())
    {
        hgl::devil::AstValue out;
        const bool found = ref.Data()->Get(hgl::devil::DevilKey::FromValue(hgl::devil::AstValue::MakeString("b")), out);
        std::cout << "host map    : makeScores.len = " << ref.Length()
                  << ", [b] = " << (found ? out.ToInt() : -1) << std::endl;
    }
    // F2：宿主侧按插入序枚举（First/Next 游标；遍历期间不得改写容器，游标即条目下标）。
    if(ref.IsValid())
    {
        std::cout << "host order  :";
        for(const hgl::devil::HashData::Entry *e = ref.First(); e != nullptr; e = ref.Next(e))
            std::cout << " " << e->key.s << "=" << e->value.ToInt();
        std::cout << std::endl;
    }

    return 0;
}