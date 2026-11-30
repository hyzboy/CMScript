#pragma once

#include <string>

namespace hgl::devil
{
    // 源码位置（1 基行/列），用于语法/链接/运行诊断的 caret 展示。
    struct SourceLocation
    {
        int line=0;
        int column=0;
        std::string line_text;
        std::string caret_line;
    };
}//namespace hgl::devil