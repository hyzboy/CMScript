#pragma once

// DBCM 模块序列化与 VM 状态序列化（阶段10）共用的底层读写原语。
// 内部头文件，非公共 API：仅供 DevilBytecodeSerialize.cpp / DevilBytecode.cpp 使用。
// 编码约定与 DBCM v3 一致：小端定长整数 + uint32 长度前缀字符串 + AstValue 带类型标签。

#include <cstdint>
#include <string>
#include <vector>
#include <hgl/devil/DevilValue.h>

namespace hgl::devil::bytecode_io
{
    void WriteBytes(std::vector<uint8_t> &out,const void *data,size_t size);
    bool ReadBytes(const std::vector<uint8_t> &data,size_t &offset,void *out,size_t size);

    bool WriteString(std::vector<uint8_t> &out,const std::string &value);
    bool ReadString(const std::vector<uint8_t> &data,size_t &offset,std::string &out_value);

    bool WriteValue(std::vector<uint8_t> &out,const AstValue &value);
    bool ReadValue(const std::vector<uint8_t> &data,size_t &offset,AstValue &out_value);
}//namespace hgl::devil::bytecode_io