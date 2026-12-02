// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton interface for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2021 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// As a special exception, you may create a larger work that contains
// part or all of the Bison parser skeleton and distribute that work
// under terms of your choice, so long as that work isn't itself a
// parser generator using the skeleton or a modified version thereof
// as a parser skeleton.  Alternatively, if you modify or redistribute
// the parser skeleton itself, you may (at your option) remove this
// special exception, which will cause the skeleton and the resulting
// Bison output files to be licensed under the GNU General Public
// License without this special exception.

// This special exception was added by the Free Software Foundation in
// version 2.2 of Bison.


/**
 ** \file generated/DevilParser.hpp
 ** Define the hgl::devil::parser class.
 */

// C++ LALR(1) parser skeleton written by Akim Demaille.

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.

#ifndef YY_YY_GENERATED_DEVILPARSER_HPP_INCLUDED
# define YY_YY_GENERATED_DEVILPARSER_HPP_INCLUDED
// "%code requires" blocks.
#line 29 "DevilParser.y"

    #include <string>
    #include <vector>
    #include <memory>
    #include "DevilAst.h"

    namespace hgl::devil
    {
        class Module;
        class Func;
        class DevilParseDriver;

        // 类型说明符：raw 为关键字对应 TokenType（枚举名为 Identifier），name 为文本
        struct TypeSpec
        {
            TokenType raw=TokenType::Void;
            std::string name;
            // C3：泛型实参（array<T> → [T]；map<K,V> → [K,V]；set<T> → [T]）。标量类型为空。
            std::vector<TypeSpec> args;
        };

        // 语句序列（与旧 BlockStmt 的 stmts+locations 平行数组对应）
        struct StmtSeq
        {
            std::vector<std::unique_ptr<Stmt>> stmts;
            std::vector<SourceLocation> locs;

            void Push(std::unique_ptr<Stmt> s,const SourceLocation &loc)
            {
                stmts.push_back(std::move(s));
                locs.push_back(loc);
            }
        };

        // enum 项值：kind 0=无值(自增) 1=十进制文本 2=十六进制文本 3=作用域引用
        struct EnumValueSpec
        {
            int kind=0;
            bool negative=false;
            std::string text;
            std::string ref_enum;
            std::string ref_value;
        };

        struct ParamList
        {
            std::vector<TypeSpec> types;
            std::vector<std::string> names;
        };

        struct SwitchData
        {
            std::vector<SwitchCase> cases;
            std::unique_ptr<BlockStmt> default_block;
        };
    }

#line 107 "generated/DevilParser.hpp"

# include <cassert>
# include <cstdlib> // std::abort
# include <iostream>
# include <stdexcept>
# include <string>
# include <vector>

#if defined __cplusplus
# define YY_CPLUSPLUS __cplusplus
#else
# define YY_CPLUSPLUS 199711L
#endif

// Support move semantics when possible.
#if 201103L <= YY_CPLUSPLUS
# define YY_MOVE           std::move
# define YY_MOVE_OR_COPY   move
# define YY_MOVE_REF(Type) Type&&
# define YY_RVREF(Type)    Type&&
# define YY_COPY(Type)     Type
#else
# define YY_MOVE
# define YY_MOVE_OR_COPY   copy
# define YY_MOVE_REF(Type) Type&
# define YY_RVREF(Type)    const Type&
# define YY_COPY(Type)     const Type&
#endif

// Support noexcept when possible.
#if 201103L <= YY_CPLUSPLUS
# define YY_NOEXCEPT noexcept
# define YY_NOTHROW
#else
# define YY_NOEXCEPT
# define YY_NOTHROW throw ()
#endif

// Support constexpr when possible.
#if 201703 <= YY_CPLUSPLUS
# define YY_CONSTEXPR constexpr
#else
# define YY_CONSTEXPR
#endif
# include "location.hh"
#include <typeinfo>
#ifndef YY_ASSERT
# include <cassert>
# define YY_ASSERT assert
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

#line 19 "DevilParser.y"
namespace hgl { namespace devil {
#line 248 "generated/DevilParser.hpp"




  /// A Bison parser.
  class DevilParser
  {
  public:
#ifdef YYSTYPE
# ifdef __GNUC__
#  pragma GCC message "bison: do not #define YYSTYPE in C++, use %define api.value.type"
# endif
    typedef YYSTYPE value_type;
#else
  /// A buffer to store and retrieve objects.
  ///
  /// Sort of a variant, but does not keep track of the nature
  /// of the stored data, since that knowledge is available
  /// via the current parser state.
  class value_type
  {
  public:
    /// Type of *this.
    typedef value_type self_type;

    /// Empty construction.
    value_type () YY_NOEXCEPT
      : yyraw_ ()
      , yytypeid_ (YY_NULLPTR)
    {}

    /// Construct and fill.
    template <typename T>
    value_type (YY_RVREF (T) t)
      : yytypeid_ (&typeid (T))
    {
      YY_ASSERT (sizeof (T) <= size);
      new (yyas_<T> ()) T (YY_MOVE (t));
    }

#if 201103L <= YY_CPLUSPLUS
    /// Non copyable.
    value_type (const self_type&) = delete;
    /// Non copyable.
    self_type& operator= (const self_type&) = delete;
#endif

    /// Destruction, allowed only if empty.
    ~value_type () YY_NOEXCEPT
    {
      YY_ASSERT (!yytypeid_);
    }

# if 201103L <= YY_CPLUSPLUS
    /// Instantiate a \a T in here from \a t.
    template <typename T, typename... U>
    T&
    emplace (U&&... u)
    {
      YY_ASSERT (!yytypeid_);
      YY_ASSERT (sizeof (T) <= size);
      yytypeid_ = & typeid (T);
      return *new (yyas_<T> ()) T (std::forward <U>(u)...);
    }
# else
    /// Instantiate an empty \a T in here.
    template <typename T>
    T&
    emplace ()
    {
      YY_ASSERT (!yytypeid_);
      YY_ASSERT (sizeof (T) <= size);
      yytypeid_ = & typeid (T);
      return *new (yyas_<T> ()) T ();
    }

    /// Instantiate a \a T in here from \a t.
    template <typename T>
    T&
    emplace (const T& t)
    {
      YY_ASSERT (!yytypeid_);
      YY_ASSERT (sizeof (T) <= size);
      yytypeid_ = & typeid (T);
      return *new (yyas_<T> ()) T (t);
    }
# endif

    /// Instantiate an empty \a T in here.
    /// Obsolete, use emplace.
    template <typename T>
    T&
    build ()
    {
      return emplace<T> ();
    }

    /// Instantiate a \a T in here from \a t.
    /// Obsolete, use emplace.
    template <typename T>
    T&
    build (const T& t)
    {
      return emplace<T> (t);
    }

    /// Accessor to a built \a T.
    template <typename T>
    T&
    as () YY_NOEXCEPT
    {
      YY_ASSERT (yytypeid_);
      YY_ASSERT (*yytypeid_ == typeid (T));
      YY_ASSERT (sizeof (T) <= size);
      return *yyas_<T> ();
    }

    /// Const accessor to a built \a T (for %printer).
    template <typename T>
    const T&
    as () const YY_NOEXCEPT
    {
      YY_ASSERT (yytypeid_);
      YY_ASSERT (*yytypeid_ == typeid (T));
      YY_ASSERT (sizeof (T) <= size);
      return *yyas_<T> ();
    }

    /// Swap the content with \a that, of same type.
    ///
    /// Both variants must be built beforehand, because swapping the actual
    /// data requires reading it (with as()), and this is not possible on
    /// unconstructed variants: it would require some dynamic testing, which
    /// should not be the variant's responsibility.
    /// Swapping between built and (possibly) non-built is done with
    /// self_type::move ().
    template <typename T>
    void
    swap (self_type& that) YY_NOEXCEPT
    {
      YY_ASSERT (yytypeid_);
      YY_ASSERT (*yytypeid_ == *that.yytypeid_);
      std::swap (as<T> (), that.as<T> ());
    }

    /// Move the content of \a that to this.
    ///
    /// Destroys \a that.
    template <typename T>
    void
    move (self_type& that)
    {
# if 201103L <= YY_CPLUSPLUS
      emplace<T> (std::move (that.as<T> ()));
# else
      emplace<T> ();
      swap<T> (that);
# endif
      that.destroy<T> ();
    }

# if 201103L <= YY_CPLUSPLUS
    /// Move the content of \a that to this.
    template <typename T>
    void
    move (self_type&& that)
    {
      emplace<T> (std::move (that.as<T> ()));
      that.destroy<T> ();
    }
#endif

    /// Copy the content of \a that to this.
    template <typename T>
    void
    copy (const self_type& that)
    {
      emplace<T> (that.as<T> ());
    }

    /// Destroy the stored \a T.
    template <typename T>
    void
    destroy ()
    {
      as<T> ().~T ();
      yytypeid_ = YY_NULLPTR;
    }

  private:
#if YY_CPLUSPLUS < 201103L
    /// Non copyable.
    value_type (const self_type&);
    /// Non copyable.
    self_type& operator= (const self_type&);
#endif

    /// Accessor to raw memory as \a T.
    template <typename T>
    T*
    yyas_ () YY_NOEXCEPT
    {
      void *yyp = yyraw_;
      return static_cast<T*> (yyp);
     }

    /// Const accessor to raw memory as \a T.
    template <typename T>
    const T*
    yyas_ () const YY_NOEXCEPT
    {
      const void *yyp = yyraw_;
      return static_cast<const T*> (yyp);
     }

    /// An auxiliary type to compute the largest semantic type.
    union union_type
    {
      // brace_elem
      // map_pair
      char dummy1[sizeof (hgl::devil::BracePair)];

      // enum_value
      char dummy2[sizeof (hgl::devil::EnumValueSpec)];

      // params
      // param_list
      char dummy3[sizeof (hgl::devil::ParamList)];

      // top_stmt_seq
      // stmt_seq
      char dummy4[sizeof (hgl::devil::StmtSeq)];

      // type
      // array_type
      // map_type
      // set_type
      // ftype
      char dummy5[sizeof (hgl::devil::TypeSpec)];

      // "character constant"
      // enum_utype
      char dummy6[sizeof (int)];

