#pragma once

#include <string>
#include <hgl/type/Str.Number.h>
#include <vector>
#include <hgl/devil/DevilToken.h>
#include<hgl/log/Log.h>

namespace hgl::devil
{
    class Module;
    class Context;
    class Func;

    union SystemFuncParam          //函数参数
    {
        void *          void_pointer;

        char            c;
        char *          str;
        wchar_t         wc;
        wchar_t *       wide_str;
        u8char          u8c;
        u8char *        u8str;
        u16char         u16c;
        u16char *       u16str;
        u32char         u32c;
        u32char *       u32str;
        int             i;
        int *           int_pointer;
        uint            u;
        uint *          uint_pointer;
        float           f;
        float *         float_pointer;

        double          d;
        double *        double_pointer;
        uint64          ui64;
        int64           si64;
        uint64 *        u64_pointer;
        int64 *         i64_pointer;
    };//union SystemFuncParam

    struct FuncMap                 //真实函数映射
    {
        void *base;                     //基地址

        void *func;                     //函数地址

        TokenType result;              //返回类型

        std::vector<TokenType> param;        //参数类型

        FuncMap()
        {
            base=0;
            func=0;
        }

        bool Call(const SystemFuncParam *,const int,void *);
    };//struct FuncMap

    struct PropertyMap             //真实属性映射
    {
        TokenType type;                //数据类型

        void *address;                  //属性地址
    };

    //F12：旧 AST 解释器类族（Command/FuncCall/Value*/Comp*/Goto/Return 等）已删除——
    //字节码 VM 仅使用 SystemFuncParam/FuncMap/PropertyMap 做原生编组。
}//namespace hgl::devil
