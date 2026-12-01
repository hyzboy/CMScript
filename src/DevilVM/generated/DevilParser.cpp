// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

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

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.



// First part of user prologue.
#line 87 "DevilParser.y"

    #include "DevilFrontend.h"

    /* flex 扫描器入口（prefix="devil_"）；生成解析器内的 yylex 调用经宏转接。
       C3：经 DevilLexWrapped 包装——泛型闭合 `>>`/`>>>` 被词法拆分为多个 GT，
       多余 GT 暂存 drv->pending_gt，由包装器在后续调用逐个补发（flex 无法主动注入 token）。 */
    extern hgl::devil::DevilParser::symbol_type devil_lex(void *yyscanner,hgl::devil::DevilParseDriver *drv);
    extern hgl::devil::DevilParser::symbol_type DevilLexWrapped(void *yyscanner,hgl::devil::DevilParseDriver *drv);
    #define yylex DevilLexWrapped

#line 52 "generated/DevilParser.cpp"


#include "DevilParser.hpp"




#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> // FIXME: INFRINGES ON USER NAME SPACE.
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif


// Whether we are compiled with exception support.
#ifndef YY_EXCEPTIONS
# if defined __GNUC__ && !defined __EXCEPTIONS
#  define YY_EXCEPTIONS 0
# else
#  define YY_EXCEPTIONS 1
# endif
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K].location)
/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

# ifndef YYLLOC_DEFAULT
#  define YYLLOC_DEFAULT(Current, Rhs, N)                               \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).begin  = YYRHSLOC (Rhs, 1).begin;                   \
          (Current).end    = YYRHSLOC (Rhs, N).end;                     \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).begin = (Current).end = YYRHSLOC (Rhs, 0).end;      \
        }                                                               \
    while (false)
# endif


// Enable debugging if requested.
#if YYDEBUG

// A pseudo ostream that takes yydebug_ into account.
# define YYCDEBUG if (yydebug_) (*yycdebug_)

# define YY_SYMBOL_PRINT(Title, Symbol)         \
  do {                                          \
    if (yydebug_)                               \
    {                                           \
      *yycdebug_ << Title << ' ';               \
      yy_print_ (*yycdebug_, Symbol);           \
      *yycdebug_ << '\n';                       \
    }                                           \
  } while (false)

# define YY_REDUCE_PRINT(Rule)          \
  do {                                  \
    if (yydebug_)                       \
      yy_reduce_print_ (Rule);          \
  } while (false)

# define YY_STACK_PRINT()               \
  do {                                  \
    if (yydebug_)                       \
      yy_stack_print_ ();                \
  } while (false)

#else // !YYDEBUG

# define YYCDEBUG if (false) std::cerr
# define YY_SYMBOL_PRINT(Title, Symbol)  YY_USE (Symbol)
# define YY_REDUCE_PRINT(Rule)           static_cast<void> (0)
# define YY_STACK_PRINT()                static_cast<void> (0)

#endif // !YYDEBUG

#define yyerrok         (yyerrstatus_ = 0)
#define yyclearin       (yyla.clear ())

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYRECOVERING()  (!!yyerrstatus_)

#line 19 "DevilParser.y"
namespace hgl { namespace devil {
#line 150 "generated/DevilParser.cpp"

  /// Build a parser object.
  DevilParser::DevilParser (void *yyscanner_yyarg, hgl::devil::DevilParseDriver *drv_yyarg)
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      yyscanner (yyscanner_yyarg),
      drv (drv_yyarg)
  {}

  DevilParser::~DevilParser ()
  {}

  DevilParser::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/



  // by_state.
  DevilParser::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  DevilParser::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  DevilParser::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  DevilParser::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  DevilParser::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  DevilParser::symbol_kind_type
  DevilParser::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  DevilParser::stack_symbol_type::stack_symbol_type ()
  {}

  DevilParser::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state), YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_enum_value: // enum_value
        value.YY_MOVE_OR_COPY< hgl::devil::EnumValueSpec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        value.YY_MOVE_OR_COPY< hgl::devil::ParamList > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        value.YY_MOVE_OR_COPY< hgl::devil::StmtSeq > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        value.YY_MOVE_OR_COPY< hgl::devil::TypeSpec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.YY_MOVE_OR_COPY< int > (YY_MOVE (that.value));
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
        value.YY_MOVE_OR_COPY< std::string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_case_clause: // case_clause
        value.YY_MOVE_OR_COPY< std::unique_ptr<SwitchCase> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        value.YY_MOVE_OR_COPY< std::unique_ptr<hgl::devil::BlockStmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.YY_MOVE_OR_COPY< std::unique_ptr<hgl::devil::Expr> > (YY_MOVE (that.value));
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
        value.YY_MOVE_OR_COPY< std::unique_ptr<hgl::devil::Stmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_case_seq: // case_seq
        value.YY_MOVE_OR_COPY< std::unique_ptr<hgl::devil::SwitchData> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        value.YY_MOVE_OR_COPY< std::vector<std::unique_ptr<hgl::devil::Expr>> > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

#if 201103L <= YY_CPLUSPLUS
    // that is emptied.
    that.state = empty_state;
#endif
  }

  DevilParser::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s, YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_enum_value: // enum_value
        value.move< hgl::devil::EnumValueSpec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        value.move< hgl::devil::ParamList > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        value.move< hgl::devil::StmtSeq > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        value.move< hgl::devil::TypeSpec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.move< int > (YY_MOVE (that.value));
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
        value.move< std::string > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_case_clause: // case_clause
        value.move< std::unique_ptr<SwitchCase> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        value.move< std::unique_ptr<hgl::devil::BlockStmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.move< std::unique_ptr<hgl::devil::Expr> > (YY_MOVE (that.value));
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
        value.move< std::unique_ptr<hgl::devil::Stmt> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_case_seq: // case_seq
        value.move< std::unique_ptr<hgl::devil::SwitchData> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        value.move< std::vector<std::unique_ptr<hgl::devil::Expr>> > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  DevilParser::stack_symbol_type&
  DevilParser::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_enum_value: // enum_value
        value.copy< hgl::devil::EnumValueSpec > (that.value);
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        value.copy< hgl::devil::ParamList > (that.value);
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        value.copy< hgl::devil::StmtSeq > (that.value);
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        value.copy< hgl::devil::TypeSpec > (that.value);
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.copy< int > (that.value);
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
        value.copy< std::string > (that.value);
        break;

      case symbol_kind::S_case_clause: // case_clause
        value.copy< std::unique_ptr<SwitchCase> > (that.value);
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        value.copy< std::unique_ptr<hgl::devil::BlockStmt> > (that.value);
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.copy< std::unique_ptr<hgl::devil::Expr> > (that.value);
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
        value.copy< std::unique_ptr<hgl::devil::Stmt> > (that.value);
        break;

      case symbol_kind::S_case_seq: // case_seq
        value.copy< std::unique_ptr<hgl::devil::SwitchData> > (that.value);
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        value.copy< std::vector<std::unique_ptr<hgl::devil::Expr>> > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    return *this;
  }

  DevilParser::stack_symbol_type&
  DevilParser::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_enum_value: // enum_value
        value.move< hgl::devil::EnumValueSpec > (that.value);
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        value.move< hgl::devil::ParamList > (that.value);
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        value.move< hgl::devil::StmtSeq > (that.value);
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        value.move< hgl::devil::TypeSpec > (that.value);
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.move< int > (that.value);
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
        value.move< std::string > (that.value);
        break;

      case symbol_kind::S_case_clause: // case_clause
        value.move< std::unique_ptr<SwitchCase> > (that.value);
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        value.move< std::unique_ptr<hgl::devil::BlockStmt> > (that.value);
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.move< std::unique_ptr<hgl::devil::Expr> > (that.value);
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
        value.move< std::unique_ptr<hgl::devil::Stmt> > (that.value);
        break;

      case symbol_kind::S_case_seq: // case_seq
        value.move< std::unique_ptr<hgl::devil::SwitchData> > (that.value);
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        value.move< std::vector<std::unique_ptr<hgl::devil::Expr>> > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    // that is emptied.
    that.state = empty_state;
    return *this;
  }
#endif

  template <typename Base>
  void
  DevilParser::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YYDEBUG
  template <typename Base>
  void
  DevilParser::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
  {
    std::ostream& yyoutput = yyo;
    YY_USE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " ("
            << yysym.location << ": ";
        YY_USE (yykind);
        yyo << ')';
      }
  }
#endif

  void
  DevilParser::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  DevilParser::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  DevilParser::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YYDEBUG
  std::ostream&
  DevilParser::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  DevilParser::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  DevilParser::debug_level_type
  DevilParser::debug_level () const
  {
    return yydebug_;
  }

  void
  DevilParser::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YYDEBUG

  DevilParser::state_type
  DevilParser::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  DevilParser::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  DevilParser::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  DevilParser::operator() ()
  {
    return parse ();
  }

  int
  DevilParser::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ = 0;
    int yyerrstatus_ = 0;

    /// The lookahead symbol.
    symbol_type yyla;

    /// The locations where the error started and ended.
    stack_symbol_type yyerror_range[3];

    /// The return value of parse ().
    int yyresult;

#if YY_EXCEPTIONS
    try