      // "identifier"
      // "enum type name"
      // "struct type name"
      // "integer constant"
      // "bit constant"
      // "float constant"
      // "double constant"
      // "int64 constant"
      // "uint64 constant"
      // "string constant"
      // "heredoc string"
      // dotted_name
      // ident_like
      // struct_name
      char dummy7[sizeof (std::string)];

      // case_clause
      char dummy8[sizeof (std::unique_ptr<SwitchCase>)];

      // top_block
      // block
      // default_clause
      // case_body
      char dummy9[sizeof (std::unique_ptr<hgl::devil::BlockStmt>)];

      // opt_init
      // for_cond
      // for_post
      // expr
      // postfix_expr
      // unary_expr
      // primary
      char dummy10[sizeof (std::unique_ptr<hgl::devil::Expr>)];

      // enum_decl
      // struct_decl
      // top_stmt
      // stmt
      // label_stmt
      // stmt_common
      // var_decl
      // expr_stmt
      // if_stmt
      // while_stmt
      // do_stmt
      // for_stmt
      // for_init
      // switch_stmt
      // return_stmt
      // goto_stmt
      // break_stmt
      // continue_stmt
      char dummy11[sizeof (std::unique_ptr<hgl::devil::Stmt>)];

      // case_seq
      char dummy12[sizeof (std::unique_ptr<hgl::devil::SwitchData>)];

      // brace_init
      // brace_elems
      // brace_elem_list
      // map_pairs
      char dummy13[sizeof (std::vector<hgl::devil::BracePair>)];

      // args
      // arg_list
      char dummy14[sizeof (std::vector<std::unique_ptr<hgl::devil::Expr>>)];
    };

    /// The size of the largest semantic type.
    enum { size = sizeof (union_type) };

    /// A buffer to store semantic values.
    union
    {
      /// Strongest alignment constraints.
      long double yyalign_me_;
      /// A buffer large enough to store any of the semantic values.
      char yyraw_[size];
    };

    /// Whether the content is built: if defined, the name of the stored type.
    const std::type_info *yytypeid_;
  };

#endif
    /// Backward compatibility (Bison 3.8).
    typedef value_type semantic_type;

    /// Symbol locations.
    typedef location location_type;

    /// Syntax errors thrown from user actions.
    struct syntax_error : std::runtime_error
    {
      syntax_error (const location_type& l, const std::string& m)
        : std::runtime_error (m)
        , location (l)
      {}

      syntax_error (const syntax_error& s)
        : std::runtime_error (s.what ())
        , location (s.location)
      {}

      ~syntax_error () YY_NOEXCEPT YY_NOTHROW;

      location_type location;
    };

    /// Token kinds.
    struct token
    {
      enum token_kind_type
      {
        YYEMPTY = -2,
    YYEOF = 0,                     // "end of file"
    YYerror = 256,                 // error
    YYUNDEF = 257,                 // "invalid token"
    IDENT = 258,                   // "identifier"
    ENUMTYPE = 259,                // "enum type name"
    STRUCTTYPE = 260,              // "struct type name"
    INTCONST = 261,                // "integer constant"
    BITSCONST = 262,               // "bit constant"
    FLOATCONST = 263,              // "float constant"
    DOUBLECONST = 264,             // "double constant"
    INT64CONST = 265,              // "int64 constant"
    UINT64CONST = 266,             // "uint64 constant"
    STRCONST = 267,                // "string constant"
    HEREDOC = 268,                 // "heredoc string"
    CHARCODE = 269,                // "character constant"
    PLUS = 270,                    // "+"
    MINUS = 271,                   // "-"
    STAR = 272,                    // "*"
    SLASH = 273,                   // "/"
    PERCENT = 274,                 // "%"
    ASSIGN = 275,                  // "="
    DOT = 276,                     // "."
    EQ = 277,                      // "=="
    NE = 278,                      // "!="
    LT = 279,                      // "<"
    GT = 280,                      // ">"
    LE = 281,                      // "<="
    GE = 282,                      // ">="
    SHL = 283,                     // "<<"
    SHR = 284,                     // ">>"
    SHRA = 285,                    // ">>>"
    AMP = 286,                     // "&"
    BITOR = 287,                   // "|"
    BITXOR = 288,                  // "^"
    TILDE = 289,                   // "~"
    LOGAND = 290,                  // "&&"
    LOGOR = 291,                   // "||"
    LOGXOR = 292,                  // "^^"
    NOT = 293,                     // "!"
    INC = 294,                     // "++"
    DEC = 295,                     // "--"
    QMARK = 296,                   // "?"
    HANDLE = 297,                  // "@"
    COLON = 298,                   // ":"
    SEMI = 299,                    // ";"
    COMMA = 300,                   // ","
    SCOPE = 301,                   // "::"
    LBRACE = 302,                  // "{"
    RBRACE = 303,                  // "}"
    LPAREN = 304,                  // "("
    RPAREN = 305,                  // ")"
    LBRACK = 306,                  // "["
    RBRACK = 307,                  // "]"
    ADDASS = 308,                  // "+="
    SUBASS = 309,                  // "-="
    MULASS = 310,                  // "*="
    DIVASS = 311,                  // "/="
    MODASS = 312,                  // "%="
    ORASS = 313,                   // "|="
    ANDASS = 314,                  // "&="
    XORASS = 315,                  // "^="
    SHLASS = 316,                  // "<<="
    SHRASS = 317,                  // ">>="
    SHRAASS = 318,                 // ">>>="
    CAST = 319,                    // "cast"
    IF = 320,                      // "if"
    ELSE = 321,                    // "else"
    WHILE = 322,                   // "while"
    DO = 323,                      // "do"
    FOR = 324,                     // "for"
    SWITCH = 325,                  // "switch"
    CASE = 326,                    // "case"
    DEFAULT = 327,                 // "default"
    ENUM = 328,                    // "enum"
    KW_STRUCT = 329,               // "struct"
    RETURN = 330,                  // "return"
    GOTO = 331,                    // "goto"
    BREAK = 332,                   // "break"
    CONTINUE = 333,                // "continue"
    KW_TRUE = 334,                 // "true"
    KW_FALSE = 335,                // "false"
    FUNC = 336,                    // "func"
    KW_BOOL = 337,                 // "bool"
    KW_STRING = 338,               // "string"
    KW_INT = 339,                  // "int"
    KW_UINT = 340,                 // "uint"
    KW_INT8 = 341,                 // "int8"
    KW_UINT8 = 342,                // "uint8"
    KW_INT16 = 343,                // "int16"
    KW_UINT16 = 344,               // "uint16"
    KW_FLOAT = 345,                // "float"
    KW_VOID = 346,                 // "void"
    KW_DOUBLE = 347,               // "double"
    KW_INT64 = 348,                // "int64"
    KW_UINT64 = 349,               // "uint64"
    KW_ARRAY = 350,                // "array"
    KW_MAP = 351,                  // "map"
    KW_SET = 352,                  // "set"
    KW_PACKAGE = 353,              // "package"
    KW_IMPORT = 354,               // "import"
    KW_PUBLIC = 355,               // "public"
    KW_NATIVE = 356,               // "native"
    KW_CONST = 357,                // "const"
    KW_CLASS = 358,                // "class"
    KW_INTERFACE = 359,            // "interface"
    KW_PRIVATE = 360,              // "private"
    KW_IN = 361,                   // "in"
    KW_INOUT = 362,                // "inout"
    KW_OUT = 363,                  // "out"
    KW_NULL = 364,                 // "null"
    NEG = 365,                     // NEG
    CASTP = 366,                   // CASTP
    NOELSE = 367                   // NOELSE
      };
      /// Backward compatibility alias (Bison 3.6).
      typedef token_kind_type yytokentype;
    };

    /// Token kind, as returned by yylex.
    typedef token::token_kind_type token_kind_type;

    /// Backward compatibility alias (Bison 3.6).
    typedef token_kind_type token_type;

