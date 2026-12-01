#pragma once

#include <string>

namespace hgl::devil
{
    enum class TokenType
    {
        UnrecognizedToken,

        End,                 // End of file

        // White space and comments
        WhiteSpace,          // ' ', '\t', '\r', '\n'
        OnelineComment,      // // \n
        MultilineComment,    // /* */

        // Atoms
        Identifier,            // abc123
        IntConstant,           // 1234
        FloatConstant,         // 12.34e56f
        DoubleConstant,        // 12.34e56
        StringConstant,        // "123"
        HeredocStringConstant, // """text"""
        NonTerminatedStringConstant, // "123
        BitsConstant,          // 0xFFFF

        // Math operators
        Plus,                // +
        Minus,               // -
        Star,                // *
        Slash,               // /
        Percent,             // %

        Handle,              // #

        AddAssign,           // +=
        SubAssign,           // -=
        MulAssign,           // *=
        DivAssign,           // /=
        ModAssign,           // %=

        OrAssign,            // |=
        AndAssign,           // &=
        XorAssign,           // ^=
        ShiftLeftAssign,     // <<=
        ShiftRightLAssign,   // >>=
        ShiftRightAAssign,   // >>>=

        Inc,                 // ++
        Dec,                 // --

        Dot,                 // .

        // Statement tokens
        Assignment,          // =
        EndStatement,        // ;
        ListSeparator,       // ,
        StartStatementBlock, // {
        EndStatementBlock,   // }
        OpenParanthesis,     // (
        CloseParanthesis,    // )
        OpenBracket,         // [
        CloseBracket,        // ]
        Amp,                 // &

        // Bitwise operators
        BitOr,               // |
        BitNot,              // ~
        BitXor,              // ^
        BitShiftLeft,        // <<
        BitShiftRight,       // >>
        BitShiftRightArith,  // >>>

        // Compare operators
        Equal,               // ==
        NotEqual,            // !=
        LessThan,            // <
        GreaterThan,         // >
        LessThanOrEqual,     // <=
        GreaterThanOrEqual,  // >=

        Question,            // ?
        Colon,               // :
        Scope,               // ::

        // Reserved keywords
        If,                  // if
        Else,                // else
        For,                 // for
        While,               // while
        Bool,                // bool
        Import,              // import

        Goto,                // goto

        Enum,                // enum
        Func,                // function
        String,              // string

        Int,                 // int
        Int8,                // int8
        Int16,               // int16
        Int64,               // int64
        Interface,           // interface
        UInt,                // uint
        UInt8,               // uint8
        UInt16,              // uint16
        UInt64,              // uint64
        Float,               // float
        Void,                // void
        True,                // true
        False,               // false
        Return,              // return
        Not,                 // not
        And,                 // and
        Or,                  // or
        Xor,                 // xor
        Break,               // break
        Continue,            // continue
        Const,               // const
        Do,                  // do
        Double,              // double
        Switch,              // switch
        Case,                // case
        Default,             // default
        In,                  // in
        Out,                 // out
        InOut,               // inout
        Null,                // null
        Class,               // class
        Cast,                // cast
        Struct,              // struct（结构体类型；追加于枚举末尾以保持既有序号与 DBCM 序列化兼容）

        // C1：脚本容器类型关键字 array/map/set（追加于枚举末尾以保持既有序号与 DBCM 序列化兼容）
        Array,
        Map,
        Set,
    };

    /**
     * 返回 token 的规范拼写（运算符/关键字）；原子类 token（标识符、常量等）返回 nullptr
     */
    const char *GetTokenName(TokenType type);

    /**
     * 解析属性映射引导串 "<type> <name>"（Module::MapProperty 用）。
     * 纯类型名查表，不依赖 flex/bison 前端，属运行时（devil_vm）侧。
     */
    bool ParseTypeAndName(const char *intro,TokenType &type,std::string &name);

};//namespace hgl::devil