#endif // YY_EXCEPTIONS
      {
    YYCDEBUG << "Starting parse\n";


    /* Initialize the stack.  The initial state will be set in
       yynewstate, since the latter expects the semantical and the
       location values to have been already stored, initialize these
       stacks with a primary value.  */
    yystack_.clear ();
    yypush_ (YY_NULLPTR, 0, YY_MOVE (yyla));

  /*-----------------------------------------------.
  | yynewstate -- push a new symbol on the stack.  |
  `-----------------------------------------------*/
  yynewstate:
    YYCDEBUG << "Entering state " << int (yystack_[0].state) << '\n';
    YY_STACK_PRINT ();

    // Accept?
    if (yystack_[0].state == yyfinal_)
      YYACCEPT;

    goto yybackup;


  /*-----------.
  | yybackup.  |
  `-----------*/
  yybackup:
    // Try to take a decision without lookahead.
    yyn = yypact_[+yystack_[0].state];
    if (yy_pact_value_is_default_ (yyn))
      goto yydefault;

    // Read a lookahead token.
    if (yyla.empty ())
      {
        YYCDEBUG << "Reading a token\n";
#if YY_EXCEPTIONS
        try
#endif // YY_EXCEPTIONS
          {
            symbol_type yylookahead (yylex (yyscanner, drv));
            yyla.move (yylookahead);
          }
#if YY_EXCEPTIONS
        catch (const syntax_error& yyexc)
          {
            YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
            error (yyexc);
            goto yyerrlab1;
          }
#endif // YY_EXCEPTIONS
      }
    YY_SYMBOL_PRINT ("Next token is", yyla);

    if (yyla.kind () == symbol_kind::S_YYerror)
    {
      // The scanner already issued an error message, process directly
      // to error recovery.  But do not keep the error token as
      // lookahead, it is too special and may lead us to an endless
      // loop in error recovery. */
      yyla.kind_ = symbol_kind::S_YYUNDEF;
      goto yyerrlab1;
    }

    /* If the proper action on seeing token YYLA.TYPE is to reduce or
       to detect an error, take that action.  */
    yyn += yyla.kind ();
    if (yyn < 0 || yylast_ < yyn || yycheck_[yyn] != yyla.kind ())
      {
        goto yydefault;
      }

    // Reduce or error.
    yyn = yytable_[yyn];
    if (yyn <= 0)
      {
        if (yy_table_value_is_error_ (yyn))
          goto yyerrlab;
        yyn = -yyn;
        goto yyreduce;
      }

    // Count tokens shifted since error; after three, turn off error status.
    if (yyerrstatus_)
      --yyerrstatus_;

    // Shift the lookahead token.
    yypush_ ("Shifting", state_type (yyn), YY_MOVE (yyla));
    goto yynewstate;


  /*-----------------------------------------------------------.
  | yydefault -- do the default action for the current state.  |
  `-----------------------------------------------------------*/
  yydefault:
    yyn = yydefact_[+yystack_[0].state];
    if (yyn == 0)
      goto yyerrlab;
    goto yyreduce;


  /*-----------------------------.
  | yyreduce -- do a reduction.  |
  `-----------------------------*/
  yyreduce:
    yylen = yyr2_[yyn];
    {
      stack_symbol_type yylhs;
      yylhs.state = yy_lr_goto_state_ (yystack_[yylen].state, yyr1_[yyn]);
      /* Variants are always initialized to an empty instance of the
         correct type. The default '$$ = $1' action is NOT applied
         when using variants.  */
      switch (yyr1_[yyn])
    {
      case symbol_kind::S_enum_value: // enum_value
        yylhs.value.emplace< hgl::devil::EnumValueSpec > ();
        break;

      case symbol_kind::S_params: // params
      case symbol_kind::S_param_list: // param_list
        yylhs.value.emplace< hgl::devil::ParamList > ();
        break;

      case symbol_kind::S_top_stmt_seq: // top_stmt_seq
      case symbol_kind::S_stmt_seq: // stmt_seq
        yylhs.value.emplace< hgl::devil::StmtSeq > ();
        break;

      case symbol_kind::S_type: // type
      case symbol_kind::S_array_type: // array_type
      case symbol_kind::S_map_type: // map_type
      case symbol_kind::S_set_type: // set_type
      case symbol_kind::S_ftype: // ftype
        yylhs.value.emplace< hgl::devil::TypeSpec > ();
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        yylhs.value.emplace< int > ();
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
        yylhs.value.emplace< std::string > ();
        break;

      case symbol_kind::S_case_clause: // case_clause
        yylhs.value.emplace< std::unique_ptr<SwitchCase> > ();
        break;

      case symbol_kind::S_top_block: // top_block
      case symbol_kind::S_block: // block
      case symbol_kind::S_default_clause: // default_clause
      case symbol_kind::S_case_body: // case_body
        yylhs.value.emplace< std::unique_ptr<hgl::devil::BlockStmt> > ();
        break;

      case symbol_kind::S_opt_init: // opt_init
      case symbol_kind::S_for_cond: // for_cond
      case symbol_kind::S_for_post: // for_post
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_postfix_expr: // postfix_expr
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        yylhs.value.emplace< std::unique_ptr<hgl::devil::Expr> > ();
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
        yylhs.value.emplace< std::unique_ptr<hgl::devil::Stmt> > ();
        break;

      case symbol_kind::S_case_seq: // case_seq
        yylhs.value.emplace< std::unique_ptr<hgl::devil::SwitchData> > ();
        break;

      case symbol_kind::S_args: // args
      case symbol_kind::S_arg_list: // arg_list
        yylhs.value.emplace< std::vector<std::unique_ptr<hgl::devil::Expr>> > ();
        break;

      default:
        break;
    }


      // Default location.
      {
        stack_type::slice range (yystack_, yylen);
        YYLLOC_DEFAULT (yylhs.location, range, yylen);
        yyerror_range[1].location = yylhs.location;
      }

      // Perform the reduction.
      YY_REDUCE_PRINT (yyn);
#if YY_EXCEPTIONS
      try
#endif // YY_EXCEPTIONS
        {
          switch (yyn)
            {
  case 3: // package_decl: "package" dotted_name ";"
#line 205 "DevilParser.y"
      {
          if(!drv->SetPackage(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 1023 "generated/DevilParser.cpp"
    break;

  case 6: // import_decl: "import" dotted_name ";"
#line 218 "DevilParser.y"
      {
          if(!drv->AddImport(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 1032 "generated/DevilParser.cpp"
    break;

  case 9: // $@1: %empty
#line 230 "DevilParser.y"
      { drv->cur_visibility = DevilVisibility::Package; }
#line 1038 "generated/DevilParser.cpp"
    break;

  case 11: // $@2: %empty
#line 231 "DevilParser.y"
                { drv->cur_visibility = DevilVisibility::Public; }
#line 1044 "generated/DevilParser.cpp"
    break;

  case 14: // top_decl: enum_decl
#line 236 "DevilParser.y"
                  {}
#line 1050 "generated/DevilParser.cpp"
    break;

  case 15: // top_decl: struct_decl
#line 237 "DevilParser.y"
                  {}
#line 1056 "generated/DevilParser.cpp"
    break;

  case 18: // global_var_decl: ftype "identifier" opt_init ";"
#line 247 "DevilParser.y"
      {
          if(!drv->DeclareGlobal(yystack_[2].location, yystack_[3].value.as < hgl::devil::TypeSpec > (), yystack_[2].value.as < std::string > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ())))
              YYABORT;
      }
#line 1065 "generated/DevilParser.cpp"
    break;

  case 19: // native_decl: "native" ftype "identifier" "(" params ")" ";"
#line 257 "DevilParser.y"
      {
          if(!drv->DeclareNative(yystack_[4].location, yystack_[5].value.as < hgl::devil::TypeSpec > (), yystack_[4].value.as < std::string > (), std::move(yystack_[2].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1074 "generated/DevilParser.cpp"
    break;

  case 20: // dotted_name: ident_like
#line 266 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1080 "generated/DevilParser.cpp"
    break;

  case 21: // dotted_name: dotted_name "." ident_like
#line 267 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + "." + yystack_[0].value.as < std::string > (); }
#line 1086 "generated/DevilParser.cpp"
    break;

  case 22: // $@3: %empty
#line 276 "DevilParser.y"
      {
          if(!drv->BeginFunc(yystack_[3].location, yystack_[4].value.as < hgl::devil::TypeSpec > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1095 "generated/DevilParser.cpp"
    break;

  case 23: // func_def: ftype "identifier" "(" params ")" $@3 top_block
#line 281 "DevilParser.y"
      {
          if(!drv->EndFunc(yystack_[0].location,std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ())))
              YYABORT;
      }
#line 1104 "generated/DevilParser.cpp"
    break;

  case 24: // $@4: %empty
#line 291 "DevilParser.y"
      {
          if(!drv->BeginEnum(yystack_[2].location, yystack_[2].value.as < std::string > (), static_cast<TokenType>(yystack_[0].value.as < int > ())))
              YYABORT;
      }
#line 1113 "generated/DevilParser.cpp"
    break;

  case 25: // enum_decl: "enum" ident_like ":" enum_utype $@4 "{" enum_items "}" opt_semi
#line 296 "DevilParser.y"
      {
          if(!drv->EndEnum(yystack_[8].location))
              YYABORT;
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeEnumDeclStmt();
      }
#line 1123 "generated/DevilParser.cpp"
    break;

  case 26: // enum_utype: "int"
#line 304 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::Int); }
#line 1129 "generated/DevilParser.cpp"
    break;

  case 27: // enum_utype: "uint"
#line 305 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::UInt); }
#line 1135 "generated/DevilParser.cpp"
    break;

  case 28: // $@5: %empty
#line 313 "DevilParser.y"
      {
          if(!drv->BeginStruct(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 1144 "generated/DevilParser.cpp"
    break;

  case 29: // struct_decl: "struct" struct_name "{" $@5 struct_fields "}" opt_semi
#line 318 "DevilParser.y"
      {
          if(!drv->EndStruct(yystack_[6].location))
              YYABORT;
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeStructDeclStmt();
      }
#line 1154 "generated/DevilParser.cpp"
    break;

  case 34: // struct_field: type "identifier" ";"
#line 337 "DevilParser.y"
      {
          if(!drv->AddStructField(yystack_[1].location, yystack_[2].value.as < hgl::devil::TypeSpec > (), yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 1163 "generated/DevilParser.cpp"
    break;

  case 40: // enum_item: ident_like
#line 356 "DevilParser.y"
      {
          EnumValueSpec none;
          if(!drv->AddEnumItem(yylhs.location, yystack_[0].value.as < std::string > (), none))
              YYABORT;
      }
#line 1173 "generated/DevilParser.cpp"
    break;

  case 41: // enum_item: ident_like "=" enum_value
#line 362 "DevilParser.y"
      {
          if(!drv->AddEnumItem(yylhs.location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < hgl::devil::EnumValueSpec > ())))
              YYABORT;
      }
#line 1182 "generated/DevilParser.cpp"
    break;

  case 42: // enum_value: "integer constant"
#line 370 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1191 "generated/DevilParser.cpp"
    break;

  case 43: // enum_value: "-" "integer constant"
#line 375 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1200 "generated/DevilParser.cpp"
    break;

  case 44: // enum_value: "bit constant"
#line 380 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1209 "generated/DevilParser.cpp"
    break;

  case 45: // enum_value: "-" "bit constant"
#line 385 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1218 "generated/DevilParser.cpp"
    break;

  case 46: // enum_value: dotted_name
#line 390 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=3;
          const std::string &path=yystack_[0].value.as < std::string > ();
          auto pos=path.find('.');
          if(pos==std::string::npos || path.find('.',pos+1)!=std::string::npos)
          {
              drv->Error(yystack_[0].location, "enum value reference must be Enum.member");
              YYABORT;
          }
          v.ref_enum=path.substr(0,pos);
          v.ref_value=path.substr(pos+1);
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1236 "generated/DevilParser.cpp"
    break;

  case 47: // enum_value: dotted_name "::" ident_like "." ident_like
#line 404 "DevilParser.y"
      {
          if(!drv->CheckPackagePrefix(yystack_[4].location, yystack_[4].value.as < std::string > ()))
              YYABORT;
          EnumValueSpec v; v.kind=3; v.ref_enum=std::move(yystack_[2].value.as < std::string > ()); v.ref_value=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1247 "generated/DevilParser.cpp"
    break;

  case 48: // top_block: "{" top_stmt_seq "}"
#line 416 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1255 "generated/DevilParser.cpp"
    break;

  case 49: // block: "{" stmt_seq "}"
#line 423 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1263 "generated/DevilParser.cpp"
    break;

  case 50: // top_stmt_seq: %empty
#line 429 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1269 "generated/DevilParser.cpp"
    break;

  case 51: // top_stmt_seq: top_stmt_seq top_stmt
#line 431 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1278 "generated/DevilParser.cpp"
    break;

  case 52: // stmt_seq: %empty
#line 438 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1284 "generated/DevilParser.cpp"
    break;

  case 53: // stmt_seq: stmt_seq stmt
#line 440 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1293 "generated/DevilParser.cpp"
    break;

  case 54: // top_stmt: stmt_common
#line 447 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1299 "generated/DevilParser.cpp"
    break;

  case 55: // top_stmt: label_stmt
#line 448 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1305 "generated/DevilParser.cpp"
    break;

  case 56: // top_stmt: top_block
#line 449 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1311 "generated/DevilParser.cpp"
    break;

  case 57: // stmt: stmt_common
#line 453 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1317 "generated/DevilParser.cpp"
    break;

  case 58: // stmt: block
#line 454 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1323 "generated/DevilParser.cpp"
    break;

  case 59: // label_stmt: "identifier" ":" opt_semi
#line 459 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeLabelStmt(yystack_[2].value.as < std::string > ());
      }
#line 1331 "generated/DevilParser.cpp"
    break;

  case 60: // stmt_common: var_decl
#line 465 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1337 "generated/DevilParser.cpp"
    break;

  case 61: // stmt_common: expr_stmt
#line 466 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1343 "generated/DevilParser.cpp"
    break;

  case 62: // stmt_common: if_stmt
#line 467 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1349 "generated/DevilParser.cpp"
    break;

  case 63: // stmt_common: while_stmt
#line 468 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1355 "generated/DevilParser.cpp"
    break;

  case 64: // stmt_common: do_stmt
#line 469 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1361 "generated/DevilParser.cpp"
    break;

  case 65: // stmt_common: for_stmt
#line 470 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1367 "generated/DevilParser.cpp"
    break;

  case 66: // stmt_common: switch_stmt
#line 471 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1373 "generated/DevilParser.cpp"
    break;

  case 67: // stmt_common: enum_decl
#line 472 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1379 "generated/DevilParser.cpp"
    break;

  case 68: // stmt_common: return_stmt
#line 473 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1385 "generated/DevilParser.cpp"
    break;

  case 69: // stmt_common: goto_stmt
#line 474 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1391 "generated/DevilParser.cpp"
    break;

  case 70: // stmt_common: break_stmt
#line 475 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1397 "generated/DevilParser.cpp"
    break;

  case 71: // stmt_common: continue_stmt
#line 476 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1403 "generated/DevilParser.cpp"
    break;

  case 72: // var_decl: type "identifier" opt_init ";"
#line 481 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeVarDecl(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), yystack_[2].value.as < std::string > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1411 "generated/DevilParser.cpp"
    break;

  case 73: // opt_init: %empty
#line 487 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1417 "generated/DevilParser.cpp"
    break;

  case 74: // opt_init: "=" expr
#line 488 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1423 "generated/DevilParser.cpp"
    break;

  case 75: // expr_stmt: expr ";"
#line 493 "DevilParser.y"
      {
          /* 语句级表达式；顶层 AssignExpr 转为 AssignStmt（与 VM 字节码路径对齐） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeStmtFromExpr(yylhs.location, std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1432 "generated/DevilParser.cpp"
    break;

  case 76: // if_stmt: "if" "(" expr ")" stmt
#line 501 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location), nullptr);
      }
#line 1440 "generated/DevilParser.cpp"
    break;

  case 77: // if_stmt: "if" "(" expr ")" stmt "else" stmt
#line 505 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[2].location),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1450 "generated/DevilParser.cpp"
    break;

  case 78: // while_stmt: "while" "(" expr ")" stmt
#line 514 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeWhileStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1458 "generated/DevilParser.cpp"
    break;

  case 79: // do_stmt: "do" stmt "while" "(" expr ")" ";"
#line 521 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeDoWhileStmt(yylhs.location, drv->WrapInBlock(std::move(yystack_[5].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[5].location), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1466 "generated/DevilParser.cpp"
    break;

  case 80: // for_stmt: "for" "(" for_init ";" for_cond ";" for_post ")" stmt
#line 528 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForStmt(yylhs.location, std::move(yystack_[6].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1475 "generated/DevilParser.cpp"
    break;

  case 81: // for_init: %empty
#line 535 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = nullptr; }
#line 1481 "generated/DevilParser.cpp"
    break;

  case 82: // for_init: type "identifier" opt_init
#line 536 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForVarDecl(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), yystack_[1].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1487 "generated/DevilParser.cpp"
    break;

  case 83: // for_init: expr
#line 537 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeExprStmt(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1493 "generated/DevilParser.cpp"
    break;

  case 84: // for_cond: %empty
#line 541 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1499 "generated/DevilParser.cpp"
    break;

  case 85: // for_cond: expr
#line 542 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1505 "generated/DevilParser.cpp"
    break;

  case 86: // for_post: %empty
#line 546 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1511 "generated/DevilParser.cpp"
    break;

  case 87: // for_post: expr
#line 547 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1517 "generated/DevilParser.cpp"
    break;

  case 88: // switch_stmt: "switch" "(" expr ")" "{" case_seq "}"
#line 552 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeSwitchStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()));
      }
#line 1525 "generated/DevilParser.cpp"
    break;

  case 89: // case_seq: %empty
#line 558 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::make_unique<SwitchData>(); }
#line 1531 "generated/DevilParser.cpp"
    break;

  case 90: // case_seq: case_seq case_clause
#line 560 "DevilParser.y"
      {
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->cases.push_back(std::move(*yystack_[0].value.as < std::unique_ptr<SwitchCase> > ()));
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1540 "generated/DevilParser.cpp"
    break;

  case 91: // case_seq: case_seq default_clause
#line 565 "DevilParser.y"
      {
          if(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block)
          {
              drv->Error(yystack_[0].location, "duplicate default in switch");
              YYABORT;
          }
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1554 "generated/DevilParser.cpp"
    break;

  case 92: // case_clause: "case" expr ":" case_body
#line 578 "DevilParser.y"
      {
          auto sc = std::make_unique<SwitchCase>();
          sc->expr = std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ());
          sc->block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<SwitchCase> > () = std::move(sc);
      }
#line 1565 "generated/DevilParser.cpp"
    break;

  case 93: // default_clause: "default" ":" case_body
#line 588 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
      }
#line 1573 "generated/DevilParser.cpp"
    break;

  case 94: // case_body: stmt_seq
#line 594 "DevilParser.y"
                  { yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[0].value.as < hgl::devil::StmtSeq > ())); }
#line 1579 "generated/DevilParser.cpp"
    break;

  case 95: // return_stmt: "return" ";"
#line 599 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::unique_ptr<Expr>(nullptr));
      }
#line 1587 "generated/DevilParser.cpp"
    break;

  case 96: // return_stmt: "return" expr ";"
#line 603 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1595 "generated/DevilParser.cpp"
    break;

  case 97: // goto_stmt: "goto" ident_like ";"
#line 610 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeGotoStmt(yystack_[1].value.as < std::string > ());
      }
#line 1603 "generated/DevilParser.cpp"
    break;

  case 98: // break_stmt: "break" ";"
#line 616 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeBreakStmt(); }
#line 1609 "generated/DevilParser.cpp"
    break;

  case 99: // continue_stmt: "continue" ";"
#line 620 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeContinueStmt(); }
#line 1615 "generated/DevilParser.cpp"
    break;

  case 102: // type: "bool"
#line 631 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Bool,   "bool"); }
#line 1621 "generated/DevilParser.cpp"
    break;

  case 103: // type: "string"
#line 632 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::String, "string"); }
#line 1627 "generated/DevilParser.cpp"
    break;

  case 104: // type: "int"
#line 633 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int,    "int"); }
#line 1633 "generated/DevilParser.cpp"
    break;

  case 105: // type: "uint"
#line 634 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt,   "uint"); }
#line 1639 "generated/DevilParser.cpp"
    break;

  case 106: // type: "int8"
#line 635 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int8,   "int8"); }
#line 1645 "generated/DevilParser.cpp"
    break;

  case 107: // type: "uint8"
#line 636 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt8,  "uint8"); }
#line 1651 "generated/DevilParser.cpp"
    break;

  case 108: // type: "int16"
#line 637 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int16,  "int16"); }
#line 1657 "generated/DevilParser.cpp"
    break;

  case 109: // type: "uint16"
#line 638 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt16, "uint16"); }
#line 1663 "generated/DevilParser.cpp"
    break;

  case 110: // type: "int64"
#line 639 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int64,  "int64"); }
#line 1669 "generated/DevilParser.cpp"
    break;

  case 111: // type: "uint64"
#line 640 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt64, "uint64"); }
#line 1675 "generated/DevilParser.cpp"
    break;

  case 112: // type: "float"
#line 641 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Float,  "float"); }
#line 1681 "generated/DevilParser.cpp"
    break;

  case 113: // type: "double"
#line 642 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Double, "double"); }
#line 1687 "generated/DevilParser.cpp"
    break;

  case 114: // type: "enum type name"
#line 643 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Identifier, yystack_[0].value.as < std::string > ()); }
#line 1693 "generated/DevilParser.cpp"
    break;

  case 115: // type: "struct type name"
#line 644 "DevilParser.y"
                 { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Struct, yystack_[0].value.as < std::string > ()); }
#line 1699 "generated/DevilParser.cpp"
    break;

  case 116: // type: array_type
#line 645 "DevilParser.y"
                 { yylhs.value.as < hgl::devil::TypeSpec > () = std::move(yystack_[0].value.as < hgl::devil::TypeSpec > ()); }
#line 1705 "generated/DevilParser.cpp"
    break;

  case 117: // type: map_type
#line 646 "DevilParser.y"
                 { yylhs.value.as < hgl::devil::TypeSpec > () = std::move(yystack_[0].value.as < hgl::devil::TypeSpec > ()); }
#line 1711 "generated/DevilParser.cpp"
    break;

  case 118: // type: set_type
#line 647 "DevilParser.y"
                 { yylhs.value.as < hgl::devil::TypeSpec > () = std::move(yystack_[0].value.as < hgl::devil::TypeSpec > ()); }
#line 1717 "generated/DevilParser.cpp"
    break;

  case 119: // $@6: %empty
#line 654 "DevilParser.y"
                  { drv->generic_depth++; }
#line 1723 "generated/DevilParser.cpp"
    break;

  case 120: // array_type: "array" "<" $@6 type ">"
#line 655 "DevilParser.y"
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Array;
          ts.name="array";
          ts.args.push_back(std::move(yystack_[1].value.as < hgl::devil::TypeSpec > ()));
          yylhs.value.as < hgl::devil::TypeSpec > ()=std::move(ts);
      }
#line 1736 "generated/DevilParser.cpp"
    break;

  case 121: // $@7: %empty
#line 666 "DevilParser.y"
                { drv->generic_depth++; }
#line 1742 "generated/DevilParser.cpp"
    break;

  case 122: // map_type: "map" "<" $@7 type "," type ">"
#line 667 "DevilParser.y"
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Map;
          ts.name="map";
          ts.args.push_back(std::move(yystack_[3].value.as < hgl::devil::TypeSpec > ()));
          ts.args.push_back(std::move(yystack_[1].value.as < hgl::devil::TypeSpec > ()));
          yylhs.value.as < hgl::devil::TypeSpec > ()=std::move(ts);
      }
#line 1756 "generated/DevilParser.cpp"
    break;

  case 123: // $@8: %empty
#line 679 "DevilParser.y"
                { drv->generic_depth++; }
#line 1762 "generated/DevilParser.cpp"
    break;

  case 124: // set_type: "set" "<" $@8 type ">"
#line 680 "DevilParser.y"
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Set;
          ts.name="set";
          ts.args.push_back(std::move(yystack_[1].value.as < hgl::devil::TypeSpec > ()));
          yylhs.value.as < hgl::devil::TypeSpec > ()=std::move(ts);
      }
#line 1775 "generated/DevilParser.cpp"
    break;

  case 125: // ftype: type
#line 691 "DevilParser.y"
      { yylhs.value.as < hgl::devil::TypeSpec > () = yystack_[0].value.as < hgl::devil::TypeSpec > (); }
#line 1781 "generated/DevilParser.cpp"
    break;

  case 126: // ftype: "void"
#line 692 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Void, "void"); }
#line 1787 "generated/DevilParser.cpp"
    break;

  case 127: // params: %empty
#line 698 "DevilParser.y"
                  { yylhs.value.as < hgl::devil::ParamList > () = ParamList(); }
#line 1793 "generated/DevilParser.cpp"
    break;

  case 128: // params: param_list
#line 699 "DevilParser.y"
      { yylhs.value.as < hgl::devil::ParamList > () = yystack_[0].value.as < hgl::devil::ParamList > (); }
#line 1799 "generated/DevilParser.cpp"
    break;

  case 129: // param_list: type "identifier"
#line 704 "DevilParser.y"
      {
          ParamList p;
          p.types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          p.names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(p);
      }
#line 1810 "generated/DevilParser.cpp"
    break;

  case 130: // param_list: param_list "," type "identifier"
#line 711 "DevilParser.y"
      {
          yystack_[3].value.as < hgl::devil::ParamList > ().types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          yystack_[3].value.as < hgl::devil::ParamList > ().names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(yystack_[3].value.as < hgl::devil::ParamList > ());
      }
#line 1820 "generated/DevilParser.cpp"
    break;

  case 131: // ident_like: "identifier"
#line 719 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1826 "generated/DevilParser.cpp"
    break;

  case 132: // ident_like: "enum type name"
#line 720 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1832 "generated/DevilParser.cpp"
    break;

  case 133: // struct_name: "identifier"
#line 726 "DevilParser.y"
                 { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1838 "generated/DevilParser.cpp"
    break;

  case 134: // struct_name: "enum type name"
#line 727 "DevilParser.y"
                 { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1844 "generated/DevilParser.cpp"
    break;

  case 135: // struct_name: "struct type name"
#line 728 "DevilParser.y"
                 { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1850 "generated/DevilParser.cpp"
    break;

  case 136: // expr: unary_expr
#line 734 "DevilParser.y"
                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1856 "generated/DevilParser.cpp"
    break;

  case 137: // expr: expr "||" expr
#line 735 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Or,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1862 "generated/DevilParser.cpp"
    break;

  case 138: // expr: expr "&&" expr
#line 736 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::And, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1868 "generated/DevilParser.cpp"
    break;

  case 139: // expr: expr "|" expr
#line 737 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitOr,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1874 "generated/DevilParser.cpp"
    break;

  case 140: // expr: expr "^" expr
#line 738 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitXor, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1880 "generated/DevilParser.cpp"
    break;

  case 141: // expr: expr "&" expr
#line 739 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Amp, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1886 "generated/DevilParser.cpp"
    break;

  case 142: // expr: expr "==" expr
#line 740 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Equal,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1892 "generated/DevilParser.cpp"
    break;

  case 143: // expr: expr "!=" expr
#line 741 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::NotEqual,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1898 "generated/DevilParser.cpp"
    break;

  case 144: // expr: expr "<" expr
#line 742 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1904 "generated/DevilParser.cpp"
    break;

  case 145: // expr: expr ">" expr
#line 743 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1910 "generated/DevilParser.cpp"
    break;

  case 146: // expr: expr "<=" expr
#line 744 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1916 "generated/DevilParser.cpp"
    break;

  case 147: // expr: expr ">=" expr
#line 745 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1922 "generated/DevilParser.cpp"
    break;

  case 148: // expr: expr "<<" expr
#line 746 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftLeft, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1928 "generated/DevilParser.cpp"
    break;

  case 149: // expr: expr ">>" expr
#line 747 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRight, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1934 "generated/DevilParser.cpp"
    break;

  case 150: // expr: expr ">>>" expr
#line 748 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRightArith, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1940 "generated/DevilParser.cpp"
    break;

  case 151: // expr: expr "+" expr
#line 749 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Plus,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1946 "generated/DevilParser.cpp"
    break;

  case 152: // expr: expr "-" expr
#line 750 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Minus, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1952 "generated/DevilParser.cpp"
    break;

  case 153: // expr: expr "*" expr
#line 751 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Star,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1958 "generated/DevilParser.cpp"
    break;

  case 154: // expr: expr "/" expr
#line 752 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Slash,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1964 "generated/DevilParser.cpp"
    break;

  case 155: // expr: expr "%" expr
#line 753 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Percent,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1970 "generated/DevilParser.cpp"
    break;

  case 156: // expr: "identifier" "=" expr
#line 755 "DevilParser.y"
      {
          /* 赋值是表达式：右结合，目标须为标识符 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeAssignExpr(yystack_[1].location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1979 "generated/DevilParser.cpp"
    break;

  case 157: // expr: dotted_name "." ident_like "=" expr
#line 760 "DevilParser.y"
      {
          /* 字段赋值 base.member = value（S3 单层）。 lookahead ASSIGN 时移进
             （优先于归约 dotted_name→primary），良性 shift/reduce，默认移进即所需。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeFieldAssignExpr(yystack_[3].location, yystack_[4].value.as < std::string > () + "." + yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1989 "generated/DevilParser.cpp"
    break;

  case 158: // expr: postfix_expr "[" expr "]" "=" expr
#line 766 "DevilParser.y"
      {
          /* C3：下标赋值 base[index] = value。ASSIGN 不在 follow(postfix_expr)
             （无 `expr ASSIGN` 规则），故 RBRACK 后 lookahead ASSIGN 确定移进，无冲突。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIndexAssignExpr(yylhs.location, std::move(yystack_[5].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[3].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1999 "generated/DevilParser.cpp"
    break;

  case 159: // postfix_expr: primary
#line 777 "DevilParser.y"
              { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 2005 "generated/DevilParser.cpp"
    break;

  case 160: // postfix_expr: postfix_expr "[" expr "]"
#line 779 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIndexExpr(yylhs.location, std::move(yystack_[3].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2013 "generated/DevilParser.cpp"
    break;

  case 161: // unary_expr: postfix_expr
#line 785 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 2019 "generated/DevilParser.cpp"
    break;

  case 162: // unary_expr: "-" unary_expr
#line 786 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Minus, std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2025 "generated/DevilParser.cpp"
    break;

  case 163: // unary_expr: "+" unary_expr
#line 787 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Plus,  std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2031 "generated/DevilParser.cpp"
    break;

  case 164: // unary_expr: "!" unary_expr
#line 788 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Not,   std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2037 "generated/DevilParser.cpp"
    break;

  case 165: // unary_expr: "~" unary_expr
#line 789 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::BitNot, std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2043 "generated/DevilParser.cpp"
    break;

  case 166: // primary: "integer constant"
#line 793 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIntLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2049 "generated/DevilParser.cpp"
    break;

  case 167: // primary: "bit constant"
#line 794 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeHexLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2055 "generated/DevilParser.cpp"
    break;

  case 168: // primary: "int64 constant"
#line 795 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeInt64Literal(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2061 "generated/DevilParser.cpp"
    break;

  case 169: // primary: "uint64 constant"
#line 796 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUInt64Literal(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2067 "generated/DevilParser.cpp"
    break;

  case 170: // primary: "float constant"
#line 797 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeFloatLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2073 "generated/DevilParser.cpp"
    break;

  case 171: // primary: "double constant"
#line 798 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeDoubleLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2079 "generated/DevilParser.cpp"
    break;

  case 172: // primary: "string constant"
#line 799 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 2085 "generated/DevilParser.cpp"
    break;

  case 173: // primary: "heredoc string"
#line 800 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 2091 "generated/DevilParser.cpp"
    break;

  case 174: // primary: "character constant"
#line 801 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCharLiteral(yystack_[0].value.as < int > ()); }
#line 2097 "generated/DevilParser.cpp"
    break;

  case 175: // primary: "true"
#line 802 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(true); }
#line 2103 "generated/DevilParser.cpp"
    break;

  case 176: // primary: "false"
#line 803 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(false); }
#line 2109 "generated/DevilParser.cpp"
    break;

  case 177: // primary: dotted_name
#line 805 "DevilParser.y"
      {
          /* 1 段=标识符；2 段=枚举成员 E.V；3+ 段=错误 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakePathExpr(yylhs.location, yystack_[0].value.as < std::string > ());
      }
#line 2118 "generated/DevilParser.cpp"
    break;

  case 178: // primary: dotted_name "(" args ")"
#line 810 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCallExpr(yylhs.location, yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2126 "generated/DevilParser.cpp"
    break;

  case 179: // primary: "struct type name" "(" args ")"
#line 814 "DevilParser.y"
      {
          /* 位置构造 TypeName(a,b,c)：按字段声明顺序 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStructInitExpr(yylhs.location, yystack_[3].value.as < std::string > (), false, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2135 "generated/DevilParser.cpp"
    break;

  case 180: // primary: "struct type name" "{" args "}"
#line 819 "DevilParser.y"
      {
          /* 聚合构造 TypeName{a,b,c}：按字段声明顺序 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStructInitExpr(yylhs.location, yystack_[3].value.as < std::string > (), true, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2144 "generated/DevilParser.cpp"
    break;

  case 181: // primary: array_type "(" args ")"
#line 824 "DevilParser.y"
      {
          /* C3：定长零初始化 array<T>(n)。LPAREN ∉ follow(type)，故 array_type 后
             lookahead LPAREN 移进构造路径（而非归约为 type），无冲突。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeContainerInitExpr(yylhs.location, std::move(yystack_[3].value.as < hgl::devil::TypeSpec > ()), false, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2154 "generated/DevilParser.cpp"
    break;

  case 182: // primary: array_type "{" args "}"
#line 830 "DevilParser.y"
      {
          /* C3：聚合构造 array<T>{a,b,c}。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeContainerInitExpr(yylhs.location, std::move(yystack_[3].value.as < hgl::devil::TypeSpec > ()), true, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2163 "generated/DevilParser.cpp"
    break;

  case 183: // primary: dotted_name "::" ident_like "(" args ")"
#line 835 "DevilParser.y"
      {
          /* 限定调用 pkg::func(...) */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedCallExpr(yylhs.location, yystack_[5].value.as < std::string > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2172 "generated/DevilParser.cpp"
    break;

  case 184: // primary: dotted_name "::" ident_like "." ident_like
#line 840 "DevilParser.y"
      {
          /* 限定枚举成员 pkg::Enum.member */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedEnumRefExpr(yylhs.location, yystack_[4].value.as < std::string > (), yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 2181 "generated/DevilParser.cpp"
    break;

  case 185: // primary: dotted_name "::" ident_like
#line 845 "DevilParser.y"
      {
          /* 限定标识符 pkg::name（全局量在后续阶段支持） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedIdentExpr(yylhs.location, yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 2190 "generated/DevilParser.cpp"
    break;

  case 186: // primary: "(" expr ")"
#line 850 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ());
      }
#line 2198 "generated/DevilParser.cpp"
    break;

  case 187: // primary: "(" type ")" unary_expr
#line 854 "DevilParser.y"
      {
          drv->WarnCast(yystack_[3].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2207 "generated/DevilParser.cpp"
    break;

  case 188: // primary: "cast" "(" type "," expr ")"
#line 859 "DevilParser.y"
      {
          drv->WarnCast(yystack_[5].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2216 "generated/DevilParser.cpp"
    break;

  case 189: // args: %empty
#line 866 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::vector<std::unique_ptr<hgl::devil::Expr>>(); }
#line 2222 "generated/DevilParser.cpp"
    break;

  case 190: // args: arg_list
#line 867 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[0].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()); }
#line 2228 "generated/DevilParser.cpp"
    break;

  case 191: // arg_list: expr
#line 872 "DevilParser.y"
      {
          std::vector<std::unique_ptr<hgl::devil::Expr>> v;
          v.push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(v);
      }
#line 2238 "generated/DevilParser.cpp"
    break;

  case 192: // arg_list: arg_list "," expr
#line 878 "DevilParser.y"
      {
          yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ().push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ());
      }
#line 2247 "generated/DevilParser.cpp"
    break;


#line 2251 "generated/DevilParser.cpp"

            default:
              break;
            }
        }
#if YY_EXCEPTIONS
      catch (const syntax_error& yyexc)
        {
          YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
          error (yyexc);
          YYERROR;
        }
#endif // YY_EXCEPTIONS
      YY_SYMBOL_PRINT ("-> $$ =", yylhs);
      yypop_ (yylen);
      yylen = 0;

      // Shift the result of the reduction.
      yypush_ (YY_NULLPTR, YY_MOVE (yylhs));
    }
    goto yynewstate;


  /*--------------------------------------.
  | yyerrlab -- here on detecting error.  |
  `--------------------------------------*/
  yyerrlab:
    // If not already recovering from an error, report this error.
    if (!yyerrstatus_)
      {
        ++yynerrs_;
        context yyctx (*this, yyla);
        std::string msg = yysyntax_error_ (yyctx);
        error (yyla.location, YY_MOVE (msg));
      }


    yyerror_range[1].location = yyla.location;
    if (yyerrstatus_ == 3)
      {
        /* If just tried and failed to reuse lookahead token after an
           error, discard it.  */

        // Return failure if at end of input.
        if (yyla.kind () == symbol_kind::S_YYEOF)
          YYABORT;
        else if (!yyla.empty ())
          {
            yy_destroy_ ("Error: discarding", yyla);
            yyla.clear ();
          }
      }

    // Else will try to reuse lookahead token after shifting the error token.
    goto yyerrlab1;


  /*---------------------------------------------------.
  | yyerrorlab -- error raised explicitly by YYERROR.  |
  `---------------------------------------------------*/
  yyerrorlab:
    /* Pacify compilers when the user code never invokes YYERROR and
       the label yyerrorlab therefore never appears in user code.  */
    if (false)
      YYERROR;

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYERROR.  */
    yypop_ (yylen);
    yylen = 0;
    YY_STACK_PRINT ();
    goto yyerrlab1;


  /*-------------------------------------------------------------.
  | yyerrlab1 -- common code for both syntax error and YYERROR.  |
  `-------------------------------------------------------------*/
  yyerrlab1:
    yyerrstatus_ = 3;   // Each real token shifted decrements this.
    // Pop stack until we find a state that shifts the error token.
    for (;;)
      {
        yyn = yypact_[+yystack_[0].state];
        if (!yy_pact_value_is_default_ (yyn))
          {
            yyn += symbol_kind::S_YYerror;
            if (0 <= yyn && yyn <= yylast_
                && yycheck_[yyn] == symbol_kind::S_YYerror)
              {
                yyn = yytable_[yyn];
                if (0 < yyn)
                  break;
              }
          }

        // Pop the current state because it cannot handle the error token.
        if (yystack_.size () == 1)
          YYABORT;

        yyerror_range[1].location = yystack_[0].location;
        yy_destroy_ ("Error: popping", yystack_[0]);
        yypop_ ();
        YY_STACK_PRINT ();
      }
    {
      stack_symbol_type error_token;

      yyerror_range[2].location = yyla.location;
      YYLLOC_DEFAULT (error_token.location, yyerror_range, 2);

      // Shift the error token.
      error_token.state = state_type (yyn);
      yypush_ ("Shifting", YY_MOVE (error_token));
    }
    goto yynewstate;


  /*-------------------------------------.
  | yyacceptlab -- YYACCEPT comes here.  |
  `-------------------------------------*/
  yyacceptlab:
    yyresult = 0;
    goto yyreturn;


  /*-----------------------------------.
  | yyabortlab -- YYABORT comes here.  |
  `-----------------------------------*/
  yyabortlab:
    yyresult = 1;
    goto yyreturn;


  /*-----------------------------------------------------.
  | yyreturn -- parsing is finished, return the result.  |
  `-----------------------------------------------------*/
  yyreturn:
    if (!yyla.empty ())
      yy_destroy_ ("Cleanup: discarding lookahead", yyla);

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYABORT or YYACCEPT.  */
    yypop_ (yylen);
    YY_STACK_PRINT ();
    while (1 < yystack_.size ())
      {
        yy_destroy_ ("Cleanup: popping", yystack_[0]);
        yypop_ ();
      }

    return yyresult;
  }
#if YY_EXCEPTIONS
    catch (...)
      {
        YYCDEBUG << "Exception caught: cleaning lookahead and stack\n";
        // Do not try to display the values of the reclaimed symbols,
        // as their printers might throw an exception.
        if (!yyla.empty ())
          yy_destroy_ (YY_NULLPTR, yyla);

        while (1 < yystack_.size ())
          {
            yy_destroy_ (YY_NULLPTR, yystack_[0]);
            yypop_ ();
          }
        throw;
      }
#endif // YY_EXCEPTIONS
  }

  void
  DevilParser::error (const syntax_error& yyexc)
  {
    error (yyexc.location, yyexc.what ());
  }

  /* Return YYSTR after stripping away unnecessary quotes and
     backslashes, so that it's suitable for yyerror.  The heuristic is
     that double-quoting is unnecessary unless the string contains an
     apostrophe, a comma, or backslash (other than backslash-backslash).
     YYSTR is taken from yytname.  */
  std::string
  DevilParser::yytnamerr_ (const char *yystr)
  {
    if (*yystr == '"')
      {
        std::string yyr;
        char const *yyp = yystr;

        for (;;)
          switch (*++yyp)
            {
            case '\'':
            case ',':
              goto do_not_strip_quotes;

            case '\\':
              if (*++yyp != '\\')
                goto do_not_strip_quotes;
              else
                goto append;

            append:
            default:
              yyr += *yyp;
              break;

            case '"':
              return yyr;
            }
      do_not_strip_quotes: ;
      }

    return yystr;
  }

  std::string
  DevilParser::symbol_name (symbol_kind_type yysymbol)
  {
    return yytnamerr_ (yytname_[yysymbol]);
  }



  // DevilParser::context.
  DevilParser::context::context (const DevilParser& yyparser, const symbol_type& yyla)
    : yyparser_ (yyparser)
    , yyla_ (yyla)
  {}

  int
  DevilParser::context::expected_tokens (symbol_kind_type yyarg[], int yyargn) const
  {
    // Actual number of expected tokens
    int yycount = 0;

    const int yyn = yypact_[+yyparser_.yystack_[0].state];
    if (!yy_pact_value_is_default_ (yyn))
      {
        /* Start YYX at -YYN if negative to avoid negative indexes in
           YYCHECK.  In other words, skip the first -YYN actions for
           this state because they are default actions.  */
        const int yyxbegin = yyn < 0 ? -yyn : 0;
        // Stay within bounds of both yycheck and yytname.
        const int yychecklim = yylast_ - yyn + 1;
        const int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
        for (int yyx = yyxbegin; yyx < yyxend; ++yyx)
          if (yycheck_[yyx + yyn] == yyx && yyx != symbol_kind::S_YYerror
              && !yy_table_value_is_error_ (yytable_[yyx + yyn]))
            {
              if (!yyarg)
                ++yycount;
              else if (yycount == yyargn)
                return 0;
              else
                yyarg[yycount++] = YY_CAST (symbol_kind_type, yyx);
            }
      }

    if (yyarg && yycount == 0 && 0 < yyargn)
      yyarg[0] = symbol_kind::S_YYEMPTY;
    return yycount;
  }






  int
  DevilParser::yy_syntax_error_arguments_ (const context& yyctx,
                                                 symbol_kind_type yyarg[], int yyargn) const
  {
    /* There are many possibilities here to consider:
       - If this state is a consistent state with a default action, then
         the only way this function was invoked is if the default action
         is an error action.  In that case, don't check for expected
         tokens because there are none.
       - The only way there can be no lookahead present (in yyla) is
         if this state is a consistent state with a default action.
         Thus, detecting the absence of a lookahead is sufficient to
         determine that there is no unexpected or expected token to
         report.  In that case, just report a simple "syntax error".
       - Don't assume there isn't a lookahead just because this state is
         a consistent state with a default action.  There might have
         been a previous inconsistent state, consistent state with a
         non-default action, or user semantic action that manipulated
         yyla.  (However, yyla is currently not documented for users.)
       - Of course, the expected token list depends on states to have
         correct lookahead information, and it depends on the parser not
         to perform extra reductions after fetching a lookahead from the
         scanner and before detecting a syntax error.  Thus, state merging
         (from LALR or IELR) and default reductions corrupt the expected
         token list.  However, the list is correct for canonical LR with
         one exception: it will still contain any token that will not be
         accepted due to an error action in a later state.
    */

    if (!yyctx.lookahead ().empty ())
      {
        if (yyarg)
          yyarg[0] = yyctx.token ();
        int yyn = yyctx.expected_tokens (yyarg ? yyarg + 1 : yyarg, yyargn - 1);
        return yyn + 1;
      }
    return 0;
  }

  // Generate an error message.
  std::string
  DevilParser::yysyntax_error_ (const context& yyctx) const
  {
    // Its maximum.
    enum { YYARGS_MAX = 5 };
    // Arguments of yyformat.
    symbol_kind_type yyarg[YYARGS_MAX];
    int yycount = yy_syntax_error_arguments_ (yyctx, yyarg, YYARGS_MAX);

    char const* yyformat = YY_NULLPTR;
    switch (yycount)
      {
#define YYCASE_(N, S)                         \
        case N:                               \
          yyformat = S;                       \
        break
      default: // Avoid compiler warnings.
        YYCASE_ (0, YY_("syntax error"));
        YYCASE_ (1, YY_("syntax error, unexpected %s"));
        YYCASE_ (2, YY_("syntax error, unexpected %s, expecting %s"));
        YYCASE_ (3, YY_("syntax error, unexpected %s, expecting %s or %s"));
        YYCASE_ (4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
        YYCASE_ (5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
      }

    std::string yyres;
    // Argument number.
    std::ptrdiff_t yyi = 0;
    for (char const* yyp = yyformat; *yyp; ++yyp)
      if (yyp[0] == '%' && yyp[1] == 's' && yyi < yycount)
        {
          yyres += symbol_name (yyarg[yyi++]);
          ++yyp;
        }
      else
        yyres += *yyp;
    return yyres;
  }


  const short DevilParser::yypact_ninf_ = -268;

  const signed char DevilParser::yytable_ninf_ = -115;

  const short
  DevilParser::yypact_[] =
  {
     -62,    28,    39,  -268,  -268,  -268,     1,  -268,  -268,   -16,
      28,  -268,    28,  -268,     5,  -268,    19,  -268,  -268,   285,
    -268,   285,  -268,  -268,    28,    68,  -268,  -268,  -268,  -268,
    -268,  -268,  -268,  -268,  -268,  -268,  -268,  -268,  -268,    66,
      69,    83,   415,  -268,  -268,  -268,  -268,  -268,  -268,  -268,
    -268,  -268,  -268,   105,  -268,    71,  -268,  -268,  -268,    77,
    -268,  -268,  -268,   110,    -6,    -8,  -268,   510,   510,   510,
      79,   778,   510,    89,  -268,  -268,  -268,   510,   111,    90,
     112,   510,   118,    50,  -268,  -268,  -268,  -268,  -268,  -268,
    -268,  -268,  -268,   871,   871,   871,   871,   669,    91,  -268,
    -268,    -5,    76,  1218,    88,  -268,  -268,   138,    92,    99,
    -268,   103,   100,   510,  -268,   148,  -268,   510,  -268,   102,
     778,   778,   778,    21,   104,  -268,  -268,  -268,  -268,    10,
      50,   106,    76,   976,   510,    28,    28,   778,   778,   778,
     778,   778,   778,   778,   778,   778,   778,   778,   778,   778,
     778,   778,   778,   778,   778,   778,   778,   778,   778,   778,
    -268,  -268,   510,    28,   109,  -268,   114,   132,   115,  1218,
    1218,   137,   116,   136,   778,   871,  -268,   142,   140,    12,
     139,   144,   165,    62,    62,  -268,  -268,  -268,   410,   410,
     101,   101,   101,   101,    70,    70,    70,   807,   671,   386,
     322,   697,   178,   141,   187,   150,   171,  -268,   197,  -268,
    -268,  -268,  -268,  -268,  -268,   778,  -268,   945,  -268,   778,
     778,    28,   778,  -268,  -268,  -268,   198,  -268,  -268,  -268,
     109,    28,    31,  1218,  -268,  1005,  1218,  -268,   169,   778,
     384,  -268,  -268,  -268,  -268,    95,     0,  -268,  -268,  -268,
    1218,    49,  -268,   174,   175,   574,   176,   177,   764,    28,
     183,   184,  -268,  -268,  -268,  -268,  -268,  -268,  -268,  -268,
    -268,  -268,  -268,  -268,  -268,  -268,  -268,  -268,   217,  1150,
    -268,  -268,    28,   109,   778,   778,  -268,  -268,   162,  -268,
     669,   778,  -268,  1173,   188,  -268,  -268,   211,  -268,   212,
    -268,  1034,  1063,   479,   185,   191,   234,  1218,  1092,  -268,
    -268,   194,    28,   574,   574,  -268,  -268,   778,   778,   211,
     192,  -268,  -268,   180,  -268,  1121,   199,  1218,  -268,  -268,
     574,   205,   778,     3,  -268,  -268,   201,  1218,  -268,   778,
     209,  -268,  -268,   574,  1196,  -268,  -268,  -268,   574,  -268,
    -268
  };

  const unsigned char
  DevilParser::yydefact_[] =
  {
       0,     0,     0,     4,   131,   132,     0,    20,     1,     7,
       0,     3,     0,     5,     9,    21,     0,    11,     8,     0,
       6,     0,   114,   115,     0,     0,   102,   103,   104,   105,
     106,   107,   108,   109,   112,   126,   113,   110,   111,     0,
       0,     0,     0,    10,    17,    16,    13,    14,    15,   125,
     116,   117,   118,     0,    12,     0,   133,   134,   135,     0,
     119,   121,   123,     0,    73,     0,    28,     0,     0,     0,
       0,     0,   127,     0,    26,    27,    24,    30,     0,     0,
       0,   127,   131,     0,   166,   167,   170,   171,   168,   169,
     172,   173,   174,     0,     0,     0,     0,     0,     0,   175,
     176,   177,     0,    74,   161,   136,   159,     0,     0,   128,
      18,     0,     0,    31,    32,     0,   120,     0,   124,     0,
       0,   189,   189,   177,   161,   163,   162,   165,   164,   132,
     115,     0,   116,     0,     0,     0,     0,   189,   189,   189,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     129,    22,     0,    35,   100,    33,     0,     0,     0,   156,
     191,     0,   190,     0,     0,     0,   186,     0,    21,   185,
       0,     0,     0,   151,   152,   153,   154,   155,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   141,   139,   140,
     138,   137,     0,     0,     0,     0,    36,    37,    40,   101,
      29,    34,   122,    19,   180,     0,   179,     0,   187,     0,
       0,     0,   189,   178,   182,   181,   160,    50,    23,   130,
     100,    39,     0,   192,   160,     0,   157,   184,     0,     0,
       0,    25,    38,    42,    44,     0,    46,    41,   188,   183,
     158,   131,    48,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    67,    56,    51,    55,    54,    60,    61,    62,
      63,    64,    65,    66,    68,    69,    70,    71,     0,     0,
      43,    45,     0,   100,     0,     0,    52,    58,     0,    57,
      81,     0,    95,     0,     0,    98,    99,    73,    75,     0,
      59,     0,     0,     0,     0,     0,     0,    83,     0,    96,
      97,     0,     0,     0,     0,    49,    53,     0,    84,    73,
       0,    72,    47,    76,    78,     0,     0,    85,    82,    89,
       0,     0,    86,     0,    77,    79,     0,    87,    88,     0,
       0,    90,    91,     0,     0,    52,    80,    52,    94,    93,
      92
  };

  const short
  DevilParser::yypgoto_[] =
  {
    -268,  -268,  -268,  -268,  -268,  -268,  -268,  -268,  -268,   220,
    -268,  -268,    16,  -268,  -268,   113,  -268,  -268,  -268,  -268,
    -268,  -268,   129,  -268,  -268,    22,  -268,    14,  -268,  -268,
     -31,  -268,  -248,  -268,    17,  -268,  -267,  -268,  -268,  -268,
    -268,  -268,  -268,  -268,  -268,  -268,  -268,  -268,  -268,   -91,
    -268,  -268,  -268,  -268,  -226,   -13,   -19,  -268,  -268,  -268,
    -268,  -268,   216,   179,  -268,    -9,  -268,    25,   -84,   -69,
    -268,  -119,  -268
  };

  const short
  DevilParser::yydefgoto_[] =
  {
       0,     2,     3,     9,    13,    14,    18,    19,    21,    43,
      44,    45,   101,    46,   203,   262,   111,    76,    48,    77,
     112,   113,   114,   205,   206,   207,   247,   228,   287,   240,
     348,   264,   316,   265,   289,   267,    73,   268,   269,   270,
     271,   272,   305,   326,   336,   273,   333,   341,   342,   349,
     274,   275,   276,   277,   210,   278,   102,    67,    51,    68,
      52,    69,    53,   108,   109,     7,    59,   279,   104,   105,
     106,   171,   172
  };

  const short
  DevilParser::yytable_[] =
  {
      50,    15,    50,   173,   241,    -2,    49,   288,    49,   124,
     124,   124,   124,  -114,    71,    55,   135,     6,   180,   181,
     182,    10,    10,    50,   125,   126,   127,   128,    16,    49,
     311,     4,     5,   221,     4,     5,     1,   243,   244,     8,
      10,   136,    10,    72,   137,    11,   282,   245,    50,    50,
      50,   338,   328,    50,    78,    79,    80,   300,    50,   107,
    -114,   222,    50,    20,   115,   323,   324,   136,   107,   120,
     137,    56,    57,    58,   339,   340,    74,    75,   132,   142,
     143,   144,   334,    12,   131,   140,   141,   142,   143,   144,
      60,   124,   283,    61,    50,   346,   103,   121,    50,   122,
     115,   280,   281,   238,   167,    17,   218,    62,    64,   123,
     123,   123,   123,    70,    65,    50,   140,   141,   142,   143,
     144,   177,   133,   138,    66,   139,   178,   179,    81,   151,
     152,   153,    47,   110,    47,   117,   116,   118,   120,   159,
     134,   160,   161,    50,   162,   169,   170,   170,   164,   204,
     163,   166,   168,   209,   208,   174,   175,   212,   211,   213,
     220,   215,   170,   170,   170,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   214,   216,   219,   227,   223,
     229,   123,   224,   140,   141,   142,   143,   144,   230,   217,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   237,   157,   158,   225,   231,   232,   239,   249,
     297,   132,   208,   284,   285,   290,   291,   295,   296,   304,
     226,    71,   310,   312,   317,   318,   132,   319,   321,   329,
     233,    54,   165,   332,   235,   236,   330,   170,   246,   335,
     294,   343,   345,   242,   263,   303,   350,   266,    63,     0,
     119,     0,     0,     0,   250,     0,     0,     0,     0,     0,
       0,   132,     0,   299,     0,     0,     0,   306,     0,     0,
       0,     0,     0,   293,   132,     0,     0,     0,     0,    22,
      23,     0,     0,     0,   132,   132,     0,     0,     0,     0,
       0,     0,     0,   322,     0,     0,     0,     0,     0,   301,
     302,   132,     0,     0,     0,   307,   308,     0,     0,     0,
       0,     0,     0,     0,   132,     0,     0,     0,     0,   132,
       0,     0,     0,     0,     0,     0,     0,   140,   141,   142,
     143,   144,   325,   327,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,     0,   337,    24,    25,
       0,     0,     0,     0,   344,     0,     0,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,     0,     0,     0,    42,   251,   129,   130,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,   140,   141,   142,   143,   144,     0,     0,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,    95,    22,
      23,     0,    96,     0,     0,   140,   141,   142,   143,   144,
       0,   227,   252,    97,   147,   148,   149,   150,   151,   152,
     153,     0,     0,     0,     0,     0,     0,     0,    98,   253,
       0,   254,   255,   256,   257,     0,     0,    24,     0,   258,
     259,   260,   261,    99,   100,     0,    26,    27,    28,    29,
      30,    31,    32,    33,    34,     0,    36,    37,    38,    39,
      40,    41,    82,   129,   130,    84,    85,    86,    87,    88,
      89,    90,    91,    92,    93,    94,     0,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    95,    22,    23,     0,    96,     0,     0,
       0,     0,     0,     0,     0,     0,   286,   315,    97,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    98,   253,     0,   254,   255,   256,   257,
       0,     0,    24,     0,   258,   259,   260,   261,    99,   100,
       0,    26,    27,    28,    29,    30,    31,    32,    33,    34,
       0,    36,    37,    38,    39,    40,    41,    82,   129,   130,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,     0,    26,    27,    28,    29,    30,    31,    32,    33,
      34,     0,    36,    37,    38,    39,    40,    41,    95,     0,
       0,     0,    96,     0,     0,     0,     0,     0,     0,     0,
       0,   286,     0,    97,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    98,   253,
       0,   254,   255,   256,   257,     0,     0,    24,     0,   258,
     259,   260,   261,    99,   100,     0,    26,    27,    28,    29,
      30,    31,    32,    33,    34,     0,    36,    37,    38,    39,
      40,    41,    82,   129,   130,    84,    85,    86,    87,    88,
      89,    90,    91,    92,    93,    94,   140,   141,   142,   143,
     144,     0,     0,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,    95,   156,     0,     0,    96,     0,     0,
       0,     0,   140,   141,   142,   143,   144,     0,    97,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,     0,   157,    98,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    99,   100,
       0,    26,    27,    28,    29,    30,    31,    32,    33,    34,
       0,    36,    37,    38,    39,    40,    41,    82,     5,    83,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,    82,     5,    83,    84,    85,    86,    87,    88,    89,
      90,    91,    92,    93,    94,     0,     0,     0,    95,     0,
       0,     0,    96,     0,     0,     0,     0,     0,   292,     0,
       0,     0,    95,    97,     0,     0,    96,     0,     0,     0,
       0,     0,   140,   141,   142,   143,   144,    97,    98,   145,
     146,   147,   148,   149,   150,   151,   152,   153,     0,     0,
       0,     0,    98,    99,   100,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    99,   100,    39,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    39,     4,     5,    83,    84,    85,    86,
      87,    88,    89,    90,    91,    92,    93,    94,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    95,     0,     0,     0,    96,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      97,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    98,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      99,   100,     0,     0,     0,     0,     0,     0,     0,     0,
     140,   141,   142,   143,   144,     0,    39,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,     0,
     157,   158,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   140,   141,   142,   143,   144,     0,   234,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
       0,   157,   158,     0,     0,     0,     0,     0,     0,     0,
     140,   141,   142,   143,   144,     0,   176,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,     0,
     157,   158,     0,     0,     0,     0,     0,     0,     0,   140,
     141,   142,   143,   144,     0,   248,   145,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,     0,   157,
     158,     0,     0,     0,     0,     0,     0,     0,   140,   141,
     142,   143,   144,     0,   313,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,     0,   157,   158,
       0,     0,     0,     0,     0,     0,     0,   140,   141,   142,
     143,   144,     0,   314,   145,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,     0,   157,   158,     0,
       0,     0,     0,     0,     0,     0,   140,   141,   142,   143,
     144,     0,   320,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,     0,   157,   158,     0,     0,
       0,     0,     0,     0,     0,   140,   141,   142,   143,   144,
       0,   331,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,     0,   157,   158,     0,   140,   141,
     142,   143,   144,     0,   298,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,     0,   157,   158,
       0,   140,   141,   142,   143,   144,     0,   309,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
       0,   157,   158,   140,   141,   142,   143,   144,     0,   347,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,     0,   157,   158
  };

  const short
  DevilParser::yycheck_[] =
  {
      19,    10,    21,   122,   230,     0,    19,   255,    21,    93,
      94,    95,    96,     3,    20,    24,    21,     1,   137,   138,
     139,    21,    21,    42,    93,    94,    95,    96,    12,    42,
     297,     3,     4,    21,     3,     4,    98,     6,     7,     0,
      21,    46,    21,    49,    49,    44,    46,    16,    67,    68,
      69,    48,   319,    72,    67,    68,    69,   283,    77,    72,
      50,    49,    81,    44,    77,   313,   314,    46,    81,    20,
      49,     3,     4,     5,    71,    72,    84,    85,    97,    17,
      18,    19,   330,    99,    97,    15,    16,    17,    18,    19,
      24,   175,    43,    24,   113,   343,    71,    47,   117,    49,
     113,     6,     7,   222,   117,   100,   175,    24,     3,    93,
      94,    95,    96,     3,    43,   134,    15,    16,    17,    18,
      19,   134,    97,    47,    47,    49,   135,   136,    49,    28,
      29,    30,    19,    44,    21,    45,    25,    25,    20,    51,
      49,     3,    50,   162,    45,   120,   121,   122,    48,   162,
      47,     3,    50,    44,   163,    51,    50,    25,    44,    44,
      20,    45,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,    48,    50,    45,    47,    50,
       3,   175,    48,    15,    16,    17,    18,    19,    48,   174,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,   221,    35,    36,    50,    45,    20,    20,    50,
       3,   240,   231,    49,    49,    49,    49,    44,    44,    67,
      52,    20,    44,    21,    49,    44,   255,     3,    44,    47,
     215,    21,   113,    44,   219,   220,    66,   222,   232,    44,
     259,    50,    43,   231,   240,   286,   347,   240,    42,    -1,
      81,    -1,    -1,    -1,   239,    -1,    -1,    -1,    -1,    -1,
      -1,   290,    -1,   282,    -1,    -1,    -1,   290,    -1,    -1,
      -1,    -1,    -1,   258,   303,    -1,    -1,    -1,    -1,     4,
       5,    -1,    -1,    -1,   313,   314,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   312,    -1,    -1,    -1,    -1,    -1,   284,
     285,   330,    -1,    -1,    -1,   290,   291,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   343,    -1,    -1,    -1,    -1,   348,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    15,    16,    17,
      18,    19,   317,   318,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    -1,   332,    73,    74,
      -1,    -1,    -1,    -1,   339,    -1,    -1,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    -1,    -1,    -1,   101,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    15,    16,    17,    18,    19,    -1,    -1,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    34,     4,
       5,    -1,    38,    -1,    -1,    15,    16,    17,    18,    19,
      -1,    47,    48,    49,    24,    25,    26,    27,    28,    29,
      30,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    64,    65,
      -1,    67,    68,    69,    70,    -1,    -1,    73,    -1,    75,
      76,    77,    78,    79,    80,    -1,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    -1,    92,    93,    94,    95,
      96,    97,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    -1,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    34,     4,     5,    -1,    38,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    47,    48,    49,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    64,    65,    -1,    67,    68,    69,    70,
      -1,    -1,    73,    -1,    75,    76,    77,    78,    79,    80,
      -1,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      -1,    92,    93,    94,    95,    96,    97,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    -1,    82,    83,    84,    85,    86,    87,    88,    89,
      90,    -1,    92,    93,    94,    95,    96,    97,    34,    -1,
      -1,    -1,    38,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    47,    -1,    49,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    64,    65,
      -1,    67,    68,    69,    70,    -1,    -1,    73,    -1,    75,
      76,    77,    78,    79,    80,    -1,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    -1,    92,    93,    94,    95,
      96,    97,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    15,    16,    17,    18,
      19,    -1,    -1,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    34,    33,    -1,    -1,    38,    -1,    -1,
      -1,    -1,    15,    16,    17,    18,    19,    -1,    49,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    -1,    35,    64,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    79,    80,
      -1,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      -1,    92,    93,    94,    95,    96,    97,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,     3,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    -1,    -1,    -1,    34,    -1,
      -1,    -1,    38,    -1,    -1,    -1,    -1,    -1,    44,    -1,
      -1,    -1,    34,    49,    -1,    -1,    38,    -1,    -1,    -1,
      -1,    -1,    15,    16,    17,    18,    19,    49,    64,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    -1,    -1,
      -1,    -1,    64,    79,    80,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    79,    80,    95,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    95,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    34,    -1,    -1,    -1,    38,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      49,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    64,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      79,    80,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      15,    16,    17,    18,    19,    -1,    95,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    -1,
      35,    36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    15,    16,    17,    18,    19,    -1,    52,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      -1,    35,    36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      15,    16,    17,    18,    19,    -1,    50,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    -1,
      35,    36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    15,
      16,    17,    18,    19,    -1,    50,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    -1,    35,
      36,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    15,    16,
      17,    18,    19,    -1,    50,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    -1,    35,    36,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    15,    16,    17,
      18,    19,    -1,    50,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    -1,    35,    36,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    15,    16,    17,    18,
      19,    -1,    50,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    -1,    35,    36,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    15,    16,    17,    18,    19,
      -1,    50,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    -1,    35,    36,    -1,    15,    16,
      17,    18,    19,    -1,    44,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    -1,    35,    36,
      -1,    15,    16,    17,    18,    19,    -1,    44,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      -1,    35,    36,    15,    16,    17,    18,    19,    -1,    43,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    -1,    35,    36
  };

  const unsigned char
  DevilParser::yystos_[] =
  {
       0,    98,   114,   115,     3,     4,   125,   178,     0,   116,
      21,    44,    99,   117,   118,   178,   125,   100,   119,   120,
      44,   121,     4,     5,    73,    74,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    93,    94,    95,
      96,    97,   101,   122,   123,   124,   126,   128,   131,   168,
     169,   171,   173,   175,   122,   178,     3,     4,     5,   179,
      24,    24,    24,   175,     3,    43,    47,   170,   172,   174,
       3,    20,    49,   149,    84,    85,   130,   132,   168,   168,
     168,    49,     3,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    34,    38,    49,    64,    79,
      80,   125,   169,   180,   181,   182,   183,   168,   176,   177,
      44,   129,   133,   134,   135,   168,    25,    45,    25,   176,
      20,    47,    49,   125,   181,   182,   182,   182,   182,     4,
       5,   168,   169,   180,    49,    21,    46,    49,    47,    49,
      15,    16,    17,    18,    19,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    35,    36,    51,
       3,    50,    45,    47,    48,   135,     3,   168,    50,   180,
     180,   184,   185,   184,    51,    50,    50,   168,   178,   178,
     184,   184,   184,   180,   180,   180,   180,   180,   180,   180,
     180,   180,   180,   180,   180,   180,   180,   180,   180,   180,
     180,   180,   180,   127,   168,   136,   137,   138,   178,    44,
     167,    44,    25,    44,    48,    45,    50,   180,   182,    45,
      20,    21,    49,    50,    48,    50,    52,    47,   140,     3,
      48,    45,    20,   180,    52,   180,   180,   178,   184,    20,
     142,   167,   138,     6,     7,    16,   125,   139,    50,    50,
     180,     3,    48,    65,    67,    68,    69,    70,    75,    76,
      77,    78,   128,   140,   144,   146,   147,   148,   150,   151,
     152,   153,   154,   158,   163,   164,   165,   166,   168,   180,
       6,     7,    46,    43,    49,    49,    47,   141,   145,   147,
      49,    49,    44,   180,   178,    44,    44,     3,    44,   178,
     167,   180,   180,   143,    67,   155,   168,   180,   180,    44,
      44,   149,    21,    50,    50,    48,   145,    49,    44,     3,
      50,    44,   178,   145,   145,   180,   156,   180,   149,    47,
      66,    50,    44,   159,   145,    44,   157,   180,    48,    71,
      72,   160,   161,    50,   180,    43,   145,    43,   143,   162,
     162
  };

  const unsigned char
  DevilParser::yyr1_[] =
  {
       0,   113,   114,   115,   116,   116,   117,   118,   118,   120,
     119,   121,   119,   122,   122,   122,   122,   122,   123,   124,
     125,   125,   127,   126,   129,   128,   130,   130,   132,   131,
     133,   133,   134,   134,   135,   136,   136,   137,   137,   137,
     138,   138,   139,   139,   139,   139,   139,   139,   140,   141,
     142,   142,   143,   143,   144,   144,   144,   145,   145,   146,
     147,   147,   147,   147,   147,   147,   147,   147,   147,   147,
     147,   147,   148,   149,   149,   150,   151,   151,   152,   153,
     154,   155,   155,   155,   156,   156,   157,   157,   158,   159,
     159,   159,   160,   161,   162,   163,   163,   164,   165,   166,
     167,   167,   168,   168,   168,   168,   168,   168,   168,   168,
     168,   168,   168,   168,   168,   168,   168,   168,   168,   170,
     169,   172,   171,   174,   173,   175,   175,   176,   176,   177,
     177,   178,   178,   179,   179,   179,   180,   180,   180,   180,
     180,   180,   180,   180,   180,   180,   180,   180,   180,   180,
     180,   180,   180,   180,   180,   180,   180,   180,   180,   181,
     181,   182,   182,   182,   182,   182,   183,   183,   183,   183,
     183,   183,   183,   183,   183,   183,   183,   183,   183,   183,
     183,   183,   183,   183,   183,   183,   183,   183,   183,   184,
     184,   185,   185
  };

  const signed char
  DevilParser::yyr2_[] =
  {
       0,     2,     3,     3,     0,     2,     3,     0,     2,     0,
       2,     0,     3,     1,     1,     1,     1,     1,     4,     7,
       1,     3,     0,     7,     0,     9,     1,     1,     0,     7,
       0,     1,     1,     2,     3,     0,     1,     1,     3,     2,
       1,     3,     1,     2,     1,     2,     1,     5,     3,     3,
       0,     2,     0,     2,     1,     1,     1,     1,     1,     3,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     4,     0,     2,     2,     5,     7,     5,     7,
       9,     0,     3,     1,     0,     1,     0,     1,     7,     0,
       2,     2,     4,     3,     1,     2,     3,     3,     2,     2,
       0,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       5,     0,     7,     0,     5,     1,     1,     0,     1,     2,
       4,     1,     1,     1,     1,     1,     1,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     5,     6,     1,
       4,     1,     2,     2,     2,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     4,     4,
       4,     4,     4,     6,     5,     3,     3,     4,     6,     0,
       1,     1,     3
  };


#if YYDEBUG || 1
  // YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
  // First, the terminals, then, starting at \a YYNTOKENS, nonterminals.
  const char*
  const DevilParser::yytname_[] =
  {
  "\"end of file\"", "error", "\"invalid token\"", "\"identifier\"",
  "\"enum type name\"", "\"struct type name\"", "\"integer constant\"",
  "\"bit constant\"", "\"float constant\"", "\"double constant\"",
  "\"int64 constant\"", "\"uint64 constant\"", "\"string constant\"",
  "\"heredoc string\"", "\"character constant\"", "\"+\"", "\"-\"",
  "\"*\"", "\"/\"", "\"%\"", "\"=\"", "\".\"", "\"==\"", "\"!=\"", "\"<\"",
  "\">\"", "\"<=\"", "\">=\"", "\"<<\"", "\">>\"", "\">>>\"", "\"&\"",
  "\"|\"", "\"^\"", "\"~\"", "\"&&\"", "\"||\"", "\"^^\"", "\"!\"",
  "\"++\"", "\"--\"", "\"?\"", "\"@\"", "\":\"", "\";\"", "\",\"",
  "\"::\"", "\"{\"", "\"}\"", "\"(\"", "\")\"", "\"[\"", "\"]\"", "\"+=\"",
  "\"-=\"", "\"*=\"", "\"/=\"", "\"%=\"", "\"|=\"", "\"&=\"", "\"^=\"",
  "\"<<=\"", "\">>=\"", "\">>>=\"", "\"cast\"", "\"if\"", "\"else\"",
  "\"while\"", "\"do\"", "\"for\"", "\"switch\"", "\"case\"",
  "\"default\"", "\"enum\"", "\"struct\"", "\"return\"", "\"goto\"",
  "\"break\"", "\"continue\"", "\"true\"", "\"false\"", "\"func\"",
  "\"bool\"", "\"string\"", "\"int\"", "\"uint\"", "\"int8\"", "\"uint8\"",
  "\"int16\"", "\"uint16\"", "\"float\"", "\"void\"", "\"double\"",
  "\"int64\"", "\"uint64\"", "\"array\"", "\"map\"", "\"set\"",
  "\"package\"", "\"import\"", "\"public\"", "\"native\"", "\"const\"",
  "\"class\"", "\"interface\"", "\"private\"", "\"in\"", "\"inout\"",
  "\"out\"", "\"null\"", "NEG", "CASTP", "NOELSE", "$accept", "program",
  "package_decl", "import_list", "import_decl", "top_items", "top_item",
  "$@1", "$@2", "top_decl", "global_var_decl", "native_decl",
  "dotted_name", "func_def", "$@3", "enum_decl", "$@4", "enum_utype",
  "struct_decl", "$@5", "struct_fields", "struct_field_list",
  "struct_field", "enum_items", "enum_item_list", "enum_item",
  "enum_value", "top_block", "block", "top_stmt_seq", "stmt_seq",
  "top_stmt", "stmt", "label_stmt", "stmt_common", "var_decl", "opt_init",
  "expr_stmt", "if_stmt", "while_stmt", "do_stmt", "for_stmt", "for_init",
  "for_cond", "for_post", "switch_stmt", "case_seq", "case_clause",
  "default_clause", "case_body", "return_stmt", "goto_stmt", "break_stmt",
  "continue_stmt", "opt_semi", "type", "array_type", "$@6", "map_type",
  "$@7", "set_type", "$@8", "ftype", "params", "param_list", "ident_like",
  "struct_name", "expr", "postfix_expr", "unary_expr", "primary", "args",
  "arg_list", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const short
  DevilParser::yyrline_[] =
  {
       0,   200,   200,   204,   212,   213,   217,   225,   226,   230,
     230,   231,   231,   235,   236,   237,   238,   239,   246,   256,
     266,   267,   276,   275,   291,   290,   304,   305,   313,   312,
     326,   327,   331,   332,   336,   344,   345,   349,   350,   351,
     355,   361,   369,   374,   379,   384,   389,   403,   415,   422,
     429,   430,   438,   439,   447,   448,   449,   453,   454,   458,
     465,   466,   467,   468,   469,   470,   471,   472,   473,   474,
     475,   476,   480,   487,   488,   492,   500,   504,   513,   520,
     527,   535,   536,   537,   541,   542,   546,   547,   551,   558,
     559,   564,   577,   587,   594,   598,   602,   609,   616,   620,
     624,   625,   631,   632,   633,   634,   635,   636,   637,   638,
     639,   640,   641,   642,   643,   644,   645,   646,   647,   654,
     654,   666,   666,   679,   679,   691,   692,   698,   699,   703,
     710,   719,   720,   726,   727,   728,   734,   735,   736,   737,
     738,   739,   740,   741,   742,   743,   744,   745,   746,   747,
     748,   749,   750,   751,   752,   753,   754,   759,   765,   777,
     778,   785,   786,   787,   788,   789,   793,   794,   795,   796,
     797,   798,   799,   800,   801,   802,   803,   804,   809,   813,
     818,   823,   829,   834,   839,   844,   849,   853,   858,   866,
     867,   871,   877
  };

  void
  DevilParser::yy_stack_print_ () const
  {
    *yycdebug_ << "Stack now";
    for (stack_type::const_iterator
           i = yystack_.begin (),
           i_end = yystack_.end ();
         i != i_end; ++i)
      *yycdebug_ << ' ' << int (i->state);
    *yycdebug_ << '\n';
  }

  void
  DevilParser::yy_reduce_print_ (int yyrule) const
  {
    int yylno = yyrline_[yyrule];
    int yynrhs = yyr2_[yyrule];
    // Print the symbols being reduced, and their result.
    *yycdebug_ << "Reducing stack by rule " << yyrule - 1
               << " (line " << yylno << "):\n";
    // The symbols being reduced.
    for (int yyi = 0; yyi < yynrhs; yyi++)
      YY_SYMBOL_PRINT ("   $" << yyi + 1 << " =",
                       yystack_[(yynrhs) - (yyi + 1)]);
  }
#endif // YYDEBUG


#line 19 "DevilParser.y"
} } // hgl::devil
#line 3170 "generated/DevilParser.cpp"

#line 884 "DevilParser.y"