    /// Symbol kinds.
    struct symbol_kind
    {
      enum symbol_kind_type
      {
        YYNTOKENS = 113, ///< Number of tokens.
        S_YYEMPTY = -2,
        S_YYEOF = 0,                             // "end of file"
        S_YYerror = 1,                           // error
        S_YYUNDEF = 2,                           // "invalid token"
        S_IDENT = 3,                             // "identifier"
        S_ENUMTYPE = 4,                          // "enum type name"
        S_STRUCTTYPE = 5,                        // "struct type name"
        S_INTCONST = 6,                          // "integer constant"
        S_BITSCONST = 7,                         // "bit constant"
        S_FLOATCONST = 8,                        // "float constant"
        S_DOUBLECONST = 9,                       // "double constant"
        S_INT64CONST = 10,                       // "int64 constant"
        S_UINT64CONST = 11,                      // "uint64 constant"
        S_STRCONST = 12,                         // "string constant"
        S_HEREDOC = 13,                          // "heredoc string"
        S_CHARCODE = 14,                         // "character constant"
        S_PLUS = 15,                             // "+"
        S_MINUS = 16,                            // "-"
        S_STAR = 17,                             // "*"
        S_SLASH = 18,                            // "/"
        S_PERCENT = 19,                          // "%"
        S_ASSIGN = 20,                           // "="
        S_DOT = 21,                              // "."
        S_EQ = 22,                               // "=="
        S_NE = 23,                               // "!="
        S_LT = 24,                               // "<"
        S_GT = 25,                               // ">"
        S_LE = 26,                               // "<="
        S_GE = 27,                               // ">="
        S_SHL = 28,                              // "<<"
        S_SHR = 29,                              // ">>"
        S_SHRA = 30,                             // ">>>"
        S_AMP = 31,                              // "&"
        S_BITOR = 32,                            // "|"
        S_BITXOR = 33,                           // "^"
        S_TILDE = 34,                            // "~"
        S_LOGAND = 35,                           // "&&"
        S_LOGOR = 36,                            // "||"
        S_LOGXOR = 37,                           // "^^"
        S_NOT = 38,                              // "!"
        S_INC = 39,                              // "++"
        S_DEC = 40,                              // "--"
        S_QMARK = 41,                            // "?"
        S_HANDLE = 42,                           // "@"
        S_COLON = 43,                            // ":"
        S_SEMI = 44,                             // ";"
        S_COMMA = 45,                            // ","
        S_SCOPE = 46,                            // "::"
        S_LBRACE = 47,                           // "{"
        S_RBRACE = 48,                           // "}"
        S_LPAREN = 49,                           // "("
        S_RPAREN = 50,                           // ")"
        S_LBRACK = 51,                           // "["
        S_RBRACK = 52,                           // "]"
        S_ADDASS = 53,                           // "+="
        S_SUBASS = 54,                           // "-="
        S_MULASS = 55,                           // "*="
        S_DIVASS = 56,                           // "/="
        S_MODASS = 57,                           // "%="
        S_ORASS = 58,                            // "|="
        S_ANDASS = 59,                           // "&="
        S_XORASS = 60,                           // "^="
        S_SHLASS = 61,                           // "<<="
        S_SHRASS = 62,                           // ">>="
        S_SHRAASS = 63,                          // ">>>="
        S_CAST = 64,                             // "cast"
        S_IF = 65,                               // "if"
        S_ELSE = 66,                             // "else"
        S_WHILE = 67,                            // "while"
        S_DO = 68,                               // "do"
        S_FOR = 69,                              // "for"
        S_SWITCH = 70,                           // "switch"
        S_CASE = 71,                             // "case"
        S_DEFAULT = 72,                          // "default"
        S_ENUM = 73,                             // "enum"
        S_KW_STRUCT = 74,                        // "struct"
        S_RETURN = 75,                           // "return"
        S_GOTO = 76,                             // "goto"
        S_BREAK = 77,                            // "break"
        S_CONTINUE = 78,                         // "continue"
        S_KW_TRUE = 79,                          // "true"
        S_KW_FALSE = 80,                         // "false"
        S_FUNC = 81,                             // "func"
        S_KW_BOOL = 82,                          // "bool"
        S_KW_STRING = 83,                        // "string"
        S_KW_INT = 84,                           // "int"
        S_KW_UINT = 85,                          // "uint"
        S_KW_INT8 = 86,                          // "int8"
        S_KW_UINT8 = 87,                         // "uint8"
        S_KW_INT16 = 88,                         // "int16"
        S_KW_UINT16 = 89,                        // "uint16"
        S_KW_FLOAT = 90,                         // "float"
        S_KW_VOID = 91,                          // "void"
        S_KW_DOUBLE = 92,                        // "double"
        S_KW_INT64 = 93,                         // "int64"
        S_KW_UINT64 = 94,                        // "uint64"
        S_KW_ARRAY = 95,                         // "array"
        S_KW_MAP = 96,                           // "map"
        S_KW_SET = 97,                           // "set"
        S_KW_PACKAGE = 98,                       // "package"
        S_KW_IMPORT = 99,                        // "import"
        S_KW_PUBLIC = 100,                       // "public"
        S_KW_NATIVE = 101,                       // "native"
        S_KW_CONST = 102,                        // "const"
        S_KW_CLASS = 103,                        // "class"
        S_KW_INTERFACE = 104,                    // "interface"
        S_KW_PRIVATE = 105,                      // "private"
        S_KW_IN = 106,                           // "in"
        S_KW_INOUT = 107,                        // "inout"
        S_KW_OUT = 108,                          // "out"
        S_KW_NULL = 109,                         // "null"
        S_NEG = 110,                             // NEG
        S_CASTP = 111,                           // CASTP
        S_NOELSE = 112,                          // NOELSE
        S_YYACCEPT = 113,                        // $accept
        S_program = 114,                         // program
        S_package_decl = 115,                    // package_decl
        S_import_list = 116,                     // import_list
        S_import_decl = 117,                     // import_decl
        S_top_items = 118,                       // top_items
        S_top_item = 119,                        // top_item
        S_120_1 = 120,                           // $@1
        S_121_2 = 121,                           // $@2
        S_top_decl = 122,                        // top_decl
        S_global_var_decl = 123,                 // global_var_decl
        S_native_decl = 124,                     // native_decl
        S_dotted_name = 125,                     // dotted_name
        S_func_def = 126,                        // func_def
        S_127_3 = 127,                           // $@3
        S_enum_decl = 128,                       // enum_decl
        S_129_4 = 129,                           // $@4
        S_enum_utype = 130,                      // enum_utype
        S_struct_decl = 131,                     // struct_decl
        S_132_5 = 132,                           // $@5
        S_struct_fields = 133,                   // struct_fields
        S_struct_field_list = 134,               // struct_field_list
        S_struct_field = 135,                    // struct_field
        S_enum_items = 136,                      // enum_items
        S_enum_item_list = 137,                  // enum_item_list
        S_enum_item = 138,                       // enum_item
        S_enum_value = 139,                      // enum_value
        S_top_block = 140,                       // top_block
        S_block = 141,                           // block
        S_top_stmt_seq = 142,                    // top_stmt_seq
        S_stmt_seq = 143,                        // stmt_seq
        S_top_stmt = 144,                        // top_stmt
        S_stmt = 145,                            // stmt
        S_label_stmt = 146,                      // label_stmt
        S_stmt_common = 147,                     // stmt_common
        S_var_decl = 148,                        // var_decl
        S_opt_init = 149,                        // opt_init
        S_brace_init = 150,                      // brace_init
        S_brace_elems = 151,                     // brace_elems
        S_brace_elem_list = 152,                 // brace_elem_list
        S_brace_elem = 153,                      // brace_elem
        S_map_pair = 154,                        // map_pair
        S_map_pairs = 155,                       // map_pairs
        S_expr_stmt = 156,                       // expr_stmt
        S_if_stmt = 157,                         // if_stmt
        S_while_stmt = 158,                      // while_stmt
        S_do_stmt = 159,                         // do_stmt
        S_for_stmt = 160,                        // for_stmt
        S_for_init = 161,                        // for_init
        S_for_cond = 162,                        // for_cond
        S_for_post = 163,                        // for_post
        S_switch_stmt = 164,                     // switch_stmt
        S_case_seq = 165,                        // case_seq
        S_case_clause = 166,                     // case_clause
        S_default_clause = 167,                  // default_clause
        S_case_body = 168,                       // case_body
        S_return_stmt = 169,                     // return_stmt
        S_goto_stmt = 170,                       // goto_stmt
        S_break_stmt = 171,                      // break_stmt
        S_continue_stmt = 172,                   // continue_stmt
        S_opt_semi = 173,                        // opt_semi
        S_type = 174,                            // type
        S_array_type = 175,                      // array_type
        S_176_6 = 176,                           // $@6
        S_map_type = 177,                        // map_type
        S_178_7 = 178,                           // $@7
        S_set_type = 179,                        // set_type
        S_180_8 = 180,                           // $@8
        S_ftype = 181,                           // ftype
        S_params = 182,                          // params
        S_param_list = 183,                      // param_list
        S_ident_like = 184,                      // ident_like
        S_struct_name = 185,                     // struct_name
        S_expr = 186,                            // expr
        S_postfix_expr = 187,                    // postfix_expr
        S_unary_expr = 188,                      // unary_expr
        S_primary = 189,                         // primary
        S_args = 190,                            // args
        S_arg_list = 191                         // arg_list
      };
    };

    /// (Internal) symbol kind.
    typedef symbol_kind::symbol_kind_type symbol_kind_type;

    /// The number of tokens.
    static const symbol_kind_type YYNTOKENS = symbol_kind::YYNTOKENS;

    /// A complete symbol.
    ///
    /// Expects its Base type to provide access to the symbol kind
    /// via kind ().
    ///
    /// Provide access to semantic value and location.
    template <typename Base>
    struct basic_symbol : Base
    {
      /// Alias to Base.
      typedef Base super_type;

      /// Default constructor.
      basic_symbol () YY_NOEXCEPT
        : value ()
        , location ()
      {}

#if 201103L <= YY_CPLUSPLUS
      /// Move constructor.
      basic_symbol (basic_symbol&& that)
        : Base (std::move (that))
        , value ()
        , location (std::move (that.location))
      {
        switch (this->kind ())
    {
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        value.move< hgl::devil::BracePair > (std::move (that.value));
        break;

      case symbol_kind::S_enum_value: // enum_value
        value.move< hgl::devil::EnumValueSpec > (std::move (that.value));
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        value.move< hgl::devil::ParamList > (std::move (that.value));
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        value.move< hgl::devil::StmtSeq > (std::move (that.value));
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        value.move< hgl::devil::TypeSpec > (std::move (that.value));
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.move< int > (std::move (that.value));
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
      case symbol_kind::S_STRUCTTYPE: // "struct type name"
      case symbol_kind::S_INTCONST: // "integer constant"
      case symbol_kind::S_BITSCONST: // "bit constant"
      case symbol_kind::S_FLOATCONST: // "float constant"
      case symbol_kind::S_DOUBLECONST: // "double constant"
      case symbol_kind::S_INT64CONST: // "int64 constant"
      case symbol_kind::S_UINT64CONST: // "uint64 constant"
      case symbol_kind::S_STRCONST: // "string constant"
      case symbol_kind::S_HEREDOC: // "heredoc string"
      case symbol_kind::S_dotted_name: // dotted_name
      case symbol_kind::S_ident_like: // ident_like
      case symbol_kind::S_struct_name: // struct_name
        value.move< std::string > (std::move (that.value));
        break;

      case symbol_kind::S_case_clause: // case_clause
        value.move< std::unique_ptr<SwitchCase> > (std::move (that.value));
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        value.move< std::unique_ptr<hgl::devil::BlockStmt> > (std::move (that.value));
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.move< std::unique_ptr<hgl::devil::Expr> > (std::move (that.value));
        break;

      case symbol_kind::S_enum_decl: // enum_decl
      case symbol_kind::S_struct_decl: // struct_decl
      case symbol_kind::S_top_stmt: // top_stmt
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_label_stmt: // label_stmt
      case symbol_kind::S_stmt_common: // stmt_common
      case symbol_kind::S_var_decl: // var_decl
      case symbol_kind::S_expr_stmt: // expr_stmt
      case symbol_kind::S_if_stmt: // if_stmt
      case symbol_kind::S_while_stmt: // while_stmt
      case symbol_kind::S_do_stmt: // do_stmt
      case symbol_kind::S_for_stmt: // for_stmt
      case symbol_kind::S_for_init: // for_init
      case symbol_kind::S_switch_stmt: // switch_stmt
      case symbol_kind::S_return_stmt: // return_stmt
      case symbol_kind::S_goto_stmt: // goto_stmt
      case symbol_kind::S_break_stmt: // break_stmt
      case symbol_kind::S_continue_stmt: // continue_stmt
        value.move< std::unique_ptr<hgl::devil::Stmt> > (std::move (that.value));
        break;

      case symbol_kind::S_case_seq: // case_seq
        value.move< std::unique_ptr<hgl::devil::SwitchData> > (std::move (that.value));
        break;

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        value.move< std::vector<hgl::devil::BracePair> > (std::move (that.value));
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        value.move< std::vector<std::unique_ptr<hgl::devil::Expr>> > (std::move (that.value));
        break;

      default:
        break;
    }

      }
#endif

