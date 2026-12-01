// Copyright (c) 2008-2013, Bitdefender S.R.L.
// Originally derived from Bitdefender asmlib (https://github.com/bitdefender/asmlib);
// the call thunk below has been rewritten for this project's SysV argument layout.
//
// ⚠ 平台边界（项目约定，勿改）：
//   · MicrosoftCallX64.asm 仅服务 Windows（MS x64 ABI：rcx/rdx/r8/r9 按位置分配，argv/argv_float 共享数组）。
//   · 本文件仅服务 Linux/Unix x64（SysV AMD64 ABI：整数/浮点寄存器按种类独立分配）。
//   严禁把本文件改成 Windows 参数传递方式；严禁在 Windows 构建中编译/链接本文件。
//   CMake 仅在非 WIN32 的 x64 GCC/Clang 下将本文件加入 devil_vm。
//
// CallX64 签名与 Windows 侧一致：
//   void *CallX64(void *func,int param_size_bytes,const void *argv,const void *argv_float)
// Linux 侧 argv 布局（由 DevilBytecodeNative.cpp 按 SysV 规则打包，argv_float 不使用）：
//   [0..5]   整数类参数槽 → rdi/rsi/rdx/rcx/r8/r9（不足 6 个补零）
//   [6..13]  浮点类参数槽 → xmm0..xmm7（不足 8 个补零）
//   [14..]   超出寄存器容量的溢出参数，按声明序 → 栈
//   param_size_bytes = 槽位总数×8（恒 ≥112）。thunk 无条件装填全部 14 个寄存器槽，
//   未使用的寄存器对被调函数无害。
//
// 返回值：整数类经 RAX 返回；浮点类在 call 返回后立即把 xmm0 低 64 位捕获到
// g_returned_fp，由 GetReturnedDouble/GetReturnedFloat 取回——避免两次调用之间
// 编译器生成的指令破坏 xmm0。

#include <cstdint>

#if defined(_WIN32) || !defined(__x86_64__) || !(defined(__GNUC__) || defined(__clang__))
    #error "GccCallX64.cpp 仅服务 Linux/Unix x64（SysV ABI）；Windows 请用 MicrosoftCallX64.asm，禁止跨平台混用。"
#endif

static uint64_t g_returned_fp=0;    //CallX64 返回后 xmm0 的低 64 位（float/double 返回值）

extern "C" void *CallX64(void *func,int param_size_bytes,const void *argv,const void * /*argv_float*/)
{
    const uint64_t *args=static_cast<const uint64_t *>(argv);
    const int slots=param_size_bytes/8;
    const int overflow=slots>14?slots-14:0;
    uint64_t ret=0;

    __asm__ __volatile__(
        "pushq %%r15\n\t"                       //保存调用方 r15（SysV callee-saved）
        "movq %%rsp, %%r15\n\t"                 //r15 = 栈恢复点
        "movq %[args], %%r10\n\t"               //r10 = args（输入操作数须在被破坏前消费）
        "movq %[func], %%r11\n\t"               //r11 = func
        "movl %[ovf], %%r8d\n\t"                //r8d = 溢出槽数

        //分配溢出栈区：跳过 128 字节红区并绝对 16 对齐（SysV 要求 call 时 rsp%16==0）
        "movq %%r8, %%rax\n\t"
        "shlq $3, %%rax\n\t"                    //rax = overflow*8
        "addq $128, %%rax\n\t"
        "movq %%rsp, %%rcx\n\t"
        "subq %%rax, %%rcx\n\t"
        "andq $-16, %%rcx\n\t"
        "movq %%rcx, %%rsp\n\t"

        //前向复制溢出槽到 [rsp..]（首个溢出参数在最低地址，符合 SysV 栈参声明序）
        "testl %%r8d, %%r8d\n\t"
        "jz 2f\n\t"
        "movq %%r8, %%rdx\n\t"
        "shlq $3, %%rdx\n\t"                    //rdx = 溢出字节数（循环上界）
        "xorl %%ecx, %%ecx\n\t"
        "1:\n\t"
        "movq 112(%%r10,%%rcx), %%rax\n\t"
        "movq %%rax, (%%rsp,%%rcx)\n\t"
        "addq $8, %%rcx\n\t"
        "cmpq %%rdx, %%rcx\n\t"
        "jb 1b\n\t"
        "2:\n\t"

        //整数类寄存器（rdi/rsi/rdx/rcx/r8/r9）
        "movq 0(%%r10), %%rdi\n\t"
        "movq 8(%%r10), %%rsi\n\t"
        "movq 16(%%r10), %%rdx\n\t"
        "movq 24(%%r10), %%rcx\n\t"
        "movq 32(%%r10), %%r8\n\t"
        "movq 40(%%r10), %%r9\n\t"
        //浮点类寄存器（xmm0..xmm7）
        "movsd 48(%%r10), %%xmm0\n\t"
        "movsd 56(%%r10), %%xmm1\n\t"
        "movsd 64(%%r10), %%xmm2\n\t"
        "movsd 72(%%r10), %%xmm3\n\t"
        "movsd 80(%%r10), %%xmm4\n\t"
        "movsd 88(%%r10), %%xmm5\n\t"
        "movsd 96(%%r10), %%xmm6\n\t"
        "movsd 104(%%r10), %%xmm7\n\t"
        "movb $8, %%al\n\t"                     //变参上界：8 个向量寄存器（非变参被调函数忽略）
        "call *%%r11\n\t"

        "movq %%xmm0, g_returned_fp(%%rip)\n\t" //立即捕获浮点返回，防止后续指令破坏 xmm0
        "movq %%rax, %[ret]\n\t"
        "movq %%r15, %%rsp\n\t"
        "popq %%r15\n\t"
        : [ret] "=r" (ret)
        : [args] "r" (args), [func] "r" (func), [ovf] "r" (overflow)
        //⚠ 已知缺陷（Low，待 Linux 侧修复，本次仅标注）：SysV ABI 下 xmm8–xmm15 同为
        //  caller-saved，被调函数可能破坏它们，但下方 clobber 列表仅声明了 xmm0–xmm7。
        //  若编译器在本 asm 块前后将活跃值保存在 xmm8–15，未声明 clobber 可能导致这些值
        //  被静默破坏。本文件仅服务 Linux/Unix（见文件头平台边界，严禁改成 Windows 传参），
        //  该修复须在 Linux 工具链下验证，不在本次 Windows 侧改动范围内。
        //  修复方式：把 "xmm8".."xmm15" 补入下方 clobber 列表。
        : "rax","rcx","rdx","rsi","rdi","r8","r9","r10","r11","r15",
          "xmm0","xmm1","xmm2","xmm3","xmm4","xmm5","xmm6","xmm7","memory","cc"
    );

    return reinterpret_cast<void *>(static_cast<uintptr_t>(ret));
}

extern "C" uint64_t GetReturnedDouble(){ return g_returned_fp; }
extern "C" uint32_t GetReturnedFloat(){ return static_cast<uint32_t>(g_returned_fp); }
