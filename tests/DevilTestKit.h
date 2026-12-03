#pragma once

// DevilTestKit —— .ds 脚本测试 harness（头文件内联，供 DevilDSTests / 后续测试 exe 复用）。
//
// 脚本目录协议（tests/ds/ 下，注释行 // @ 开头）：
//   @expect-return N                期望 demo::main（或 @entry）返回 N；
//                                   默认流程强制 Serialize→Deserialize→Verify 往返（X1 教训）
//   @expect-build-error "substr"    期望编译失败且诊断信息含 substr
//   @expect-runtime-error "substr"  期望执行失败且 vm 错误信息含 substr
//   @expect-parse                   仅要求解析/编译通过（不执行；Parser 驱动使用）
//   @expect-reject                  仅要求解析拒绝（不校验消息；Parser 驱动使用）
//   @entry pkg::func                覆盖入口（默认 demo::main）
//   @known-fail <ID>                预期失败 XFAIL：套件仍绿；修复后若意外通过报 XPASS（提醒摘除标记）
//   @host-bind                      需要宿主函数（print 默认已绑定，此标记为语义声明）
//
// 用例组织：类别目录（features/edge/regress）中：
//   直接放置的 *.ds      = 单文件用例
//   子目录（含多个 .ds）  = 多文件用例，目录内全部 .ds 一起编译，指令从各文件聚合

