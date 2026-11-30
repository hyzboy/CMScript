#pragma once

#include <hgl/type/Str.Number.h>
#include <string>
#include <type_traits>

namespace hgl::devil
{
    // 数值转字符串统一走 hgl/type/Str.Number.h 的缓冲区接口
    // （与 DevilCommand.h 中 hgl::stoi/stou/stof 的原有设计保持一致），
    // 此处仅包装为 std::string 供 DevilVM 内部使用。
    template<typename T>
    inline std::string NumberToString(T value)
    {
        char buf[64];

        if constexpr(std::is_floating_point_v<T>)
        {
            hgl::ftos(buf,sizeof(buf),6,value);
            return std::string(buf);
        }
        else if constexpr(std::is_unsigned_v<T>)
        {
            hgl::utos(buf,sizeof(buf),value);
            return std::string(buf);
        }
        else
        {
            const int len=hgl::itos_rl(buf,sizeof(buf),value);
            if(len<=0)
                return std::string();
            return std::string(buf,static_cast<size_t>(len));
        }
    }
}//namespace hgl::devil