      /// Copy constructor.
      basic_symbol (const basic_symbol& that);

      /// Constructors for typed symbols.
#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, location_type&& l)
        : Base (t)
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const location_type& l)
        : Base (t)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, hgl::devil::BracePair&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const hgl::devil::BracePair& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, hgl::devil::EnumValueSpec&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const hgl::devil::EnumValueSpec& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, hgl::devil::ParamList&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const hgl::devil::ParamList& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, hgl::devil::StmtSeq&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const hgl::devil::StmtSeq& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, hgl::devil::TypeSpec&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const hgl::devil::TypeSpec& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, int&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const int& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, std::string&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const std::string& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, std::unique_ptr<SwitchCase>&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const std::unique_ptr<SwitchCase>& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, std::unique_ptr<hgl::devil::BlockStmt>&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const std::unique_ptr<hgl::devil::BlockStmt>& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, std::unique_ptr<hgl::devil::Expr>&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const std::unique_ptr<hgl::devil::Expr>& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, std::unique_ptr<hgl::devil::Stmt>&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const std::unique_ptr<hgl::devil::Stmt>& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, std::unique_ptr<hgl::devil::SwitchData>&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const std::unique_ptr<hgl::devil::SwitchData>& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, std::vector<hgl::devil::BracePair>&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const std::vector<hgl::devil::BracePair>& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

#if 201103L <= YY_CPLUSPLUS
      basic_symbol (typename Base::kind_type t, std::vector<std::unique_ptr<hgl::devil::Expr>>&& v, location_type&& l)
        : Base (t)
        , value (std::move (v))
        , location (std::move (l))
      {}
#else
      basic_symbol (typename Base::kind_type t, const std::vector<std::unique_ptr<hgl::devil::Expr>>& v, const location_type& l)
        : Base (t)
        , value (v)
        , location (l)
      {}
#endif

      /// Destroy the symbol.
      ~basic_symbol ()
      {
        clear ();
      }



      /// Destroy contents, and record that is empty.
      void clear () YY_NOEXCEPT
      {
        // User destructor.
        symbol_kind_type yykind = this->kind ();
        basic_symbol<Base>& yysym = *this;
        (void) yysym;
        switch (yykind)
        {
       default:
          break;
        }

        // Value type destructor.
switch (yykind)
    {
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        value.template destroy< hgl::devil::BracePair > ();
        break;

      case symbol_kind::S_enum_value: // enum_value
        value.template destroy< hgl::devil::EnumValueSpec > ();
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        value.template destroy< hgl::devil::ParamList > ();
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        value.template destroy< hgl::devil::StmtSeq > ();
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        value.template destroy< hgl::devil::TypeSpec > ();
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.template destroy< int > ();
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
      case symbol_kind::S_STRUCTTYPE: // "struct type name"
      case symbol_kind::S_INTCONST: // "integer constant"
      case symbol_kind::S_BITSCONST: // "bit constant"
      case symbol_kind::S_FLOATCONST: // "float constant"
      case symbol_kind::S_DOUBLECONST: // "double constant"
      case symbol_kind::S_INT64CONST: // "int64 constant"
      case symbol_kind::S_UINT64CONST: // "uint64 constant"
      case symbol_kind::S_STRCONST: // "string constant"
      case symbol_kind::S_HEREDOC: // "heredoc string"
      case symbol_kind::S_dotted_name: // dotted_name
      case symbol_kind::S_ident_like: // ident_like
      case symbol_kind::S_struct_name: // struct_name
        value.template destroy< std::string > ();
        break;

      case symbol_kind::S_case_clause: // case_clause
        value.template destroy< std::unique_ptr<SwitchCase> > ();
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        value.template destroy< std::unique_ptr<hgl::devil::BlockStmt> > ();
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.template destroy< std::unique_ptr<hgl::devil::Expr> > ();
        break;

      case symbol_kind::S_enum_decl: // enum_decl
      case symbol_kind::S_struct_decl: // struct_decl
      case symbol_kind::S_top_stmt: // top_stmt
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_label_stmt: // label_stmt
      case symbol_kind::S_stmt_common: // stmt_common
      case symbol_kind::S_var_decl: // var_decl
      case symbol_kind::S_expr_stmt: // expr_stmt
      case symbol_kind::S_if_stmt: // if_stmt
      case symbol_kind::S_while_stmt: // while_stmt
      case symbol_kind::S_do_stmt: // do_stmt
      case symbol_kind::S_for_stmt: // for_stmt
      case symbol_kind::S_for_init: // for_init
      case symbol_kind::S_switch_stmt: // switch_stmt
      case symbol_kind::S_return_stmt: // return_stmt
      case symbol_kind::S_goto_stmt: // goto_stmt
      case symbol_kind::S_break_stmt: // break_stmt
      case symbol_kind::S_continue_stmt: // continue_stmt
        value.template destroy< std::unique_ptr<hgl::devil::Stmt> > ();
        break;

      case symbol_kind::S_case_seq: // case_seq
        value.template destroy< std::unique_ptr<hgl::devil::SwitchData> > ();
        break;

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        value.template destroy< std::vector<hgl::devil::BracePair> > ();
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        value.template destroy< std::vector<std::unique_ptr<hgl::devil::Expr>> > ();
        break;

      default:
        break;
    }

        Base::clear ();
      }

      /// The user-facing name of this symbol.
      std::string name () const YY_NOEXCEPT
      {
        return DevilParser::symbol_name (this->kind ());
      }

      /// Backward compatibility (Bison 3.6).
      symbol_kind_type type_get () const YY_NOEXCEPT;

      /// Whether empty.
      bool empty () const YY_NOEXCEPT;

      /// Destructive move, \a s is emptied into this.
      void move (basic_symbol& s);

      /// The semantic value.
      value_type value;

      /// The location.
      location_type location;

    private:
#if YY_CPLUSPLUS < 201103L
      /// Assignment operator.
      basic_symbol& operator= (const basic_symbol& that);
#endif
    };

    /// Type access provider for token (enum) based symbols.
    struct by_kind
    {
      /// The symbol kind as needed by the constructor.
      typedef token_kind_type kind_type;

      /// Default constructor.
      by_kind () YY_NOEXCEPT;

#if 201103L <= YY_CPLUSPLUS
      /// Move constructor.
      by_kind (by_kind&& that) YY_NOEXCEPT;
#endif

      /// Copy constructor.
      by_kind (const by_kind& that) YY_NOEXCEPT;

      /// Constructor from (external) token numbers.
      by_kind (kind_type t) YY_NOEXCEPT;



      /// Record that this symbol is empty.
      void clear () YY_NOEXCEPT;

      /// Steal the symbol kind from \a that.
      void move (by_kind& that);

      /// The (internal) type number (corresponding to \a type).
      /// \a empty when empty.
      symbol_kind_type kind () const YY_NOEXCEPT;

      /// Backward compatibility (Bison 3.6).
      symbol_kind_type type_get () const YY_NOEXCEPT;

      /// The symbol kind.
      /// \a S_YYEMPTY when empty.
      symbol_kind_type kind_;
    };

    /// Backward compatibility for a private implementation detail (Bison 3.6).
    typedef by_kind by_type;

    /// "External" symbols: returned by the scanner.
    struct symbol_type : basic_symbol<by_kind>
    {
      /// Superclass.
      typedef basic_symbol<by_kind> super_type;

      /// Empty symbol.
      symbol_type () YY_NOEXCEPT {}

      /// Constructor for valueless symbols, and symbols from each type.
#if 201103L <= YY_CPLUSPLUS
      symbol_type (int tok, location_type l)
        : super_type (token_kind_type (tok), std::move (l))
#else
      symbol_type (int tok, const location_type& l)
        : super_type (token_kind_type (tok), l)
#endif
      {
#if !defined _MSC_VER || defined __clang__
        YY_ASSERT (tok == token::YYEOF
                   || (token::YYerror <= tok && tok <= token::YYUNDEF)
                   || (token::PLUS <= tok && tok <= token::NOELSE));
#endif
      }
#if 201103L <= YY_CPLUSPLUS
      symbol_type (int tok, int v, location_type l)
        : super_type (token_kind_type (tok), std::move (v), std::move (l))
#else
      symbol_type (int tok, const int& v, const location_type& l)
        : super_type (token_kind_type (tok), v, l)
#endif
      {
#if !defined _MSC_VER || defined __clang__
        YY_ASSERT (tok == token::CHARCODE);
#endif
      }
#if 201103L <= YY_CPLUSPLUS
      symbol_type (int tok, std::string v, location_type l)
        : super_type (token_kind_type (tok), std::move (v), std::move (l))
#else
      symbol_type (int tok, const std::string& v, const location_type& l)
        : super_type (token_kind_type (tok), v, l)
#endif
      {
#if !defined _MSC_VER || defined __clang__
        YY_ASSERT ((token::IDENT <= tok && tok <= token::HEREDOC));
#endif
      }
    };

    /// Build a parser object.
    DevilParser (void *yyscanner_yyarg, hgl::devil::DevilParseDriver *drv_yyarg);
    virtual ~DevilParser ();

#if 201103L <= YY_CPLUSPLUS
    /// Non copyable.
    DevilParser (const DevilParser&) = delete;
    /// Non copyable.
    DevilParser& operator= (const DevilParser&) = delete;
#endif

    /// Parse.  An alias for parse ().
    /// \returns  0 iff parsing succeeded.
    int operator() ();

    /// Parse.
    /// \returns  0 iff parsing succeeded.
    virtual int parse ();

#if YYDEBUG
    /// The current debugging stream.
    std::ostream& debug_stream () const YY_ATTRIBUTE_PURE;
    /// Set the current debugging stream.
    void set_debug_stream (std::ostream &);

