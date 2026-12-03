// DevilDSTests —— tests/ds 脚本套件入口。
// 用法: DevilDSTests [ds_root]；缺省用编译期 DEVIL_DS_DIR，再回落相对路径。
// 退出码: 0 = 全绿（PASS+XFAIL）; 非 0 = 存在 FAIL/XPASS 或用例目录缺失。

#include "DevilTestKit.h"

#include <iostream>
#include <string>
#include <vector>

namespace
{
    deviltest::fs::path ResolveRoot(int argc, char **argv)
    {
        using deviltest::fs::path;
        std::vector<path> candidates;
        if(argc > 1) candidates.emplace_back(argv[1]);
#ifdef DEVIL_DS_DIR
        candidates.emplace_back(DEVIL_DS_DIR);
#endif
        candidates.emplace_back("tests/ds");
        candidates.emplace_back("ds");
        candidates.emplace_back("../tests/ds");
        for(const auto &c : candidates)
        {
            std::error_code ec;
            if(deviltest::fs::exists(c / "features", ec) || deviltest::fs::exists(c / "regress", ec)) return c;
        }
        return path();
    }
}

int main(int argc, char **argv)
{
    const deviltest::fs::path root = ResolveRoot(argc, argv);
    if(root.empty())
    {
        std::cout << "DevilDSTests: cannot locate ds root (pass it as argv[1])" << std::endl;
        return 2;
    }
    std::cout << "DevilDSTests: ds root = " << root.string() << std::endl;

    deviltest::Stats total;
    for(const char *cat : {"features", "edge", "regress"})
    {
        std::cout << "--- suite: " << cat << " ---" << std::endl;
        const deviltest::Stats st = deviltest::RunSuite(root / cat);
        std::cout << "    (" << cat << ": " << st.pass << " pass, " << st.xfail
                  << " xfail, " << st.fail << " fail, " << st.xpass << " xpass)" << std::endl;
        deviltest::MergeStats(total, st);
    }

    std::cout << "==== DevilDSTests summary: " << total.Total() << " cases | "
              << total.pass << " PASS | " << total.xfail << " XFAIL | "
              << total.fail << " FAIL | " << total.xpass << " XPASS ====" << std::endl;
    return total.Red() == 0 ? 0 : 1;
}