#include <hgl/devil/DevilCompiler.h>
#include <hgl/devil/DevilModule.h>
#include <hgl/devil/DevilBytecode.h>

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace deviltest
{
    namespace fs = std::filesystem;

    // 宿主 print（脚本侧声明 public native void print(string s); 未声明则绑定无害）。
    inline void HostPrint(const char *text)
    {
        std::cout << "      | " << (text ? text : "(null)") << std::endl;
    }

    inline std::string Trim(const std::string &s)
    {
        size_t b = s.find_first_not_of(" \t\r\n");
        if(b == std::string::npos) return "";
        size_t e = s.find_last_not_of(" \t\r\n");
        return s.substr(b, e - b + 1);
    }

    // 取行内第一对双引号之间的内容。
    inline bool ExtractQuoted(const std::string &s, std::string &out)
    {
        size_t q1 = s.find('"');
        if(q1 == std::string::npos) return false;
        size_t q2 = s.find('"', q1 + 1);
        if(q2 == std::string::npos) return false;
        out = s.substr(q1 + 1, q2 - q1 - 1);
        return true;
    }

    struct Directive
    {
        bool wants_return = false;
        long long expected = 0;
        std::string build_err;      // 非空 = 期望编译失败且含此子串
        std::string runtime_err;    // 非空 = 期望运行失败且含此子串
        bool parse_only = false;    // @expect-parse
        bool reject = false;        // @expect-reject
        std::string known_fail;     // 非空 = XFAIL 标记（记录发现 ID）
        bool host_bind = false;
        std::string entry = "demo::main";
    };

    // 从单个脚本内容解析 // @ 指令行；非法指令返回 false。
    inline bool ParseDirectives(const std::string &text, Directive &d, std::string &error)
    {
        std::istringstream ss(text);
        std::string line;
        while(std::getline(ss, line))
        {
            std::string t = Trim(line);
            if(t.size() < 2 || t.compare(0, 2, "//") != 0) continue;
            std::string body = Trim(t.substr(2));
            if(body.empty() || body[0] != '@') continue;

            if(body.rfind("@expect-return", 0) == 0)
            {
                std::istringstream vs(body.substr(14));
                if(!(vs >> d.expected)) { error = "@expect-return needs an integer"; return false; }
                d.wants_return = true;
            }
            else if(body.rfind("@expect-build-error", 0) == 0)
            {
                if(!ExtractQuoted(body, d.build_err)) { error = "@expect-build-error needs \"substr\""; return false; }
            }
            else if(body.rfind("@expect-runtime-error", 0) == 0)
            {
                if(!ExtractQuoted(body, d.runtime_err)) { error = "@expect-runtime-error needs \"substr\""; return false; }
            }
            else if(body.rfind("@entry", 0) == 0)
            {
                std::istringstream vs(body.substr(6));
                if(!(vs >> d.entry)) { error = "@entry needs pkg::func"; return false; }
            }
            else if(body.rfind("@known-fail", 0) == 0)
            {
                std::istringstream vs(body.substr(11));
                if(!(vs >> d.known_fail)) { error = "@known-fail needs an ID"; return false; }
            }
            else if(body.rfind("@expect-parse", 0) == 0)
            {
                d.parse_only = true;
            }
            else if(body.rfind("@expect-reject", 0) == 0)
            {
                d.reject = true;
            }
            else if(body.rfind("@host-bind", 0) == 0)
            {
                d.host_bind = true;
            }
            else
            {
                error = "unknown directive: " + body;
                return false;
            }
        }
        return true;
    }

    inline bool ReadFileToString(const fs::path &p, std::string &out)
    {
        std::ifstream f(p, std::ios::binary);
        if(!f) return false;
        std::ostringstream ss;
        ss << f.rdbuf();
        out = ss.str();
        return true;
    }

    // 按 DEVIL_DS_DIR 相对路径加载脚本/样例（找不到返回空串）。
    inline std::string LoadDsFile(const std::string &rel)
    {
        std::string t;
#ifdef DEVIL_DS_DIR
        ReadFileToString(fs::path(DEVIL_DS_DIR) / rel, t);
#else
        ReadFileToString(fs::path("../tests/ds") / rel, t);
#endif
        return t;
    }

    inline std::string JoinDiagnostics(const hgl::devil::Compiler &c)
    {
        std::string all;
        for(const auto &dg : c.GetDiagnostics())
        {
            if(!all.empty()) all += " | ";
            all += dg.message;
        }
        return all;
    }

    enum class Status { Pass, Fail, Xfail, Xpass };

    inline const char *StatusName(Status s)
    {
        switch(s)
        {
            case Status::Pass:  return "PASS";
            case Status::Fail:  return "FAIL";
            case Status::Xfail: return "XFAIL";
            default:            return "XPASS";
        }
    }

    // 正向流程执行（不含 known-fail 判定）。返回 true=行为符合期望。
    // files: 用例全部源文件（多文件用例一起编译）。
    inline bool RunPipeline(const std::vector<fs::path> &files, const Directive &d, std::string &detail)
    {
        using namespace hgl::devil;

        Compiler c;
        for(const auto &f : files)
        {
            std::string text;
            if(!ReadFileToString(f, text))
            {
                detail = "cannot read " + f.string();
                return false;
            }
            const std::string name = f.filename().string();
            if(!c.AddSource(text.c_str(), -1, name.c_str()))
            {
                if(!d.build_err.empty())
                {
                    const std::string diags = JoinDiagnostics(c);
                    if(diags.find(d.build_err) != std::string::npos) return true;
                    detail = "build error mismatch: got [" + diags + "] want [" + d.build_err + "]";
                    return false;
                }
                detail = "add source failed: " + JoinDiagnostics(c);
                return false;
            }
        }

        Program p;
        if(!c.BuildProgram(p))
        {
            if(!d.build_err.empty())
            {
                const std::string diags = JoinDiagnostics(c);
                if(diags.find(d.build_err) != std::string::npos) return true;
                detail = "build error mismatch: got [" + diags + "] want [" + d.build_err + "]";
                return false;
            }
            detail = "build failed: " + JoinDiagnostics(c);
            return false;
        }
        if(!d.build_err.empty())
        {
            detail = "expected build error [" + d.build_err + "] but build succeeded";
            return false;
        }

        // 强制制品往返：Program.Serialize → Program.Deserialize → Verify。
        std::vector<uint8_t> bytes;
        if(!p.Serialize(bytes)) { detail = "program serialize failed"; return false; }
        Program p2;
        if(!p2.Deserialize(bytes)) { detail = "program deserialize failed"; return false; }
        std::string verr;
        if(!p2.bytecode.Verify(verr)) { detail = "module verify failed: " + verr; return false; }

        hgl::devil::BindNative(p2.bytecode, "demo::print", &HostPrint);
        hgl::devil::BindNative(p2.bytecode, "app::print", &HostPrint);

        BytecodeVM vm(&p2.bytecode);
        if(!vm.Execute(d.entry, {}))
        {
            const std::string err = vm.GetError();
            if(!d.runtime_err.empty())
            {
                if(err.find(d.runtime_err) != std::string::npos) return true;
                detail = "runtime error mismatch: got [" + err + "] want [" + d.runtime_err + "]";
                return false;
            }
            detail = "runtime failed: " + err;
            return false;
        }
        if(!d.runtime_err.empty())
        {
            detail = "expected runtime error [" + d.runtime_err + "] but execution succeeded";
            return false;
        }
        if(d.wants_return)
        {
            const long long got = static_cast<long long>(vm.GetLastResult().ToInt64());
            if(got != d.expected)
            {
                detail = "return mismatch: got " + std::to_string(got) + " want " + std::to_string(d.expected);
                return false;
            }
        }
        return true;
    }

    struct Stats
    {
        int pass = 0, fail = 0, xfail = 0, xpass = 0;
        int Total() const { return pass + fail + xfail + xpass; }
        int Red() const { return fail + xpass; }   // 使套件变红的计数
    };

    // 目录内 .ds 列表（稳定排序）。recursive=true 用于多文件用例目录。
    inline std::vector<fs::path> CollectDs(const fs::path &dir, bool recursive)
    {
        std::vector<fs::path> out;
        std::error_code ec;
        if(!fs::exists(dir, ec)) return out;
        if(recursive)
        {
            for(const auto &e : fs::recursive_directory_iterator(dir))
                if(e.is_regular_file() && e.path().extension() == ".ds") out.push_back(e.path());
        }
        else
        {
            for(const auto &e : fs::directory_iterator(dir))
                if(e.is_regular_file() && e.path().extension() == ".ds") out.push_back(e.path());
        }
        std::sort(out.begin(), out.end());
        return out;
    }

    // 运行一个用例（files 可能来自多文件目录）。
    inline Status RunCase(const std::string &name, const std::vector<fs::path> &files, Stats &st)
    {
        Directive d;
        for(const auto &f : files)
        {
            std::string text, derr;
            if(!ReadFileToString(f, text))
            {
                std::cout << "[FAIL] " << name << " (cannot read " << f.string() << ")" << std::endl;
                ++st.fail;
                return Status::Fail;
            }
            if(!ParseDirectives(text, d, derr))
            {
                std::cout << "[FAIL] " << name << " (directive: " << derr << " in " << f.filename().string() << ")" << std::endl;
                ++st.fail;
                return Status::Fail;
            }
        }

        std::string detail;
        const bool ok = RunPipeline(files, d, detail);
        Status s;
        if(!d.known_fail.empty()) s = ok ? Status::Xpass : Status::Xfail;
        else                       s = ok ? Status::Pass  : Status::Fail;

        std::cout << "[" << StatusName(s) << "] " << name;
        if(!d.known_fail.empty()) std::cout << " (known-fail " << d.known_fail << ")";
        if(!detail.empty())       std::cout << "  -> " << detail;
        std::cout << std::endl;

        switch(s)
        {
            case Status::Pass:  ++st.pass;  break;
            case Status::Fail:  ++st.fail;  break;
            case Status::Xfail: ++st.xfail; break;
            default:            ++st.xpass; break;
        }
        return s;
    }

    // 运行类别目录：顶层 *.ds = 单文件用例；顶层子目录 = 一个多文件用例（目录内全部 .ds）。
    inline Stats RunSuite(const fs::path &dir)
    {
        Stats st;
        std::error_code ec;
        if(!fs::exists(dir, ec)) return st;

        std::vector<std::pair<std::string, std::vector<fs::path>>> cases;
        for(const auto &e : fs::directory_iterator(dir))
        {
            if(e.is_regular_file() && e.path().extension() == ".ds")
            {
                cases.emplace_back(e.path().stem().string(), std::vector<fs::path>{e.path()});
            }
            else if(e.is_directory())
            {
                const auto files = CollectDs(e.path(), true);
                if(!files.empty()) cases.emplace_back(e.path().filename().string(), files);
            }
        }
        std::sort(cases.begin(), cases.end());
        for(const auto &kv : cases) RunCase(kv.first, kv.second, st);
        return st;
    }

    inline void MergeStats(Stats &dst, const Stats &src)
    {
        dst.pass += src.pass; dst.fail += src.fail;
        dst.xfail += src.xfail; dst.xpass += src.xpass;
    }
}//namespace deviltest