    /// Type for debugging levels.
    typedef int debug_level_type;
    /// The current debugging level.
    debug_level_type debug_level () const YY_ATTRIBUTE_PURE;
    /// Set the current debugging level.
    void set_debug_level (debug_level_type l);
#endif

    /// Report a syntax error.
    /// \param loc    where the syntax error is found.
    /// \param msg    a description of the syntax error.
    virtual void error (const location_type& loc, const std::string& msg);

    /// Report a syntax error.
    void error (const syntax_error& err);

    /// The user-facing name of the symbol whose (internal) number is
    /// YYSYMBOL.  No bounds checking.
    static std::string symbol_name (symbol_kind_type yysymbol);

    // Implementation of make_symbol for each token kind.
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_YYEOF (location_type l)
      {
        return symbol_type (token::YYEOF, std::move (l));
      }
#else
      static
      symbol_type
      make_YYEOF (const location_type& l)
      {
        return symbol_type (token::YYEOF, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_YYerror (location_type l)
      {
        return symbol_type (token::YYerror, std::move (l));
      }
#else
      static
      symbol_type
      make_YYerror (const location_type& l)
      {
        return symbol_type (token::YYerror, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_YYUNDEF (location_type l)
      {
        return symbol_type (token::YYUNDEF, std::move (l));
      }
#else
      static
      symbol_type
      make_YYUNDEF (const location_type& l)
      {
        return symbol_type (token::YYUNDEF, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_IDENT (std::string v, location_type l)
      {
        return symbol_type (token::IDENT, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_IDENT (const std::string& v, const location_type& l)
      {
        return symbol_type (token::IDENT, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_ENUMTYPE (std::string v, location_type l)
      {
        return symbol_type (token::ENUMTYPE, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_ENUMTYPE (const std::string& v, const location_type& l)
      {
        return symbol_type (token::ENUMTYPE, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_STRUCTTYPE (std::string v, location_type l)
      {
        return symbol_type (token::STRUCTTYPE, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_STRUCTTYPE (const std::string& v, const location_type& l)
      {
        return symbol_type (token::STRUCTTYPE, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_INTCONST (std::string v, location_type l)
      {
        return symbol_type (token::INTCONST, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_INTCONST (const std::string& v, const location_type& l)
      {
        return symbol_type (token::INTCONST, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_BITSCONST (std::string v, location_type l)
      {
        return symbol_type (token::BITSCONST, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_BITSCONST (const std::string& v, const location_type& l)
      {
        return symbol_type (token::BITSCONST, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_FLOATCONST (std::string v, location_type l)
      {
        return symbol_type (token::FLOATCONST, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_FLOATCONST (const std::string& v, const location_type& l)
      {
        return symbol_type (token::FLOATCONST, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_DOUBLECONST (std::string v, location_type l)
      {
        return symbol_type (token::DOUBLECONST, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_DOUBLECONST (const std::string& v, const location_type& l)
      {
        return symbol_type (token::DOUBLECONST, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_INT64CONST (std::string v, location_type l)
      {
        return symbol_type (token::INT64CONST, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_INT64CONST (const std::string& v, const location_type& l)
      {
        return symbol_type (token::INT64CONST, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_UINT64CONST (std::string v, location_type l)
      {
        return symbol_type (token::UINT64CONST, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_UINT64CONST (const std::string& v, const location_type& l)
      {
        return symbol_type (token::UINT64CONST, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_STRCONST (std::string v, location_type l)
      {
        return symbol_type (token::STRCONST, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_STRCONST (const std::string& v, const location_type& l)
      {
        return symbol_type (token::STRCONST, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_HEREDOC (std::string v, location_type l)
      {
        return symbol_type (token::HEREDOC, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_HEREDOC (const std::string& v, const location_type& l)
      {
        return symbol_type (token::HEREDOC, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_CHARCODE (int v, location_type l)
      {
        return symbol_type (token::CHARCODE, std::move (v), std::move (l));
      }
#else
      static
      symbol_type
      make_CHARCODE (const int& v, const location_type& l)
      {
        return symbol_type (token::CHARCODE, v, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_PLUS (location_type l)
      {
        return symbol_type (token::PLUS, std::move (l));
      }
#else
      static
      symbol_type
      make_PLUS (const location_type& l)
      {
        return symbol_type (token::PLUS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_MINUS (location_type l)
      {
        return symbol_type (token::MINUS, std::move (l));
      }
#else
      static
      symbol_type
      make_MINUS (const location_type& l)
      {
        return symbol_type (token::MINUS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_STAR (location_type l)
      {
        return symbol_type (token::STAR, std::move (l));
      }
#else
      static
      symbol_type
      make_STAR (const location_type& l)
      {
        return symbol_type (token::STAR, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SLASH (location_type l)
      {
        return symbol_type (token::SLASH, std::move (l));
      }
#else
      static
      symbol_type
      make_SLASH (const location_type& l)
      {
        return symbol_type (token::SLASH, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_PERCENT (location_type l)
      {
        return symbol_type (token::PERCENT, std::move (l));
      }
#else
      static
      symbol_type
      make_PERCENT (const location_type& l)
      {
        return symbol_type (token::PERCENT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_ASSIGN (location_type l)
      {
        return symbol_type (token::ASSIGN, std::move (l));
      }
#else
      static
      symbol_type
      make_ASSIGN (const location_type& l)
      {
        return symbol_type (token::ASSIGN, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_DOT (location_type l)
      {
        return symbol_type (token::DOT, std::move (l));
      }
#else
      static
      symbol_type
      make_DOT (const location_type& l)
      {
        return symbol_type (token::DOT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_EQ (location_type l)
      {
        return symbol_type (token::EQ, std::move (l));
      }
#else
      static
      symbol_type
      make_EQ (const location_type& l)
      {
        return symbol_type (token::EQ, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_NE (location_type l)
      {
        return symbol_type (token::NE, std::move (l));
      }
#else
      static
      symbol_type
      make_NE (const location_type& l)
      {
        return symbol_type (token::NE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_LT (location_type l)
      {
        return symbol_type (token::LT, std::move (l));
      }
#else
      static
      symbol_type
      make_LT (const location_type& l)
      {
        return symbol_type (token::LT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_GT (location_type l)
      {
        return symbol_type (token::GT, std::move (l));
      }
#else
      static
      symbol_type
      make_GT (const location_type& l)
      {
        return symbol_type (token::GT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_LE (location_type l)
      {
        return symbol_type (token::LE, std::move (l));
      }
#else
      static
      symbol_type
      make_LE (const location_type& l)
      {
        return symbol_type (token::LE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_GE (location_type l)
      {
        return symbol_type (token::GE, std::move (l));
      }
#else
      static
      symbol_type
      make_GE (const location_type& l)
      {
        return symbol_type (token::GE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SHL (location_type l)
      {
        return symbol_type (token::SHL, std::move (l));
      }
#else
      static
      symbol_type
      make_SHL (const location_type& l)
      {
        return symbol_type (token::SHL, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SHR (location_type l)
      {
        return symbol_type (token::SHR, std::move (l));
      }
#else
      static
      symbol_type
      make_SHR (const location_type& l)
      {
        return symbol_type (token::SHR, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SHRA (location_type l)
      {
        return symbol_type (token::SHRA, std::move (l));
      }
#else
      static
      symbol_type
      make_SHRA (const location_type& l)
      {
        return symbol_type (token::SHRA, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_AMP (location_type l)
      {
        return symbol_type (token::AMP, std::move (l));
      }
#else
      static
      symbol_type
      make_AMP (const location_type& l)
      {
        return symbol_type (token::AMP, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_BITOR (location_type l)
      {
        return symbol_type (token::BITOR, std::move (l));
      }
#else
      static
      symbol_type
      make_BITOR (const location_type& l)
      {
        return symbol_type (token::BITOR, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_BITXOR (location_type l)
      {
        return symbol_type (token::BITXOR, std::move (l));
      }
#else
      static
      symbol_type
      make_BITXOR (const location_type& l)
      {
        return symbol_type (token::BITXOR, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_TILDE (location_type l)
      {
        return symbol_type (token::TILDE, std::move (l));
      }
#else
      static
      symbol_type
      make_TILDE (const location_type& l)
      {
        return symbol_type (token::TILDE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_LOGAND (location_type l)
      {
        return symbol_type (token::LOGAND, std::move (l));
      }
#else
      static
      symbol_type
      make_LOGAND (const location_type& l)
      {
        return symbol_type (token::LOGAND, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_LOGOR (location_type l)
      {
        return symbol_type (token::LOGOR, std::move (l));
      }
#else
      static
      symbol_type
      make_LOGOR (const location_type& l)
      {
        return symbol_type (token::LOGOR, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_LOGXOR (location_type l)
      {
        return symbol_type (token::LOGXOR, std::move (l));
      }
#else
      static
      symbol_type
      make_LOGXOR (const location_type& l)
      {
        return symbol_type (token::LOGXOR, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_NOT (location_type l)
      {
        return symbol_type (token::NOT, std::move (l));
      }
#else
      static
      symbol_type
      make_NOT (const location_type& l)
      {
        return symbol_type (token::NOT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_INC (location_type l)
      {
        return symbol_type (token::INC, std::move (l));
      }
#else
      static
      symbol_type
      make_INC (const location_type& l)
      {
        return symbol_type (token::INC, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_DEC (location_type l)
      {
        return symbol_type (token::DEC, std::move (l));
      }
#else
      static
      symbol_type
      make_DEC (const location_type& l)
      {
        return symbol_type (token::DEC, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_QMARK (location_type l)
      {
        return symbol_type (token::QMARK, std::move (l));
      }
#else
      static
      symbol_type
      make_QMARK (const location_type& l)
      {
        return symbol_type (token::QMARK, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_HANDLE (location_type l)
      {
        return symbol_type (token::HANDLE, std::move (l));
      }
#else
      static
      symbol_type
      make_HANDLE (const location_type& l)
      {
        return symbol_type (token::HANDLE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_COLON (location_type l)
      {
        return symbol_type (token::COLON, std::move (l));
      }
#else
      static
      symbol_type
      make_COLON (const location_type& l)
      {
        return symbol_type (token::COLON, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SEMI (location_type l)
      {
        return symbol_type (token::SEMI, std::move (l));
      }
#else
      static
      symbol_type
      make_SEMI (const location_type& l)
      {
        return symbol_type (token::SEMI, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_COMMA (location_type l)
      {
        return symbol_type (token::COMMA, std::move (l));
      }
#else
      static
      symbol_type
      make_COMMA (const location_type& l)
      {
        return symbol_type (token::COMMA, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SCOPE (location_type l)
      {
        return symbol_type (token::SCOPE, std::move (l));
      }
#else
      static
      symbol_type
      make_SCOPE (const location_type& l)
      {
        return symbol_type (token::SCOPE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_LBRACE (location_type l)
      {
        return symbol_type (token::LBRACE, std::move (l));
      }
#else
      static
      symbol_type
      make_LBRACE (const location_type& l)
      {
        return symbol_type (token::LBRACE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_RBRACE (location_type l)
      {
        return symbol_type (token::RBRACE, std::move (l));
      }
#else
      static
      symbol_type
      make_RBRACE (const location_type& l)
      {
        return symbol_type (token::RBRACE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_LPAREN (location_type l)
      {
        return symbol_type (token::LPAREN, std::move (l));
      }
#else
      static
      symbol_type
      make_LPAREN (const location_type& l)
      {
        return symbol_type (token::LPAREN, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_RPAREN (location_type l)
      {
        return symbol_type (token::RPAREN, std::move (l));
      }
#else
      static
      symbol_type
      make_RPAREN (const location_type& l)
      {
        return symbol_type (token::RPAREN, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_LBRACK (location_type l)
      {
        return symbol_type (token::LBRACK, std::move (l));
      }
#else
      static
      symbol_type
      make_LBRACK (const location_type& l)
      {
        return symbol_type (token::LBRACK, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_RBRACK (location_type l)
      {
        return symbol_type (token::RBRACK, std::move (l));
      }
#else
      static
      symbol_type
      make_RBRACK (const location_type& l)
      {
        return symbol_type (token::RBRACK, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_ADDASS (location_type l)
      {
        return symbol_type (token::ADDASS, std::move (l));
      }
#else
      static
      symbol_type
      make_ADDASS (const location_type& l)
      {
        return symbol_type (token::ADDASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SUBASS (location_type l)
      {
        return symbol_type (token::SUBASS, std::move (l));
      }
#else
      static
      symbol_type
      make_SUBASS (const location_type& l)
      {
        return symbol_type (token::SUBASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_MULASS (location_type l)
      {
        return symbol_type (token::MULASS, std::move (l));
      }
#else
      static
      symbol_type
      make_MULASS (const location_type& l)
      {
        return symbol_type (token::MULASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_DIVASS (location_type l)
      {
        return symbol_type (token::DIVASS, std::move (l));
      }
#else
      static
      symbol_type
      make_DIVASS (const location_type& l)
      {
        return symbol_type (token::DIVASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_MODASS (location_type l)
      {
        return symbol_type (token::MODASS, std::move (l));
      }
#else
      static
      symbol_type
      make_MODASS (const location_type& l)
      {
        return symbol_type (token::MODASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_ORASS (location_type l)
      {
        return symbol_type (token::ORASS, std::move (l));
      }
#else
      static
      symbol_type
      make_ORASS (const location_type& l)
      {
        return symbol_type (token::ORASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_ANDASS (location_type l)
      {
        return symbol_type (token::ANDASS, std::move (l));
      }
#else
      static
      symbol_type
      make_ANDASS (const location_type& l)
      {
        return symbol_type (token::ANDASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_XORASS (location_type l)
      {
        return symbol_type (token::XORASS, std::move (l));
      }
#else
      static
      symbol_type
      make_XORASS (const location_type& l)
      {
        return symbol_type (token::XORASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SHLASS (location_type l)
      {
        return symbol_type (token::SHLASS, std::move (l));
      }
#else
      static
      symbol_type
      make_SHLASS (const location_type& l)
      {
        return symbol_type (token::SHLASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SHRASS (location_type l)
      {
        return symbol_type (token::SHRASS, std::move (l));
      }
#else
      static
      symbol_type
      make_SHRASS (const location_type& l)
      {
        return symbol_type (token::SHRASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SHRAASS (location_type l)
      {
        return symbol_type (token::SHRAASS, std::move (l));
      }
#else
      static
      symbol_type
      make_SHRAASS (const location_type& l)
      {
        return symbol_type (token::SHRAASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_CAST (location_type l)
      {
        return symbol_type (token::CAST, std::move (l));
      }
#else
      static
      symbol_type
      make_CAST (const location_type& l)
      {
        return symbol_type (token::CAST, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_IF (location_type l)
      {
        return symbol_type (token::IF, std::move (l));
      }
#else
      static
      symbol_type
      make_IF (const location_type& l)
      {
        return symbol_type (token::IF, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_ELSE (location_type l)
      {
        return symbol_type (token::ELSE, std::move (l));
      }
#else
      static
      symbol_type
      make_ELSE (const location_type& l)
      {
        return symbol_type (token::ELSE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_WHILE (location_type l)
      {
        return symbol_type (token::WHILE, std::move (l));
      }
#else
      static
      symbol_type
      make_WHILE (const location_type& l)
      {
        return symbol_type (token::WHILE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_DO (location_type l)
      {
        return symbol_type (token::DO, std::move (l));
      }
#else
      static
      symbol_type
      make_DO (const location_type& l)
      {
        return symbol_type (token::DO, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_FOR (location_type l)
      {
        return symbol_type (token::FOR, std::move (l));
      }
#else
      static
      symbol_type
      make_FOR (const location_type& l)
      {
        return symbol_type (token::FOR, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_SWITCH (location_type l)
      {
        return symbol_type (token::SWITCH, std::move (l));
      }
#else
      static
      symbol_type
      make_SWITCH (const location_type& l)
      {
        return symbol_type (token::SWITCH, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_CASE (location_type l)
      {
        return symbol_type (token::CASE, std::move (l));
      }
#else
      static
      symbol_type
      make_CASE (const location_type& l)
      {
        return symbol_type (token::CASE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_DEFAULT (location_type l)
      {
        return symbol_type (token::DEFAULT, std::move (l));
      }
#else
      static
      symbol_type
      make_DEFAULT (const location_type& l)
      {
        return symbol_type (token::DEFAULT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_ENUM (location_type l)
      {
        return symbol_type (token::ENUM, std::move (l));
      }
#else
      static
      symbol_type
      make_ENUM (const location_type& l)
      {
        return symbol_type (token::ENUM, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_STRUCT (location_type l)
      {
        return symbol_type (token::KW_STRUCT, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_STRUCT (const location_type& l)
      {
        return symbol_type (token::KW_STRUCT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_RETURN (location_type l)
      {
        return symbol_type (token::RETURN, std::move (l));
      }
#else
      static
      symbol_type
      make_RETURN (const location_type& l)
      {
        return symbol_type (token::RETURN, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_GOTO (location_type l)
      {
        return symbol_type (token::GOTO, std::move (l));
      }
#else
      static
      symbol_type
      make_GOTO (const location_type& l)
      {
        return symbol_type (token::GOTO, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_BREAK (location_type l)
      {
        return symbol_type (token::BREAK, std::move (l));
      }
#else
      static
      symbol_type
      make_BREAK (const location_type& l)
      {
        return symbol_type (token::BREAK, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_CONTINUE (location_type l)
      {
        return symbol_type (token::CONTINUE, std::move (l));
      }
#else
      static
      symbol_type
      make_CONTINUE (const location_type& l)
      {
        return symbol_type (token::CONTINUE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_TRUE (location_type l)
      {
        return symbol_type (token::KW_TRUE, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_TRUE (const location_type& l)
      {
        return symbol_type (token::KW_TRUE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_FALSE (location_type l)
      {
        return symbol_type (token::KW_FALSE, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_FALSE (const location_type& l)
      {
        return symbol_type (token::KW_FALSE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_FUNC (location_type l)
      {
        return symbol_type (token::FUNC, std::move (l));
      }
#else
      static
      symbol_type
      make_FUNC (const location_type& l)
      {
        return symbol_type (token::FUNC, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_BOOL (location_type l)
      {
        return symbol_type (token::KW_BOOL, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_BOOL (const location_type& l)
      {
        return symbol_type (token::KW_BOOL, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_STRING (location_type l)
      {
        return symbol_type (token::KW_STRING, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_STRING (const location_type& l)
      {
        return symbol_type (token::KW_STRING, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_INT (location_type l)
      {
        return symbol_type (token::KW_INT, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_INT (const location_type& l)
      {
        return symbol_type (token::KW_INT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_UINT (location_type l)
      {
        return symbol_type (token::KW_UINT, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_UINT (const location_type& l)
      {
        return symbol_type (token::KW_UINT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_INT8 (location_type l)
      {
        return symbol_type (token::KW_INT8, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_INT8 (const location_type& l)
      {
        return symbol_type (token::KW_INT8, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_UINT8 (location_type l)
      {
        return symbol_type (token::KW_UINT8, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_UINT8 (const location_type& l)
      {
        return symbol_type (token::KW_UINT8, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_INT16 (location_type l)
      {
        return symbol_type (token::KW_INT16, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_INT16 (const location_type& l)
      {
        return symbol_type (token::KW_INT16, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_UINT16 (location_type l)
      {
        return symbol_type (token::KW_UINT16, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_UINT16 (const location_type& l)
      {
        return symbol_type (token::KW_UINT16, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_FLOAT (location_type l)
      {
        return symbol_type (token::KW_FLOAT, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_FLOAT (const location_type& l)
      {
        return symbol_type (token::KW_FLOAT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_VOID (location_type l)
      {
        return symbol_type (token::KW_VOID, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_VOID (const location_type& l)
      {
        return symbol_type (token::KW_VOID, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_DOUBLE (location_type l)
      {
        return symbol_type (token::KW_DOUBLE, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_DOUBLE (const location_type& l)
      {
        return symbol_type (token::KW_DOUBLE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_INT64 (location_type l)
      {
        return symbol_type (token::KW_INT64, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_INT64 (const location_type& l)
      {
        return symbol_type (token::KW_INT64, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_UINT64 (location_type l)
      {
        return symbol_type (token::KW_UINT64, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_UINT64 (const location_type& l)
      {
        return symbol_type (token::KW_UINT64, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_ARRAY (location_type l)
      {
        return symbol_type (token::KW_ARRAY, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_ARRAY (const location_type& l)
      {
        return symbol_type (token::KW_ARRAY, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_MAP (location_type l)
      {
        return symbol_type (token::KW_MAP, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_MAP (const location_type& l)
      {
        return symbol_type (token::KW_MAP, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_SET (location_type l)
      {
        return symbol_type (token::KW_SET, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_SET (const location_type& l)
      {
        return symbol_type (token::KW_SET, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_PACKAGE (location_type l)
      {
        return symbol_type (token::KW_PACKAGE, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_PACKAGE (const location_type& l)
      {
        return symbol_type (token::KW_PACKAGE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_IMPORT (location_type l)
      {
        return symbol_type (token::KW_IMPORT, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_IMPORT (const location_type& l)
      {
        return symbol_type (token::KW_IMPORT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_PUBLIC (location_type l)
      {
        return symbol_type (token::KW_PUBLIC, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_PUBLIC (const location_type& l)
      {
        return symbol_type (token::KW_PUBLIC, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_NATIVE (location_type l)
      {
        return symbol_type (token::KW_NATIVE, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_NATIVE (const location_type& l)
      {
        return symbol_type (token::KW_NATIVE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_CONST (location_type l)
      {
        return symbol_type (token::KW_CONST, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_CONST (const location_type& l)
      {
        return symbol_type (token::KW_CONST, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_CLASS (location_type l)
      {
        return symbol_type (token::KW_CLASS, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_CLASS (const location_type& l)
      {
        return symbol_type (token::KW_CLASS, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_INTERFACE (location_type l)
      {
        return symbol_type (token::KW_INTERFACE, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_INTERFACE (const location_type& l)
      {
        return symbol_type (token::KW_INTERFACE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_PRIVATE (location_type l)
      {
        return symbol_type (token::KW_PRIVATE, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_PRIVATE (const location_type& l)
      {
        return symbol_type (token::KW_PRIVATE, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_IN (location_type l)
      {
        return symbol_type (token::KW_IN, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_IN (const location_type& l)
      {
        return symbol_type (token::KW_IN, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_INOUT (location_type l)
      {
        return symbol_type (token::KW_INOUT, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_INOUT (const location_type& l)
      {
        return symbol_type (token::KW_INOUT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_OUT (location_type l)
      {
        return symbol_type (token::KW_OUT, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_OUT (const location_type& l)
      {
        return symbol_type (token::KW_OUT, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_KW_NULL (location_type l)
      {
        return symbol_type (token::KW_NULL, std::move (l));
      }
#else
      static
      symbol_type
      make_KW_NULL (const location_type& l)
      {
        return symbol_type (token::KW_NULL, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_NEG (location_type l)
      {
        return symbol_type (token::NEG, std::move (l));
      }
#else
      static
      symbol_type
      make_NEG (const location_type& l)
      {
        return symbol_type (token::NEG, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_CASTP (location_type l)
      {
        return symbol_type (token::CASTP, std::move (l));
      }
#else
      static
      symbol_type
      make_CASTP (const location_type& l)
      {
        return symbol_type (token::CASTP, l);
      }
#endif
#if 201103L <= YY_CPLUSPLUS
      static
      symbol_type
      make_NOELSE (location_type l)
      {
        return symbol_type (token::NOELSE, std::move (l));
      }
#else
      static
      symbol_type
      make_NOELSE (const location_type& l)
      {
        return symbol_type (token::NOELSE, l);
      }
#endif


    class context
    {
    public:
      context (const DevilParser& yyparser, const symbol_type& yyla);
      const symbol_type& lookahead () const YY_NOEXCEPT { return yyla_; }
      symbol_kind_type token () const YY_NOEXCEPT { return yyla_.kind (); }
      const location_type& location () const YY_NOEXCEPT { return yyla_.location; }

      /// Put in YYARG at most YYARGN of the expected tokens, and return the
      /// number of tokens stored in YYARG.  If YYARG is null, return the
      /// number of expected tokens (guaranteed to be less than YYNTOKENS).
      int expected_tokens (symbol_kind_type yyarg[], int yyargn) const;

    private:
      const DevilParser& yyparser_;
      const symbol_type& yyla_;
    };

  private:
#if YY_CPLUSPLUS < 201103L
    /// Non copyable.
    DevilParser (const DevilParser&);
    /// Non copyable.
    DevilParser& operator= (const DevilParser&);
#endif


    /// Stored state numbers (used for stacks).
    typedef short state_type;

    /// The arguments of the error message.
    int yy_syntax_error_arguments_ (const context& yyctx,
                                    symbol_kind_type yyarg[], int yyargn) const;

    /// Generate an error message.
    /// \param yyctx     the context in which the error occurred.
    virtual std::string yysyntax_error_ (const context& yyctx) const;
    /// Compute post-reduction state.
    /// \param yystate   the current state
    /// \param yysym     the nonterminal to push on the stack
    static state_type yy_lr_goto_state_ (state_type yystate, int yysym);

    /// Whether the given \c yypact_ value indicates a defaulted state.
    /// \param yyvalue   the value to check
    static bool yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT;

    /// Whether the given \c yytable_ value indicates a syntax error.
    /// \param yyvalue   the value to check
    static bool yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT;

    static const short yypact_ninf_;
    static const signed char yytable_ninf_;

    /// Convert a scanner token kind \a t to a symbol kind.
    /// In theory \a t should be a token_kind_type, but character literals
    /// are valid, yet not members of the token_kind_type enum.
    static symbol_kind_type yytranslate_ (int t) YY_NOEXCEPT;

    /// Convert the symbol name \a n to a form suitable for a diagnostic.
    static std::string yytnamerr_ (const char *yystr);

    /// For a symbol, its name in clear.
    static const char* const yytname_[];


    // Tables.
    // YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
    // STATE-NUM.
    static const short yypact_[];

    // YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
    // Performed when YYTABLE does not specify something else to do.  Zero
    // means the default is an error.
    static const unsigned char yydefact_[];

    // YYPGOTO[NTERM-NUM].
    static const short yypgoto_[];

    // YYDEFGOTO[NTERM-NUM].
    static const short yydefgoto_[];

    // YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
    // positive, shift that token.  If negative, reduce the rule whose
    // number is the opposite.  If YYTABLE_NINF, syntax error.
    static const short yytable_[];

    static const short yycheck_[];

    // YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
    // state STATE-NUM.
    static const unsigned char yystos_[];

    // YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.
    static const unsigned char yyr1_[];

    // YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.
    static const signed char yyr2_[];


#if YYDEBUG
    // YYRLINE[YYN] -- Source line where rule number YYN was defined.
    static const short yyrline_[];
    /// Report on the debug stream that the rule \a r is going to be reduced.
    virtual void yy_reduce_print_ (int r) const;
    /// Print the state stack on the debug stream.
    virtual void yy_stack_print_ () const;

    /// Debugging level.
    int yydebug_;
    /// Debug stream.
    std::ostream* yycdebug_;

    /// \brief Display a symbol kind, value and location.
    /// \param yyo    The output stream.
    /// \param yysym  The symbol.
    template <typename Base>
    void yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const;
#endif

    /// \brief Reclaim the memory associated to a symbol.
    /// \param yymsg     Why this token is reclaimed.
    ///                  If null, print nothing.
    /// \param yysym     The symbol.
    template <typename Base>
    void yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const;

  private:
    /// Type access provider for state based symbols.
    struct by_state
    {
      /// Default constructor.
      by_state () YY_NOEXCEPT;

      /// The symbol kind as needed by the constructor.
      typedef state_type kind_type;

      /// Constructor.
      by_state (kind_type s) YY_NOEXCEPT;

      /// Copy constructor.
      by_state (const by_state& that) YY_NOEXCEPT;

      /// Record that this symbol is empty.
      void clear () YY_NOEXCEPT;

      /// Steal the symbol kind from \a that.
      void move (by_state& that);

      /// The symbol kind (corresponding to \a state).
      /// \a symbol_kind::S_YYEMPTY when empty.
      symbol_kind_type kind () const YY_NOEXCEPT;

      /// The state number used to denote an empty symbol.
      /// We use the initial state, as it does not have a value.
      enum { empty_state = 0 };

      /// The state.
      /// \a empty when empty.
      state_type state;
    };

    /// "Internal" symbol: element of the stack.
    struct stack_symbol_type : basic_symbol<by_state>
    {
      /// Superclass.
      typedef basic_symbol<by_state> super_type;
      /// Construct an empty symbol.
      stack_symbol_type ();
      /// Move or copy construction.
      stack_symbol_type (YY_RVREF (stack_symbol_type) that);
      /// Steal the contents from \a sym to build this.
      stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) sym);
#if YY_CPLUSPLUS < 201103L
      /// Assignment, needed by push_back by some old implementations.
      /// Moves the contents of that.
      stack_symbol_type& operator= (stack_symbol_type& that);

      /// Assignment, needed by push_back by other implementations.
      /// Needed by some other old implementations.
      stack_symbol_type& operator= (const stack_symbol_type& that);
#endif
    };

    /// A stack with random access from its top.
    template <typename T, typename S = std::vector<T> >
    class stack
    {
    public:
      // Hide our reversed order.
      typedef typename S::iterator iterator;
      typedef typename S::const_iterator const_iterator;
      typedef typename S::size_type size_type;
      typedef typename std::ptrdiff_t index_type;

      stack (size_type n = 200) YY_NOEXCEPT
        : seq_ (n)
      {}

#if 201103L <= YY_CPLUSPLUS
      /// Non copyable.
      stack (const stack&) = delete;
      /// Non copyable.
      stack& operator= (const stack&) = delete;
#endif

      /// Random access.
      ///
      /// Index 0 returns the topmost element.
      const T&
      operator[] (index_type i) const
      {
        return seq_[size_type (size () - 1 - i)];
      }

      /// Random access.
      ///
      /// Index 0 returns the topmost element.
      T&
      operator[] (index_type i)
      {
        return seq_[size_type (size () - 1 - i)];
      }

      /// Steal the contents of \a t.
      ///
      /// Close to move-semantics.
      void
      push (YY_MOVE_REF (T) t)
      {
        seq_.push_back (T ());
        operator[] (0).move (t);
      }

      /// Pop elements from the stack.
      void
      pop (std::ptrdiff_t n = 1) YY_NOEXCEPT
      {
        for (; 0 < n; --n)
          seq_.pop_back ();
      }

      /// Pop all elements from the stack.
      void
      clear () YY_NOEXCEPT
      {
        seq_.clear ();
      }

      /// Number of elements on the stack.
      index_type
      size () const YY_NOEXCEPT
      {
        return index_type (seq_.size ());
      }

      /// Iterator on top of the stack (going downwards).
      const_iterator
      begin () const YY_NOEXCEPT
      {
        return seq_.begin ();
      }

      /// Bottom of the stack.
      const_iterator
      end () const YY_NOEXCEPT
      {
        return seq_.end ();
      }

      /// Present a slice of the top of a stack.
      class slice
      {
      public:
        slice (const stack& stack, index_type range) YY_NOEXCEPT
          : stack_ (stack)
          , range_ (range)
        {}

        const T&
        operator[] (index_type i) const
        {
          return stack_[range_ - i];
        }

      private:
        const stack& stack_;
        index_type range_;
      };

    private:
#if YY_CPLUSPLUS < 201103L
      /// Non copyable.
      stack (const stack&);
      /// Non copyable.
      stack& operator= (const stack&);
#endif
      /// The wrapped container.
      S seq_;
    };


    /// Stack type.
    typedef stack<stack_symbol_type> stack_type;

    /// The stack.
    stack_type yystack_;

    /// Push a new state on the stack.
    /// \param m    a debug message to display
    ///             if null, no trace is output.
    /// \param sym  the symbol
    /// \warning the contents of \a s.value is stolen.
    void yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym);

    /// Push a new look ahead token on the state on the stack.
    /// \param m    a debug message to display
    ///             if null, no trace is output.
    /// \param s    the state
    /// \param sym  the symbol (for its value and location).
    /// \warning the contents of \a sym.value is stolen.
    void yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym);

    /// Pop \a n symbols from the stack.
    void yypop_ (int n = 1) YY_NOEXCEPT;

    /// Constants.
    enum
    {
      yylast_ = 1508,     ///< Last index in yytable_.
      yynnts_ = 79,  ///< Number of nonterminal symbols.
      yyfinal_ = 8 ///< Termination state number.
    };


    // User arguments.
    void *yyscanner;
    hgl::devil::DevilParseDriver *drv;

  };

  inline
  DevilParser::symbol_kind_type
  DevilParser::yytranslate_ (int t) YY_NOEXCEPT
  {
    // YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to
    // TOKEN-NUM as returned by yylex.
    static
    const signed char
    translate_table[] =
    {
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112
    };
    // Last valid token kind.
    const int code_max = 367;

    if (t <= 0)
      return symbol_kind::S_YYEOF;
    else if (t <= code_max)
      return static_cast <symbol_kind_type> (translate_table[t]);
    else
      return symbol_kind::S_YYUNDEF;
  }

  // basic_symbol.
  template <typename Base>
  DevilParser::basic_symbol<Base>::basic_symbol (const basic_symbol& that)
    : Base (that)
    , value ()
    , location (that.location)
  {
    switch (this->kind ())
    {
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        value.copy< hgl::devil::BracePair > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_enum_value: // enum_value
        value.copy< hgl::devil::EnumValueSpec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        value.copy< hgl::devil::ParamList > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        value.copy< hgl::devil::StmtSeq > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        value.copy< hgl::devil::TypeSpec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.copy< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
      case symbol_kind::S_STRUCTTYPE: // "struct type name"
      case symbol_kind::S_INTCONST: // "integer constant"
      case symbol_kind::S_BITSCONST: // "bit constant"
      case symbol_kind::S_FLOATCONST: // "float constant"
      case symbol_kind::S_DOUBLECONST: // "double constant"
      case symbol_kind::S_INT64CONST: // "int64 constant"
      case symbol_kind::S_UINT64CONST: // "uint64 constant"
      case symbol_kind::S_STRCONST: // "string constant"
      case symbol_kind::S_HEREDOC: // "heredoc string"
      case symbol_kind::S_dotted_name: // dotted_name
      case symbol_kind::S_ident_like: // ident_like
      case symbol_kind::S_struct_name: // struct_name
        value.copy< std::string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_case_clause: // case_clause
        value.copy< std::unique_ptr<SwitchCase> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        value.copy< std::unique_ptr<hgl::devil::BlockStmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.copy< std::unique_ptr<hgl::devil::Expr> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_enum_decl: // enum_decl
      case symbol_kind::S_struct_decl: // struct_decl
      case symbol_kind::S_top_stmt: // top_stmt
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_label_stmt: // label_stmt
      case symbol_kind::S_stmt_common: // stmt_common
      case symbol_kind::S_var_decl: // var_decl
      case symbol_kind::S_expr_stmt: // expr_stmt
      case symbol_kind::S_if_stmt: // if_stmt
      case symbol_kind::S_while_stmt: // while_stmt
      case symbol_kind::S_do_stmt: // do_stmt
      case symbol_kind::S_for_stmt: // for_stmt
      case symbol_kind::S_for_init: // for_init
      case symbol_kind::S_switch_stmt: // switch_stmt
      case symbol_kind::S_return_stmt: // return_stmt
      case symbol_kind::S_goto_stmt: // goto_stmt
      case symbol_kind::S_break_stmt: // break_stmt
      case symbol_kind::S_continue_stmt: // continue_stmt
        value.copy< std::unique_ptr<hgl::devil::Stmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_case_seq: // case_seq
        value.copy< std::unique_ptr<hgl::devil::SwitchData> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        value.copy< std::vector<hgl::devil::BracePair> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        value.copy< std::vector<std::unique_ptr<hgl::devil::Expr>> > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

  }




  template <typename Base>
  DevilParser::symbol_kind_type
  DevilParser::basic_symbol<Base>::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }


  template <typename Base>
  bool
  DevilParser::basic_symbol<Base>::empty () const YY_NOEXCEPT
  {
    return this->kind () == symbol_kind::S_YYEMPTY;
  }

  template <typename Base>
  void
  DevilParser::basic_symbol<Base>::move (basic_symbol& s)
  {
    super_type::move (s);
    switch (this->kind ())
    {
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        value.move< hgl::devil::BracePair > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_enum_value: // enum_value
        value.move< hgl::devil::EnumValueSpec > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        value.move< hgl::devil::ParamList > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        value.move< hgl::devil::StmtSeq > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        value.move< hgl::devil::TypeSpec > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.move< int > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
      case symbol_kind::S_STRUCTTYPE: // "struct type name"
      case symbol_kind::S_INTCONST: // "integer constant"
      case symbol_kind::S_BITSCONST: // "bit constant"
      case symbol_kind::S_FLOATCONST: // "float constant"
      case symbol_kind::S_DOUBLECONST: // "double constant"
      case symbol_kind::S_INT64CONST: // "int64 constant"
      case symbol_kind::S_UINT64CONST: // "uint64 constant"
      case symbol_kind::S_STRCONST: // "string constant"
      case symbol_kind::S_HEREDOC: // "heredoc string"
      case symbol_kind::S_dotted_name: // dotted_name
      case symbol_kind::S_ident_like: // ident_like
      case symbol_kind::S_struct_name: // struct_name
        value.move< std::string > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_case_clause: // case_clause
        value.move< std::unique_ptr<SwitchCase> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        value.move< std::unique_ptr<hgl::devil::BlockStmt> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.move< std::unique_ptr<hgl::devil::Expr> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_enum_decl: // enum_decl
      case symbol_kind::S_struct_decl: // struct_decl
      case symbol_kind::S_top_stmt: // top_stmt
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_label_stmt: // label_stmt
      case symbol_kind::S_stmt_common: // stmt_common
      case symbol_kind::S_var_decl: // var_decl
      case symbol_kind::S_expr_stmt: // expr_stmt
      case symbol_kind::S_if_stmt: // if_stmt
      case symbol_kind::S_while_stmt: // while_stmt
      case symbol_kind::S_do_stmt: // do_stmt
      case symbol_kind::S_for_stmt: // for_stmt
      case symbol_kind::S_for_init: // for_init
      case symbol_kind::S_switch_stmt: // switch_stmt
      case symbol_kind::S_return_stmt: // return_stmt
      case symbol_kind::S_goto_stmt: // goto_stmt
      case symbol_kind::S_break_stmt: // break_stmt
      case symbol_kind::S_continue_stmt: // continue_stmt
        value.move< std::unique_ptr<hgl::devil::Stmt> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_case_seq: // case_seq
        value.move< std::unique_ptr<hgl::devil::SwitchData> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        value.move< std::vector<hgl::devil::BracePair> > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        value.move< std::vector<std::unique_ptr<hgl::devil::Expr>> > (YY_MOVE (s.value));
        break;

      default:
        break;
    }

    location = YY_MOVE (s.location);
  }

  // by_kind.
  inline
  DevilParser::by_kind::by_kind () YY_NOEXCEPT
    : kind_ (symbol_kind::S_YYEMPTY)
  {}

#if 201103L <= YY_CPLUSPLUS
  inline
  DevilParser::by_kind::by_kind (by_kind&& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {
    that.clear ();
  }
#endif

  inline
  DevilParser::by_kind::by_kind (const by_kind& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {}

  inline
  DevilParser::by_kind::by_kind (token_kind_type t) YY_NOEXCEPT
    : kind_ (yytranslate_ (t))
  {}



  inline
  void
  DevilParser::by_kind::clear () YY_NOEXCEPT
  {
    kind_ = symbol_kind::S_YYEMPTY;
  }

  inline
  void
  DevilParser::by_kind::move (by_kind& that)
  {
    kind_ = that.kind_;
    that.clear ();
  }

  inline
  DevilParser::symbol_kind_type
  DevilParser::by_kind::kind () const YY_NOEXCEPT
  {
    return kind_;
  }


  inline
  DevilParser::symbol_kind_type
  DevilParser::by_kind::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }


#line 19 "DevilParser.y"
} } // hgl::devil
#line 4015 "generated/DevilParser.hpp"




#endif // !YY_YY_GENERATED_DEVILPARSER_HPP_INCLUDED
