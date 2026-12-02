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
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        value.YY_MOVE_OR_COPY< hgl::devil::BracePair > (YY_MOVE (that.value));
        break;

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

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        value.YY_MOVE_OR_COPY< std::vector<hgl::devil::BracePair> > (YY_MOVE (that.value));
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
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        value.move< hgl::devil::BracePair > (YY_MOVE (that.value));
        break;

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

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        value.move< std::vector<hgl::devil::BracePair> > (YY_MOVE (that.value));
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
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        value.copy< hgl::devil::BracePair > (that.value);
        break;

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

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        value.copy< std::vector<hgl::devil::BracePair> > (that.value);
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
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        value.move< hgl::devil::BracePair > (that.value);
        break;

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

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        value.move< std::vector<hgl::devil::BracePair> > (that.value);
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
      case symbol_kind::S_brace_elem: // brace_elem
      case symbol_kind::S_map_pair: // map_pair
        yylhs.value.emplace< hgl::devil::BracePair > ();
        break;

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

      case symbol_kind::S_brace_init: // brace_init
      case symbol_kind::S_brace_elems: // brace_elems
      case symbol_kind::S_brace_elem_list: // brace_elem_list
      case symbol_kind::S_map_pairs: // map_pairs
        yylhs.value.emplace< std::vector<hgl::devil::BracePair> > ();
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
#line 209 "DevilParser.y"
      {
          if(!drv->SetPackage(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 1083 "generated/DevilParser.cpp"
    break;

  case 6: // import_decl: "import" dotted_name ";"
#line 222 "DevilParser.y"
      {
          if(!drv->AddImport(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 1092 "generated/DevilParser.cpp"
    break;

  case 9: // $@1: %empty
#line 234 "DevilParser.y"
      { drv->cur_visibility = DevilVisibility::Package; }
#line 1098 "generated/DevilParser.cpp"
    break;

  case 11: // $@2: %empty
#line 235 "DevilParser.y"
                { drv->cur_visibility = DevilVisibility::Public; }
#line 1104 "generated/DevilParser.cpp"
    break;

  case 14: // top_decl: enum_decl
#line 240 "DevilParser.y"
                  {}
#line 1110 "generated/DevilParser.cpp"
    break;

  case 15: // top_decl: struct_decl
#line 241 "DevilParser.y"
                  {}
#line 1116 "generated/DevilParser.cpp"
    break;

  case 18: // global_var_decl: ftype "identifier" opt_init ";"
#line 251 "DevilParser.y"
      {
          if(!drv->DeclareGlobal(yystack_[2].location, yystack_[3].value.as < hgl::devil::TypeSpec > (), yystack_[2].value.as < std::string > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ())))
              YYABORT;
      }
#line 1125 "generated/DevilParser.cpp"
    break;

  case 19: // native_decl: "native" ftype "identifier" "(" params ")" ";"
#line 261 "DevilParser.y"
      {
          if(!drv->DeclareNative(yystack_[4].location, yystack_[5].value.as < hgl::devil::TypeSpec > (), yystack_[4].value.as < std::string > (), std::move(yystack_[2].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1134 "generated/DevilParser.cpp"
    break;

  case 20: // dotted_name: ident_like
#line 270 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1140 "generated/DevilParser.cpp"
    break;

  case 21: // dotted_name: dotted_name "." ident_like
#line 271 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + "." + yystack_[0].value.as < std::string > (); }
#line 1146 "generated/DevilParser.cpp"
    break;

  case 22: // $@3: %empty
#line 280 "DevilParser.y"
      {
          if(!drv->BeginFunc(yystack_[3].location, yystack_[4].value.as < hgl::devil::TypeSpec > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1155 "generated/DevilParser.cpp"
    break;

  case 23: // func_def: ftype "identifier" "(" params ")" $@3 top_block
#line 285 "DevilParser.y"
      {
          if(!drv->EndFunc(yystack_[0].location,std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ())))
              YYABORT;
      }
#line 1164 "generated/DevilParser.cpp"
    break;

  case 24: // $@4: %empty
#line 295 "DevilParser.y"
      {
          if(!drv->BeginEnum(yystack_[2].location, yystack_[2].value.as < std::string > (), static_cast<TokenType>(yystack_[0].value.as < int > ())))
              YYABORT;
      }
#line 1173 "generated/DevilParser.cpp"
    break;

  case 25: // enum_decl: "enum" ident_like ":" enum_utype $@4 "{" enum_items "}" opt_semi
#line 300 "DevilParser.y"
      {
          if(!drv->EndEnum(yystack_[8].location))
              YYABORT;
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeEnumDeclStmt();
      }
#line 1183 "generated/DevilParser.cpp"
    break;

  case 26: // enum_utype: "int"
#line 308 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::Int); }
#line 1189 "generated/DevilParser.cpp"
    break;

  case 27: // enum_utype: "uint"
#line 309 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::UInt); }
#line 1195 "generated/DevilParser.cpp"
    break;

  case 28: // $@5: %empty
#line 317 "DevilParser.y"
      {
          if(!drv->BeginStruct(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 1204 "generated/DevilParser.cpp"
    break;

  case 29: // struct_decl: "struct" struct_name "{" $@5 struct_fields "}" opt_semi
#line 322 "DevilParser.y"
      {
          if(!drv->EndStruct(yystack_[6].location))
              YYABORT;
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeStructDeclStmt();
      }
#line 1214 "generated/DevilParser.cpp"
    break;

  case 34: // struct_field: type "identifier" ";"
#line 341 "DevilParser.y"
      {
          if(!drv->AddStructField(yystack_[1].location, yystack_[2].value.as < hgl::devil::TypeSpec > (), yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 1223 "generated/DevilParser.cpp"
    break;

  case 40: // enum_item: ident_like
#line 360 "DevilParser.y"
      {
          EnumValueSpec none;
          if(!drv->AddEnumItem(yylhs.location, yystack_[0].value.as < std::string > (), none))
              YYABORT;
      }
#line 1233 "generated/DevilParser.cpp"
    break;

  case 41: // enum_item: ident_like "=" enum_value
#line 366 "DevilParser.y"
      {
          if(!drv->AddEnumItem(yylhs.location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < hgl::devil::EnumValueSpec > ())))
              YYABORT;
      }
#line 1242 "generated/DevilParser.cpp"
    break;

  case 42: // enum_value: "integer constant"
#line 374 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1251 "generated/DevilParser.cpp"
    break;

  case 43: // enum_value: "-" "integer constant"
#line 379 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1260 "generated/DevilParser.cpp"
    break;

  case 44: // enum_value: "bit constant"
#line 384 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1269 "generated/DevilParser.cpp"
    break;

  case 45: // enum_value: "-" "bit constant"
#line 389 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1278 "generated/DevilParser.cpp"
    break;

  case 46: // enum_value: dotted_name
#line 394 "DevilParser.y"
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
#line 1296 "generated/DevilParser.cpp"
    break;

  case 47: // enum_value: dotted_name "::" ident_like "." ident_like
#line 408 "DevilParser.y"
      {
          if(!drv->CheckPackagePrefix(yystack_[4].location, yystack_[4].value.as < std::string > ()))
              YYABORT;
          EnumValueSpec v; v.kind=3; v.ref_enum=std::move(yystack_[2].value.as < std::string > ()); v.ref_value=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1307 "generated/DevilParser.cpp"
    break;

  case 48: // top_block: "{" top_stmt_seq "}"
#line 420 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1315 "generated/DevilParser.cpp"
    break;

  case 49: // block: "{" stmt_seq "}"
#line 427 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1323 "generated/DevilParser.cpp"
    break;

  case 50: // top_stmt_seq: %empty
#line 433 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1329 "generated/DevilParser.cpp"
    break;

  case 51: // top_stmt_seq: top_stmt_seq top_stmt
#line 435 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1338 "generated/DevilParser.cpp"
    break;

  case 52: // stmt_seq: %empty
#line 442 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1344 "generated/DevilParser.cpp"
    break;

  case 53: // stmt_seq: stmt_seq stmt
#line 444 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1353 "generated/DevilParser.cpp"
    break;

  case 54: // top_stmt: stmt_common
#line 451 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1359 "generated/DevilParser.cpp"
    break;

  case 55: // top_stmt: label_stmt
#line 452 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1365 "generated/DevilParser.cpp"
    break;

  case 56: // top_stmt: top_block
#line 453 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1371 "generated/DevilParser.cpp"
    break;

  case 57: // stmt: stmt_common
#line 457 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1377 "generated/DevilParser.cpp"
    break;

  case 58: // stmt: block
#line 458 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1383 "generated/DevilParser.cpp"
    break;

  case 59: // label_stmt: "identifier" ":" opt_semi
#line 463 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeLabelStmt(yystack_[2].value.as < std::string > ());
      }
#line 1391 "generated/DevilParser.cpp"
    break;

  case 60: // stmt_common: var_decl
#line 469 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1397 "generated/DevilParser.cpp"
    break;

  case 61: // stmt_common: expr_stmt
#line 470 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1403 "generated/DevilParser.cpp"
    break;

  case 62: // stmt_common: if_stmt
#line 471 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1409 "generated/DevilParser.cpp"
    break;

  case 63: // stmt_common: while_stmt
#line 472 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1415 "generated/DevilParser.cpp"
    break;

  case 64: // stmt_common: do_stmt
#line 473 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1421 "generated/DevilParser.cpp"
    break;

  case 65: // stmt_common: for_stmt
#line 474 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1427 "generated/DevilParser.cpp"
    break;

  case 66: // stmt_common: switch_stmt
#line 475 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1433 "generated/DevilParser.cpp"
    break;

  case 67: // stmt_common: enum_decl
#line 476 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1439 "generated/DevilParser.cpp"
    break;

  case 68: // stmt_common: return_stmt
#line 477 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1445 "generated/DevilParser.cpp"
    break;

  case 69: // stmt_common: goto_stmt
#line 478 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1451 "generated/DevilParser.cpp"
    break;

  case 70: // stmt_common: break_stmt
#line 479 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1457 "generated/DevilParser.cpp"
    break;

  case 71: // stmt_common: continue_stmt
#line 480 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1463 "generated/DevilParser.cpp"
    break;

  case 72: // var_decl: type "identifier" opt_init ";"
#line 485 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeVarDecl(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), yystack_[2].value.as < std::string > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1471 "generated/DevilParser.cpp"
    break;

  case 73: // opt_init: %empty
#line 491 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1477 "generated/DevilParser.cpp"
    break;

  case 74: // opt_init: "=" expr
#line 492 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1483 "generated/DevilParser.cpp"
    break;

  case 75: // opt_init: "=" brace_init
#line 495 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBraceInit(yylhs.location, std::move(yystack_[0].value.as < std::vector<hgl::devil::BracePair> > ())); }
#line 1489 "generated/DevilParser.cpp"
    break;

  case 76: // brace_init: "{" brace_elems "}"
#line 504 "DevilParser.y"
                                  { yylhs.value.as < std::vector<hgl::devil::BracePair> > () = std::move(yystack_[1].value.as < std::vector<hgl::devil::BracePair> > ()); }
#line 1495 "generated/DevilParser.cpp"
    break;

  case 77: // brace_elems: %empty
#line 508 "DevilParser.y"
                      { yylhs.value.as < std::vector<hgl::devil::BracePair> > () = std::vector<hgl::devil::BracePair>(); }
#line 1501 "generated/DevilParser.cpp"
    break;

  case 78: // brace_elems: brace_elem_list
#line 509 "DevilParser.y"
                      { yylhs.value.as < std::vector<hgl::devil::BracePair> > () = std::move(yystack_[0].value.as < std::vector<hgl::devil::BracePair> > ()); }
#line 1507 "generated/DevilParser.cpp"
    break;

  case 79: // brace_elem_list: brace_elem
#line 514 "DevilParser.y"
      {
          yylhs.value.as < std::vector<hgl::devil::BracePair> > () = std::vector<hgl::devil::BracePair>();
          yylhs.value.as < std::vector<hgl::devil::BracePair> > ().push_back(std::move(yystack_[0].value.as < hgl::devil::BracePair > ()));
      }
#line 1516 "generated/DevilParser.cpp"
    break;

  case 80: // brace_elem_list: brace_elem_list "," brace_elem
#line 519 "DevilParser.y"
      {
          yystack_[2].value.as < std::vector<hgl::devil::BracePair> > ().push_back(std::move(yystack_[0].value.as < hgl::devil::BracePair > ()));
          yylhs.value.as < std::vector<hgl::devil::BracePair> > () = std::move(yystack_[2].value.as < std::vector<hgl::devil::BracePair> > ());
      }
#line 1525 "generated/DevilParser.cpp"
    break;

  case 81: // brace_elem: expr
#line 526 "DevilParser.y"
                { hgl::devil::BracePair p; p.a=std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); yylhs.value.as < hgl::devil::BracePair > () = std::move(p); }
#line 1531 "generated/DevilParser.cpp"
    break;

  case 82: // brace_elem: map_pair
#line 527 "DevilParser.y"
                { yylhs.value.as < hgl::devil::BracePair > () = std::move(yystack_[0].value.as < hgl::devil::BracePair > ()); }
#line 1537 "generated/DevilParser.cpp"
    break;

  case 83: // map_pair: "{" expr "," expr "}"
#line 533 "DevilParser.y"
      {
          hgl::devil::BracePair p;
          p.a=std::move(yystack_[3].value.as < std::unique_ptr<hgl::devil::Expr> > ());
          p.b=std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ());
          yylhs.value.as < hgl::devil::BracePair > () = std::move(p);
      }
#line 1548 "generated/DevilParser.cpp"
    break;

  case 84: // map_pairs: map_pair
#line 543 "DevilParser.y"
      {
          yylhs.value.as < std::vector<hgl::devil::BracePair> > () = std::vector<hgl::devil::BracePair>();
          yylhs.value.as < std::vector<hgl::devil::BracePair> > ().push_back(std::move(yystack_[0].value.as < hgl::devil::BracePair > ()));
      }
#line 1557 "generated/DevilParser.cpp"
    break;

  case 85: // map_pairs: map_pairs "," map_pair
#line 548 "DevilParser.y"
      {
          yystack_[2].value.as < std::vector<hgl::devil::BracePair> > ().push_back(std::move(yystack_[0].value.as < hgl::devil::BracePair > ()));
          yylhs.value.as < std::vector<hgl::devil::BracePair> > () = std::move(yystack_[2].value.as < std::vector<hgl::devil::BracePair> > ());
      }
#line 1566 "generated/DevilParser.cpp"
    break;

  case 86: // expr_stmt: expr ";"
#line 556 "DevilParser.y"
      {
          /* 语句级表达式；顶层 AssignExpr 转为 AssignStmt（与 VM 字节码路径对齐） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeStmtFromExpr(yylhs.location, std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1575 "generated/DevilParser.cpp"
    break;

  case 87: // if_stmt: "if" "(" expr ")" stmt
#line 564 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location), nullptr);
      }
#line 1583 "generated/DevilParser.cpp"
    break;

  case 88: // if_stmt: "if" "(" expr ")" stmt "else" stmt
#line 568 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[2].location),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1593 "generated/DevilParser.cpp"
    break;

  case 89: // while_stmt: "while" "(" expr ")" stmt
#line 577 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeWhileStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1601 "generated/DevilParser.cpp"
    break;

  case 90: // do_stmt: "do" stmt "while" "(" expr ")" ";"
#line 584 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeDoWhileStmt(yylhs.location, drv->WrapInBlock(std::move(yystack_[5].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[5].location), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1609 "generated/DevilParser.cpp"
    break;

  case 91: // for_stmt: "for" "(" for_init ";" for_cond ";" for_post ")" stmt
#line 591 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForStmt(yylhs.location, std::move(yystack_[6].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1618 "generated/DevilParser.cpp"
    break;

  case 92: // for_init: %empty
#line 598 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = nullptr; }
#line 1624 "generated/DevilParser.cpp"
    break;

  case 93: // for_init: type "identifier" opt_init
#line 599 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForVarDecl(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), yystack_[1].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1630 "generated/DevilParser.cpp"
    break;

  case 94: // for_init: expr
#line 600 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeExprStmt(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1636 "generated/DevilParser.cpp"
    break;

  case 95: // for_cond: %empty
#line 604 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1642 "generated/DevilParser.cpp"
    break;

  case 96: // for_cond: expr
#line 605 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1648 "generated/DevilParser.cpp"
    break;

  case 97: // for_post: %empty
#line 609 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1654 "generated/DevilParser.cpp"
    break;

  case 98: // for_post: expr
#line 610 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1660 "generated/DevilParser.cpp"
    break;

  case 99: // switch_stmt: "switch" "(" expr ")" "{" case_seq "}"
#line 615 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeSwitchStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()));
      }
#line 1668 "generated/DevilParser.cpp"
    break;

  case 100: // case_seq: %empty
#line 621 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::make_unique<SwitchData>(); }
#line 1674 "generated/DevilParser.cpp"
    break;

  case 101: // case_seq: case_seq case_clause
#line 623 "DevilParser.y"
      {
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->cases.push_back(std::move(*yystack_[0].value.as < std::unique_ptr<SwitchCase> > ()));
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1683 "generated/DevilParser.cpp"
    break;

  case 102: // case_seq: case_seq default_clause
#line 628 "DevilParser.y"
      {
          if(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block)
          {
              drv->Error(yystack_[0].location, "duplicate default in switch");
              YYABORT;
          }
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1697 "generated/DevilParser.cpp"
    break;

  case 103: // case_clause: "case" expr ":" case_body
#line 641 "DevilParser.y"
      {
          auto sc = std::make_unique<SwitchCase>();
          sc->expr = std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ());
          sc->block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<SwitchCase> > () = std::move(sc);
      }
#line 1708 "generated/DevilParser.cpp"
    break;

  case 104: // default_clause: "default" ":" case_body
#line 651 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
      }
#line 1716 "generated/DevilParser.cpp"
    break;

  case 105: // case_body: stmt_seq
#line 657 "DevilParser.y"
                  { yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[0].value.as < hgl::devil::StmtSeq > ())); }
#line 1722 "generated/DevilParser.cpp"
    break;

  case 106: // return_stmt: "return" ";"
#line 662 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::unique_ptr<Expr>(nullptr));
      }
#line 1730 "generated/DevilParser.cpp"
    break;

  case 107: // return_stmt: "return" expr ";"
#line 666 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1738 "generated/DevilParser.cpp"
    break;

  case 108: // goto_stmt: "goto" ident_like ";"
#line 673 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeGotoStmt(yystack_[1].value.as < std::string > ());
      }
#line 1746 "generated/DevilParser.cpp"
    break;

  case 109: // break_stmt: "break" ";"
#line 679 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeBreakStmt(); }
#line 1752 "generated/DevilParser.cpp"
    break;

  case 110: // continue_stmt: "continue" ";"
#line 683 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeContinueStmt(); }
#line 1758 "generated/DevilParser.cpp"
    break;

  case 113: // type: "bool"
#line 694 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Bool,   "bool"); }
#line 1764 "generated/DevilParser.cpp"
    break;

  case 114: // type: "string"
#line 695 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::String, "string"); }
#line 1770 "generated/DevilParser.cpp"
    break;

  case 115: // type: "int"
#line 696 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int,    "int"); }
#line 1776 "generated/DevilParser.cpp"
    break;

  case 116: // type: "uint"
#line 697 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt,   "uint"); }
#line 1782 "generated/DevilParser.cpp"
    break;

  case 117: // type: "int8"
#line 698 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int8,   "int8"); }
#line 1788 "generated/DevilParser.cpp"
    break;

  case 118: // type: "uint8"
#line 699 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt8,  "uint8"); }
#line 1794 "generated/DevilParser.cpp"
    break;

  case 119: // type: "int16"
#line 700 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int16,  "int16"); }
#line 1800 "generated/DevilParser.cpp"
    break;

  case 120: // type: "uint16"
#line 701 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt16, "uint16"); }
#line 1806 "generated/DevilParser.cpp"
    break;

  case 121: // type: "int64"
#line 702 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int64,  "int64"); }
#line 1812 "generated/DevilParser.cpp"
    break;

  case 122: // type: "uint64"
#line 703 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt64, "uint64"); }
#line 1818 "generated/DevilParser.cpp"
    break;

  case 123: // type: "float"
#line 704 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Float,  "float"); }
#line 1824 "generated/DevilParser.cpp"
    break;

  case 124: // type: "double"
#line 705 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Double, "double"); }
#line 1830 "generated/DevilParser.cpp"
    break;

  case 125: // type: "enum type name"
#line 706 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Identifier, yystack_[0].value.as < std::string > ()); }
#line 1836 "generated/DevilParser.cpp"
    break;

  case 126: // type: "struct type name"
#line 707 "DevilParser.y"
                 { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Struct, yystack_[0].value.as < std::string > ()); }
#line 1842 "generated/DevilParser.cpp"
    break;

  case 127: // type: array_type
#line 708 "DevilParser.y"
                 { yylhs.value.as < hgl::devil::TypeSpec > () = std::move(yystack_[0].value.as < hgl::devil::TypeSpec > ()); }
#line 1848 "generated/DevilParser.cpp"
    break;

  case 128: // type: map_type
#line 709 "DevilParser.y"
                 { yylhs.value.as < hgl::devil::TypeSpec > () = std::move(yystack_[0].value.as < hgl::devil::TypeSpec > ()); }
#line 1854 "generated/DevilParser.cpp"
    break;

  case 129: // type: set_type
#line 710 "DevilParser.y"
                 { yylhs.value.as < hgl::devil::TypeSpec > () = std::move(yystack_[0].value.as < hgl::devil::TypeSpec > ()); }
#line 1860 "generated/DevilParser.cpp"
    break;

  case 130: // $@6: %empty
#line 717 "DevilParser.y"
                  { drv->generic_depth++; }
#line 1866 "generated/DevilParser.cpp"
    break;

  case 131: // array_type: "array" "<" $@6 type ">"
#line 718 "DevilParser.y"
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Array;
          ts.name="array";
          ts.args.push_back(std::move(yystack_[1].value.as < hgl::devil::TypeSpec > ()));
          yylhs.value.as < hgl::devil::TypeSpec > ()=std::move(ts);
      }
#line 1879 "generated/DevilParser.cpp"
    break;

  case 132: // $@7: %empty
#line 729 "DevilParser.y"
                { drv->generic_depth++; }
#line 1885 "generated/DevilParser.cpp"
    break;

  case 133: // map_type: "map" "<" $@7 type "," type ">"
#line 730 "DevilParser.y"
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Map;
          ts.name="map";
          ts.args.push_back(std::move(yystack_[3].value.as < hgl::devil::TypeSpec > ()));
          ts.args.push_back(std::move(yystack_[1].value.as < hgl::devil::TypeSpec > ()));
          yylhs.value.as < hgl::devil::TypeSpec > ()=std::move(ts);
      }
#line 1899 "generated/DevilParser.cpp"
    break;

  case 134: // $@8: %empty
#line 742 "DevilParser.y"
                { drv->generic_depth++; }
#line 1905 "generated/DevilParser.cpp"
    break;

  case 135: // set_type: "set" "<" $@8 type ">"
#line 743 "DevilParser.y"
      {
          drv->generic_depth--;
          TypeSpec ts;
          ts.raw=TokenType::Set;
          ts.name="set";
          ts.args.push_back(std::move(yystack_[1].value.as < hgl::devil::TypeSpec > ()));
          yylhs.value.as < hgl::devil::TypeSpec > ()=std::move(ts);
      }
#line 1918 "generated/DevilParser.cpp"
    break;

  case 136: // ftype: type
#line 754 "DevilParser.y"
      { yylhs.value.as < hgl::devil::TypeSpec > () = yystack_[0].value.as < hgl::devil::TypeSpec > (); }
#line 1924 "generated/DevilParser.cpp"
    break;

  case 137: // ftype: "void"
#line 755 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Void, "void"); }
#line 1930 "generated/DevilParser.cpp"
    break;

  case 138: // params: %empty
#line 761 "DevilParser.y"
                  { yylhs.value.as < hgl::devil::ParamList > () = ParamList(); }
#line 1936 "generated/DevilParser.cpp"
    break;

  case 139: // params: param_list
#line 762 "DevilParser.y"
      { yylhs.value.as < hgl::devil::ParamList > () = yystack_[0].value.as < hgl::devil::ParamList > (); }
#line 1942 "generated/DevilParser.cpp"
    break;

  case 140: // param_list: type "identifier"
#line 767 "DevilParser.y"
      {
          ParamList p;
          p.types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          p.names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(p);
      }
#line 1953 "generated/DevilParser.cpp"
    break;

  case 141: // param_list: param_list "," type "identifier"
#line 774 "DevilParser.y"
      {
          yystack_[3].value.as < hgl::devil::ParamList > ().types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          yystack_[3].value.as < hgl::devil::ParamList > ().names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(yystack_[3].value.as < hgl::devil::ParamList > ());
      }
#line 1963 "generated/DevilParser.cpp"
    break;

  case 142: // ident_like: "identifier"
#line 782 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1969 "generated/DevilParser.cpp"
    break;

  case 143: // ident_like: "enum type name"
#line 783 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1975 "generated/DevilParser.cpp"
    break;

  case 144: // struct_name: "identifier"
#line 789 "DevilParser.y"
                 { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1981 "generated/DevilParser.cpp"
    break;

  case 145: // struct_name: "enum type name"
#line 790 "DevilParser.y"
                 { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1987 "generated/DevilParser.cpp"
    break;

  case 146: // struct_name: "struct type name"
#line 791 "DevilParser.y"
                 { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1993 "generated/DevilParser.cpp"
    break;

  case 147: // expr: unary_expr
#line 797 "DevilParser.y"
                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1999 "generated/DevilParser.cpp"
    break;

  case 148: // expr: expr "||" expr
#line 798 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Or,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2005 "generated/DevilParser.cpp"
    break;

  case 149: // expr: expr "&&" expr
#line 799 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::And, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2011 "generated/DevilParser.cpp"
    break;

  case 150: // expr: expr "|" expr
#line 800 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitOr,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2017 "generated/DevilParser.cpp"
    break;

  case 151: // expr: expr "^" expr
#line 801 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitXor, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2023 "generated/DevilParser.cpp"
    break;

  case 152: // expr: expr "&" expr
#line 802 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Amp, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2029 "generated/DevilParser.cpp"
    break;

  case 153: // expr: expr "==" expr
#line 803 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Equal,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2035 "generated/DevilParser.cpp"
    break;

  case 154: // expr: expr "!=" expr
#line 804 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::NotEqual,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2041 "generated/DevilParser.cpp"
    break;

  case 155: // expr: expr "<" expr
#line 805 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2047 "generated/DevilParser.cpp"
    break;

  case 156: // expr: expr ">" expr
#line 806 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2053 "generated/DevilParser.cpp"
    break;

  case 157: // expr: expr "<=" expr
#line 807 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2059 "generated/DevilParser.cpp"
    break;

  case 158: // expr: expr ">=" expr
#line 808 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2065 "generated/DevilParser.cpp"
    break;

  case 159: // expr: expr "<<" expr
#line 809 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftLeft, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2071 "generated/DevilParser.cpp"
    break;

  case 160: // expr: expr ">>" expr
#line 810 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRight, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2077 "generated/DevilParser.cpp"
    break;

  case 161: // expr: expr ">>>" expr
#line 811 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRightArith, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2083 "generated/DevilParser.cpp"
    break;

  case 162: // expr: expr "+" expr
#line 812 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Plus,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2089 "generated/DevilParser.cpp"
    break;

  case 163: // expr: expr "-" expr
#line 813 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Minus, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2095 "generated/DevilParser.cpp"
    break;

  case 164: // expr: expr "*" expr
#line 814 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Star,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2101 "generated/DevilParser.cpp"
    break;

  case 165: // expr: expr "/" expr
#line 815 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Slash,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2107 "generated/DevilParser.cpp"
    break;

  case 166: // expr: expr "%" expr
#line 816 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Percent,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2113 "generated/DevilParser.cpp"
    break;

  case 167: // expr: "identifier" "=" expr
#line 818 "DevilParser.y"
      {
          /* 赋值是表达式：右结合，目标须为标识符 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeAssignExpr(yystack_[1].location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2122 "generated/DevilParser.cpp"
    break;

  case 168: // expr: dotted_name "." ident_like "=" expr
#line 823 "DevilParser.y"
      {
          /* 字段赋值 base.member = value（S3 单层）。 lookahead ASSIGN 时移进
             （优先于归约 dotted_name→primary），良性 shift/reduce，默认移进即所需。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeFieldAssignExpr(yystack_[3].location, yystack_[4].value.as < std::string > () + "." + yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2132 "generated/DevilParser.cpp"
    break;

  case 169: // expr: postfix_expr "[" expr "]" "=" expr
#line 829 "DevilParser.y"
      {
          /* C3：下标赋值 base[index] = value。ASSIGN 不在 follow(postfix_expr)
             （无 `expr ASSIGN` 规则），故 RBRACK 后 lookahead ASSIGN 确定移进，无冲突。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIndexAssignExpr(yylhs.location, std::move(yystack_[5].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[3].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2142 "generated/DevilParser.cpp"
    break;

  case 170: // postfix_expr: primary
#line 840 "DevilParser.y"
              { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 2148 "generated/DevilParser.cpp"
    break;

  case 171: // postfix_expr: postfix_expr "[" expr "]"
#line 842 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIndexExpr(yylhs.location, std::move(yystack_[3].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2156 "generated/DevilParser.cpp"
    break;

  case 172: // unary_expr: postfix_expr
#line 848 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 2162 "generated/DevilParser.cpp"
    break;

  case 173: // unary_expr: "-" unary_expr
#line 849 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Minus, std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2168 "generated/DevilParser.cpp"
    break;

  case 174: // unary_expr: "+" unary_expr
#line 850 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Plus,  std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2174 "generated/DevilParser.cpp"
    break;

  case 175: // unary_expr: "!" unary_expr
#line 851 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Not,   std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2180 "generated/DevilParser.cpp"
    break;

  case 176: // unary_expr: "~" unary_expr
#line 852 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::BitNot, std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 2186 "generated/DevilParser.cpp"
    break;

  case 177: // primary: "integer constant"
#line 856 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIntLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2192 "generated/DevilParser.cpp"
    break;

  case 178: // primary: "bit constant"
#line 857 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeHexLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2198 "generated/DevilParser.cpp"
    break;

  case 179: // primary: "int64 constant"
#line 858 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeInt64Literal(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2204 "generated/DevilParser.cpp"
    break;

  case 180: // primary: "uint64 constant"
#line 859 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUInt64Literal(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2210 "generated/DevilParser.cpp"
    break;

  case 181: // primary: "float constant"
#line 860 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeFloatLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2216 "generated/DevilParser.cpp"
    break;

  case 182: // primary: "double constant"
#line 861 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeDoubleLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 2222 "generated/DevilParser.cpp"
    break;

  case 183: // primary: "string constant"
#line 862 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 2228 "generated/DevilParser.cpp"
    break;

  case 184: // primary: "heredoc string"
#line 863 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 2234 "generated/DevilParser.cpp"
    break;

  case 185: // primary: "character constant"
#line 864 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCharLiteral(yystack_[0].value.as < int > ()); }
#line 2240 "generated/DevilParser.cpp"
    break;

  case 186: // primary: "true"
#line 865 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(true); }
#line 2246 "generated/DevilParser.cpp"
    break;

  case 187: // primary: "false"
#line 866 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(false); }
#line 2252 "generated/DevilParser.cpp"
    break;

  case 188: // primary: dotted_name
#line 868 "DevilParser.y"
      {
          /* 1 段=标识符；2 段=枚举成员 E.V；3+ 段=错误 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakePathExpr(yylhs.location, yystack_[0].value.as < std::string > ());
      }
#line 2261 "generated/DevilParser.cpp"
    break;

  case 189: // primary: dotted_name "(" args ")"
#line 873 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCallExpr(yylhs.location, yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2269 "generated/DevilParser.cpp"
    break;

  case 190: // primary: "struct type name" "(" args ")"
#line 877 "DevilParser.y"
      {
          /* 位置构造 TypeName(a,b,c)：按字段声明顺序 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStructInitExpr(yylhs.location, yystack_[3].value.as < std::string > (), false, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2278 "generated/DevilParser.cpp"
    break;

  case 191: // primary: "struct type name" "{" args "}"
#line 882 "DevilParser.y"
      {
          /* 聚合构造 TypeName{a,b,c}：按字段声明顺序 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStructInitExpr(yylhs.location, yystack_[3].value.as < std::string > (), true, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2287 "generated/DevilParser.cpp"
    break;

  case 192: // primary: array_type "(" args ")"
#line 887 "DevilParser.y"
      {
          /* C3：定长零初始化 array<T>(n)。LPAREN ∉ follow(type)，故 array_type 后
             lookahead LPAREN 移进构造路径（而非归约为 type），无冲突。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeContainerInitExpr(yylhs.location, std::move(yystack_[3].value.as < hgl::devil::TypeSpec > ()), false, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2297 "generated/DevilParser.cpp"
    break;

  case 193: // primary: array_type "{" args "}"
#line 893 "DevilParser.y"
      {
          /* C3：聚合构造 array<T>{a,b,c}。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeContainerInitExpr(yylhs.location, std::move(yystack_[3].value.as < hgl::devil::TypeSpec > ()), true, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2306 "generated/DevilParser.cpp"
    break;

  case 194: // primary: map_type "{" map_pairs "}"
#line 898 "DevilParser.y"
      {
          /* F1：定类型 map 字面量 map<K,V>{{k,v},...}。摊平成交错 args[k0,v0,k1,v1,...]
             以复用 ContainerInitExpr，构建器无需新增节点类型。 */
          std::vector<std::unique_ptr<hgl::devil::Expr>> flat;
          flat.reserve(yystack_[1].value.as < std::vector<hgl::devil::BracePair> > ().size()*2);
          for(auto &p:yystack_[1].value.as < std::vector<hgl::devil::BracePair> > ())
          {
              flat.push_back(std::move(p.a));
              flat.push_back(std::move(p.b));
          }
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeContainerInitExpr(yylhs.location, std::move(yystack_[3].value.as < hgl::devil::TypeSpec > ()), true, std::move(flat));
      }
#line 2323 "generated/DevilParser.cpp"
    break;

  case 195: // primary: set_type "{" args "}"
#line 911 "DevilParser.y"
      {
          /* F1：定类型 set 字面量 set<T>{a,b,c}。 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeContainerInitExpr(yylhs.location, std::move(yystack_[3].value.as < hgl::devil::TypeSpec > ()), true, std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2332 "generated/DevilParser.cpp"
    break;

  case 196: // primary: dotted_name "::" ident_like "(" args ")"
#line 916 "DevilParser.y"
      {
          /* 限定调用 pkg::func(...) */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedCallExpr(yylhs.location, yystack_[5].value.as < std::string > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 2341 "generated/DevilParser.cpp"
    break;

  case 197: // primary: dotted_name "::" ident_like "." ident_like
#line 921 "DevilParser.y"
      {
          /* 限定枚举成员 pkg::Enum.member */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedEnumRefExpr(yylhs.location, yystack_[4].value.as < std::string > (), yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 2350 "generated/DevilParser.cpp"
    break;

  case 198: // primary: dotted_name "::" ident_like
#line 926 "DevilParser.y"
      {
          /* 限定标识符 pkg::name（全局量在后续阶段支持） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedIdentExpr(yylhs.location, yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 2359 "generated/DevilParser.cpp"
    break;

  case 199: // primary: "(" expr ")"
#line 931 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ());
      }
#line 2367 "generated/DevilParser.cpp"
    break;

  case 200: // primary: "(" type ")" unary_expr
#line 935 "DevilParser.y"
      {
          drv->WarnCast(yystack_[3].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2376 "generated/DevilParser.cpp"
    break;

  case 201: // primary: "cast" "(" type "," expr ")"
#line 940 "DevilParser.y"
      {
          drv->WarnCast(yystack_[5].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 2385 "generated/DevilParser.cpp"
    break;

  case 202: // args: %empty
#line 947 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::vector<std::unique_ptr<hgl::devil::Expr>>(); }
#line 2391 "generated/DevilParser.cpp"
    break;

  case 203: // args: arg_list
#line 948 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[0].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()); }
#line 2397 "generated/DevilParser.cpp"
    break;

  case 204: // arg_list: expr
#line 953 "DevilParser.y"
      {
          std::vector<std::unique_ptr<hgl::devil::Expr>> v;
          v.push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(v);
      }
#line 2407 "generated/DevilParser.cpp"
    break;

  case 205: // arg_list: arg_list "," expr
#line 959 "DevilParser.y"
      {
          yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ().push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ());
      }
#line 2416 "generated/DevilParser.cpp"
    break;


#line 2420 "generated/DevilParser.cpp"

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


  const short DevilParser::yypact_ninf_ = -301;

  const signed char DevilParser::yytable_ninf_ = -126;

  const short
  DevilParser::yypact_[] =
  {
     -67,    23,    36,  -301,  -301,  -301,     0,  -301,  -301,   -60,
      23,  -301,    23,  -301,     5,  -301,    21,  -301,  -301,   337,
    -301,   337,  -301,  -301,    23,    91,  -301,  -301,  -301,  -301,
    -301,  -301,  -301,  -301,  -301,  -301,  -301,  -301,  -301,    28,
      33,    37,   371,  -301,  -301,  -301,  -301,  -301,  -301,  -301,
    -301,  -301,  -301,    84,  -301,    49,  -301,  -301,  -301,    53,
    -301,  -301,  -301,    94,   -11,    50,  -301,   467,   467,   467,
      54,   816,   467,    85,  -301,  -301,  -301,   467,   100,    95,
     116,   467,   122,    62,  -301,  -301,  -301,  -301,  -301,  -301,
    -301,  -301,  -301,   939,   939,   939,   939,   830,   721,    97,
    -301,  -301,    20,  -301,    67,    96,   109,  1472,   107,  -301,
    -301,   144,   110,   114,  -301,   115,   117,   467,  -301,   161,
    -301,   467,  -301,   119,  1034,  1034,  1034,    42,   127,  -301,
    -301,  -301,  -301,  1034,   118,   125,  -301,  -301,  1472,    17,
      62,   131,    67,    96,   109,  1179,   467,    23,    23,  1034,
    1034,  1034,   120,  1034,  1034,  1034,  1034,  1034,  1034,  1034,
    1034,  1034,  1034,  1034,  1034,  1034,  1034,  1034,  1034,  1034,
    1034,  1034,  1034,  1034,  -301,  -301,   467,    23,   138,  -301,
     139,   159,   147,  1472,  1472,   140,   148,   142,  1034,  1380,
    -301,   830,   939,  -301,   149,   175,    25,   171,   174,   173,
    -301,    -5,   176,   104,   104,  -301,  -301,  -301,   462,   462,
     211,   211,   211,   211,   135,   135,   135,   968,   628,   723,
     372,   749,  1117,   178,   228,   184,   188,  -301,   216,  -301,
    -301,  -301,  -301,  -301,  -301,  1034,  -301,  1148,  1034,  -301,
    -301,  1034,  1034,    23,  1034,  -301,  -301,  -301,   120,  -301,
    -301,   217,  -301,  -301,  -301,   138,    23,   183,  1472,  -301,
    1353,  1208,  1472,  -301,   192,  -301,  1034,   436,  -301,  -301,
    -301,  -301,   130,   -14,  -301,  -301,  -301,  -301,  1472,    63,
    -301,   194,   195,   626,   196,   197,   925,    23,   205,   206,
    -301,  -301,  -301,  -301,  -301,  -301,  -301,  -301,  -301,  -301,
    -301,  -301,  -301,  -301,  -301,  -301,   248,  1404,  -301,  -301,
      23,   138,  1034,  1034,  -301,  -301,   185,  -301,   721,  1034,
    -301,  1427,   209,  -301,  -301,   235,  -301,   236,  -301,  1237,
    1266,   531,   207,   214,   256,  1472,  1295,  -301,  -301,   218,
      23,   626,   626,  -301,  -301,  1034,  1034,   235,   213,  -301,
    -301,   199,  -301,  1324,   219,  1472,  -301,  -301,   626,   222,
    1034,    41,  -301,  -301,   221,  1472,  -301,  1034,   224,  -301,
    -301,   626,  1450,  -301,  -301,  -301,   626,  -301,  -301
  };

  const unsigned char
  DevilParser::yydefact_[] =
  {
       0,     0,     0,     4,   142,   143,     0,    20,     1,     7,
       0,     3,     0,     5,     9,    21,     0,    11,     8,     0,
       6,     0,   125,   126,     0,     0,   113,   114,   115,   116,
     117,   118,   119,   120,   123,   137,   124,   121,   122,     0,
       0,     0,     0,    10,    17,    16,    13,    14,    15,   136,
     127,   128,   129,     0,    12,     0,   144,   145,   146,     0,
     130,   132,   134,     0,    73,     0,    28,     0,     0,     0,
       0,     0,   138,     0,    26,    27,    24,    30,     0,     0,
       0,   138,   142,     0,   177,   178,   181,   182,   179,   180,
     183,   184,   185,     0,     0,     0,     0,    77,     0,     0,
     186,   187,   188,    75,     0,     0,     0,    74,   172,   147,
     170,     0,     0,   139,    18,     0,     0,    31,    32,     0,
     131,     0,   135,     0,     0,   202,   202,   188,   172,   174,
     173,   176,   175,     0,     0,    78,    79,    82,    81,   143,
     126,     0,   127,   128,   129,     0,     0,     0,     0,   202,
     202,   202,     0,   202,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   140,    22,     0,    35,   111,    33,
       0,     0,     0,   167,   204,     0,   203,     0,     0,     0,
      76,     0,     0,   199,     0,    21,   198,     0,     0,     0,
      84,     0,     0,   162,   163,   164,   165,   166,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   152,   150,   151,
     149,   148,     0,     0,     0,     0,    36,    37,    40,   112,
      29,    34,   133,    19,   191,     0,   190,     0,     0,    80,
     200,     0,     0,     0,   202,   189,   193,   192,     0,   194,
     195,   171,    50,    23,   141,   111,    39,     0,   205,   171,
       0,     0,   168,   197,     0,    85,     0,     0,    25,    38,
      42,    44,     0,    46,    41,    83,   201,   196,   169,   142,
      48,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      67,    56,    51,    55,    54,    60,    61,    62,    63,    64,
      65,    66,    68,    69,    70,    71,     0,     0,    43,    45,
       0,   111,     0,     0,    52,    58,     0,    57,    92,     0,
     106,     0,     0,   109,   110,    73,    86,     0,    59,     0,
       0,     0,     0,     0,     0,    94,     0,   107,   108,     0,
       0,     0,     0,    49,    53,     0,    95,    73,     0,    72,
      47,    87,    89,     0,     0,    96,    93,   100,     0,     0,
      97,     0,    88,    90,     0,    98,    99,     0,     0,   101,
     102,     0,     0,    52,    91,    52,   105,   104,   103
  };

  const short
  DevilParser::yypgoto_[] =
  {
    -301,  -301,  -301,  -301,  -301,  -301,  -301,  -301,  -301,   240,
    -301,  -301,    81,  -301,  -301,    98,  -301,  -301,  -301,  -301,
    -301,  -301,   151,  -301,  -301,    13,  -301,     7,  -301,  -301,
     -42,  -301,  -210,  -301,     8,  -301,  -300,  -301,  -301,  -301,
      86,  -149,  -301,  -301,  -301,  -301,  -301,  -301,  -301,  -301,
    -301,  -301,  -301,  -301,  -301,   -96,  -301,  -301,  -301,  -301,
    -251,     3,   -19,  -301,   -13,  -301,     9,  -301,   238,   200,
    -301,    -9,  -301,    47,   -82,   -77,  -301,  -116,  -301
  };

  const short
  DevilParser::yydefgoto_[] =
  {
       0,     2,     3,     9,    13,    14,    18,    19,    21,    43,
      44,    45,   102,    46,   223,   290,   115,    76,    48,    77,
     116,   117,   118,   225,   226,   227,   274,   253,   315,   267,
     376,   292,   344,   293,   317,   295,    73,   103,   134,   135,
     136,   137,   201,   296,   297,   298,   299,   300,   333,   354,
     364,   301,   361,   369,   370,   377,   302,   303,   304,   305,
     230,   306,   104,    67,   105,    68,   106,    69,    53,   112,
     113,     7,    59,   307,   108,   109,   110,   185,   186
  };

  const short
  DevilParser::yytable_[] =
  {
      50,    15,    50,   200,   268,    -2,    51,    10,    51,    71,
     187,   128,   128,   128,   128,    55,   129,   130,   131,   132,
    -125,    10,    49,    50,    49,   339,     4,     5,    52,    51,
      52,     1,   310,   197,   198,   199,     8,   202,    72,    12,
     248,   147,    10,   249,    11,    49,   243,   356,    50,    50,
      50,    52,    60,    50,    51,    51,    51,    61,    50,    51,
     328,    62,    50,    10,    51,    20,   148,  -125,    51,   149,
      78,    79,    80,   316,   244,   111,    52,    52,    52,   142,
     119,    52,     6,   124,   111,   143,    52,    64,   148,   366,
      52,   149,    65,    16,    56,    57,    58,    70,    50,   265,
      66,   141,    50,    81,    51,    17,   311,   144,    51,   125,
     128,   126,   367,   368,   150,   240,   151,    47,   107,    47,
     119,   156,   157,   158,   181,   120,    52,    50,   264,   114,
      52,   351,   352,    51,    74,    75,   308,   309,   195,   196,
     121,   122,   124,   152,   138,   145,   146,   174,   362,   194,
     154,   155,   156,   157,   158,    52,   153,    50,   173,   176,
     175,   374,   177,    51,   180,   178,   190,   133,   228,   182,
     191,   183,   184,   184,   127,   127,   127,   127,   188,   224,
     189,   192,   229,   231,   232,    52,     4,     5,   234,   270,
     271,   233,   236,   235,   241,   242,   184,   184,   184,   272,
     184,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,   216,   217,   218,   219,   220,   221,
     222,   245,   246,   247,   250,   252,   154,   155,   156,   157,
     158,   254,   255,   256,   263,   237,   257,   266,   138,   165,
     166,   167,   277,   312,   313,   318,   319,   228,   142,   323,
     324,   325,   332,   338,   143,    71,   345,   340,   346,   347,
     357,    54,   349,   360,   142,   358,   363,   373,   179,   269,
     143,   371,   331,   127,   291,   294,   144,   239,   322,   378,
      63,   123,   258,     0,     0,   260,     0,     0,   261,   262,
       0,   184,   144,     0,     0,     0,     0,     0,     0,   142,
       0,   327,     0,     0,     0,   143,     0,     0,     0,     0,
       0,     0,   142,   278,     0,     0,     0,     0,   143,     0,
       0,   334,   142,   142,     0,     0,     0,   144,   143,   143,
       0,   350,     0,   321,     0,     0,     0,     0,   273,   142,
     144,    22,    23,     0,     0,   143,     0,     0,     0,     0,
     144,   144,   142,     0,     0,     0,     0,   142,   143,   329,
     330,     0,     0,   143,     0,   335,   336,   144,     0,     0,
       0,     0,     0,     0,     0,    22,    23,     0,     0,     0,
     144,     0,     0,     0,     0,   144,     0,   154,   155,   156,
     157,   158,   353,   355,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,     0,   365,     0,     0,
      24,    25,     0,     0,   372,     0,     0,     0,     0,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,     0,     0,     0,    42,   279,
     139,   140,    84,    85,    86,    87,    88,    89,    90,    91,
      92,    93,    94,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,     0,
      95,    22,    23,     0,    96,     0,     0,   154,   155,   156,
     157,   158,     0,   252,   280,    98,   161,   162,   163,   164,
     165,   166,   167,     0,     0,     0,     0,     0,     0,     0,
      99,   281,     0,   282,   283,   284,   285,     0,     0,    24,
       0,   286,   287,   288,   289,   100,   101,     0,    26,    27,
      28,    29,    30,    31,    32,    33,    34,     0,    36,    37,
      38,    39,    40,    41,    82,   139,   140,    84,    85,    86,
      87,    88,    89,    90,    91,    92,    93,    94,     0,    26,
      27,    28,    29,    30,    31,    32,    33,    34,     0,    36,
      37,    38,    39,    40,    41,    95,     0,     0,     0,    96,
       0,     0,     0,     0,     0,     0,     0,     0,   314,   343,
      98,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    99,   281,     0,   282,   283,
     284,   285,     0,     0,    24,     0,   286,   287,   288,   289,
     100,   101,     0,    26,    27,    28,    29,    30,    31,    32,
      33,    34,     0,    36,    37,    38,    39,    40,    41,    82,
     139,   140,    84,    85,    86,    87,    88,    89,    90,    91,
      92,    93,    94,   154,   155,   156,   157,   158,     0,     0,
     159,   160,   161,   162,   163,   164,   165,   166,   167,   168,
      95,   170,     0,     0,    96,     0,     0,     0,     0,     0,
       0,     0,     0,   314,     0,    98,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      99,   281,     0,   282,   283,   284,   285,     0,     0,    24,
       0,   286,   287,   288,   289,   100,   101,     0,    26,    27,
      28,    29,    30,    31,    32,    33,    34,     0,    36,    37,
      38,    39,    40,    41,    82,   139,   140,    84,    85,    86,
      87,    88,    89,    90,    91,    92,    93,    94,   154,   155,
     156,   157,   158,     0,     0,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,    95,     0,     0,     0,    96,
       0,     0,     0,     0,   154,   155,   156,   157,   158,     0,
      98,   159,   160,   161,   162,   163,   164,   165,   166,   167,
     168,   169,   170,     0,   171,    99,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     100,   101,     0,    26,    27,    28,    29,    30,    31,    32,
      33,    34,     0,    36,    37,    38,    39,    40,    41,    82,
       5,    83,    84,    85,    86,    87,    88,    89,    90,    91,
      92,    93,    94,    82,     5,    83,    84,    85,    86,    87,
      88,    89,    90,    91,    92,    93,    94,     0,     0,     0,
      95,     0,     0,     0,    96,     0,     0,     0,     0,     0,
       0,     0,     0,    97,    95,    98,     0,     0,    96,     0,
       0,     0,     0,     0,     0,     0,     0,   133,     0,    98,
      99,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    99,   100,   101,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   100,
     101,    39,    40,    41,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    39,    40,    41,    82,     5,
      83,    84,    85,    86,    87,    88,    89,    90,    91,    92,
      93,    94,     4,     5,    83,    84,    85,    86,    87,    88,
      89,    90,    91,    92,    93,    94,     0,     0,     0,    95,
       0,     0,     0,    96,     0,     0,     0,     0,     0,   320,
       0,     0,     0,    95,    98,     0,     0,    96,     0,     0,
       0,     0,     0,   154,   155,   156,   157,   158,    98,    99,
     159,   160,   161,   162,   163,   164,   165,   166,   167,     0,
       0,     0,     0,    99,   100,   101,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   100,   101,
      39,    40,    41,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    39,    40,    41,    82,     5,    83,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    95,     0,
       0,     0,    96,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    98,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    99,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   100,   101,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    39,
      40,    41,   154,   155,   156,   157,   158,     0,     0,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   168,   169,
     170,     0,   171,   172,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   154,   155,   156,   157,   158,     0,   251,
     159,   160,   161,   162,   163,   164,   165,   166,   167,   168,
     169,   170,     0,   171,   172,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   154,   155,   156,   157,   158,     0,
     259,   159,   160,   161,   162,   163,   164,   165,   166,   167,
     168,   169,   170,     0,   171,   172,     0,     0,     0,     0,
       0,     0,     0,   154,   155,   156,   157,   158,     0,   193,
     159,   160,   161,   162,   163,   164,   165,   166,   167,   168,
     169,   170,     0,   171,   172,     0,     0,     0,     0,     0,
       0,     0,   154,   155,   156,   157,   158,     0,   276,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   168,   169,
     170,     0,   171,   172,     0,     0,     0,     0,     0,     0,
       0,   154,   155,   156,   157,   158,     0,   341,   159,   160,
     161,   162,   163,   164,   165,   166,   167,   168,   169,   170,
       0,   171,   172,     0,     0,     0,     0,     0,     0,     0,
     154,   155,   156,   157,   158,     0,   342,   159,   160,   161,
     162,   163,   164,   165,   166,   167,   168,   169,   170,     0,
     171,   172,     0,     0,     0,     0,     0,     0,     0,   154,
     155,   156,   157,   158,     0,   348,   159,   160,   161,   162,
     163,   164,   165,   166,   167,   168,   169,   170,     0,   171,
     172,     0,     0,     0,     0,     0,     0,     0,   154,   155,
     156,   157,   158,     0,   359,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,   169,   170,     0,   171,   172,
       0,     0,     0,     0,     0,   154,   155,   156,   157,   158,
       0,   275,   159,   160,   161,   162,   163,   164,   165,   166,
     167,   168,   169,   170,     0,   171,   172,     0,     0,   154,
     155,   156,   157,   158,     0,   238,   159,   160,   161,   162,
     163,   164,   165,   166,   167,   168,   169,   170,     0,   171,
     172,     0,   154,   155,   156,   157,   158,     0,   326,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   168,   169,
     170,     0,   171,   172,     0,   154,   155,   156,   157,   158,
       0,   337,   159,   160,   161,   162,   163,   164,   165,   166,
     167,   168,   169,   170,     0,   171,   172,   154,   155,   156,
     157,   158,     0,   375,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,     0,   171,   172
  };

  const short
  DevilParser::yycheck_[] =
  {
      19,    10,    21,   152,   255,     0,    19,    21,    21,    20,
     126,    93,    94,    95,    96,    24,    93,    94,    95,    96,
       3,    21,    19,    42,    21,   325,     3,     4,    19,    42,
      21,    98,    46,   149,   150,   151,     0,   153,    49,    99,
      45,    21,    21,    48,    44,    42,    21,   347,    67,    68,
      69,    42,    24,    72,    67,    68,    69,    24,    77,    72,
     311,    24,    81,    21,    77,    44,    46,    50,    81,    49,
      67,    68,    69,   283,    49,    72,    67,    68,    69,    98,
      77,    72,     1,    20,    81,    98,    77,     3,    46,    48,
      81,    49,    43,    12,     3,     4,     5,     3,   117,   248,
      47,    98,   121,    49,   117,   100,    43,    98,   121,    47,
     192,    49,    71,    72,    47,   192,    49,    19,    71,    21,
     117,    17,    18,    19,   121,    25,   117,   146,   244,    44,
     121,   341,   342,   146,    84,    85,     6,     7,   147,   148,
      45,    25,    20,    47,    97,    98,    49,     3,   358,   146,
      15,    16,    17,    18,    19,   146,    47,   176,    51,    45,
      50,   371,    47,   176,     3,    48,    48,    47,   177,    50,
      45,   124,   125,   126,    93,    94,    95,    96,    51,   176,
     133,    50,    44,    44,    25,   176,     3,     4,    48,     6,
       7,    44,    50,    45,    45,    20,   149,   150,   151,    16,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,   166,   167,   168,   169,   170,   171,   172,
     173,    50,    48,    50,    48,    47,    15,    16,    17,    18,
      19,     3,    48,    45,   243,   188,    20,    20,   191,    28,
      29,    30,    50,    49,    49,    49,    49,   256,   267,    44,
      44,     3,    67,    44,   267,    20,    49,    21,    44,     3,
      47,    21,    44,    44,   283,    66,    44,    43,   117,   256,
     283,    50,   314,   192,   267,   267,   267,   191,   287,   375,
      42,    81,   235,    -1,    -1,   238,    -1,    -1,   241,   242,
      -1,   244,   283,    -1,    -1,    -1,    -1,    -1,    -1,   318,
      -1,   310,    -1,    -1,    -1,   318,    -1,    -1,    -1,    -1,
      -1,    -1,   331,   266,    -1,    -1,    -1,    -1,   331,    -1,
      -1,   318,   341,   342,    -1,    -1,    -1,   318,   341,   342,
      -1,   340,    -1,   286,    -1,    -1,    -1,    -1,   257,   358,
     331,     4,     5,    -1,    -1,   358,    -1,    -1,    -1,    -1,
     341,   342,   371,    -1,    -1,    -1,    -1,   376,   371,   312,
     313,    -1,    -1,   376,    -1,   318,   319,   358,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     4,     5,    -1,    -1,    -1,
     371,    -1,    -1,    -1,    -1,   376,    -1,    15,    16,    17,
      18,    19,   345,   346,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    -1,   360,    -1,    -1,
      73,    74,    -1,    -1,   367,    -1,    -1,    -1,    -1,    82,
      83,    84,    85,    86,    87,    88,    89,    90,    91,    92,
      93,    94,    95,    96,    97,    -1,    -1,    -1,   101,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    82,    83,    84,    85,    86,    87,    88,
      89,    90,    91,    92,    93,    94,    95,    96,    97,    -1,
      34,     4,     5,    -1,    38,    -1,    -1,    15,    16,    17,
      18,    19,    -1,    47,    48,    49,    24,    25,    26,    27,
      28,    29,    30,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      64,    65,    -1,    67,    68,    69,    70,    -1,    -1,    73,
      -1,    75,    76,    77,    78,    79,    80,    -1,    82,    83,
      84,    85,    86,    87,    88,    89,    90,    -1,    92,    93,
      94,    95,    96,    97,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    -1,    82,
      83,    84,    85,    86,    87,    88,    89,    90,    -1,    92,
      93,    94,    95,    96,    97,    34,    -1,    -1,    -1,    38,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,    48,
      49,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    64,    65,    -1,    67,    68,
      69,    70,    -1,    -1,    73,    -1,    75,    76,    77,    78,
      79,    80,    -1,    82,    83,    84,    85,    86,    87,    88,
      89,    90,    -1,    92,    93,    94,    95,    96,    97,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    15,    16,    17,    18,    19,    -1,    -1,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      34,    33,    -1,    -1,    38,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    47,    -1,    49,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      64,    65,    -1,    67,    68,    69,    70,    -1,    -1,    73,
      -1,    75,    76,    77,    78,    79,    80,    -1,    82,    83,
      84,    85,    86,    87,    88,    89,    90,    -1,    92,    93,
      94,    95,    96,    97,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    15,    16,
      17,    18,    19,    -1,    -1,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    34,    -1,    -1,    -1,    38,
      -1,    -1,    -1,    -1,    15,    16,    17,    18,    19,    -1,
      49,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    -1,    35,    64,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      79,    80,    -1,    82,    83,    84,    85,    86,    87,    88,
      89,    90,    -1,    92,    93,    94,    95,    96,    97,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    16,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    -1,    -1,    -1,
      34,    -1,    -1,    -1,    38,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    47,    34,    49,    -1,    -1,    38,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,    -1,    49,
      64,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    64,    79,    80,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    79,
      80,    95,    96,    97,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    95,    96,    97,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    -1,    -1,    -1,    34,
      -1,    -1,    -1,    38,    -1,    -1,    -1,    -1,    -1,    44,
      -1,    -1,    -1,    34,    49,    -1,    -1,    38,    -1,    -1,
      -1,    -1,    -1,    15,    16,    17,    18,    19,    49,    64,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    -1,
      -1,    -1,    -1,    64,    79,    80,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    79,    80,
      95,    96,    97,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    95,    96,    97,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    34,    -1,
      -1,    -1,    38,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    49,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    64,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    79,    80,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    95,
      96,    97,    15,    16,    17,    18,    19,    -1,    -1,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    -1,    35,    36,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    15,    16,    17,    18,    19,    -1,    52,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    -1,    35,    36,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    15,    16,    17,    18,    19,    -1,
      52,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    -1,    35,    36,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    15,    16,    17,    18,    19,    -1,    50,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    -1,    35,    36,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    15,    16,    17,    18,    19,    -1,    50,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    -1,    35,    36,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    15,    16,    17,    18,    19,    -1,    50,    22,    23,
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
      -1,    -1,    -1,    -1,    -1,    15,    16,    17,    18,    19,
      -1,    48,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    -1,    35,    36,    -1,    -1,    15,
      16,    17,    18,    19,    -1,    45,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    -1,    35,
      36,    -1,    15,    16,    17,    18,    19,    -1,    44,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    -1,    35,    36,    -1,    15,    16,    17,    18,    19,
      -1,    44,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    -1,    35,    36,    15,    16,    17,
      18,    19,    -1,    43,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    -1,    35,    36
  };

  const unsigned char
  DevilParser::yystos_[] =
  {
       0,    98,   114,   115,     3,     4,   125,   184,     0,   116,
      21,    44,    99,   117,   118,   184,   125,   100,   119,   120,
      44,   121,     4,     5,    73,    74,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    93,    94,    95,
      96,    97,   101,   122,   123,   124,   126,   128,   131,   174,
     175,   177,   179,   181,   122,   184,     3,     4,     5,   185,
      24,    24,    24,   181,     3,    43,    47,   176,   178,   180,
       3,    20,    49,   149,    84,    85,   130,   132,   174,   174,
     174,    49,     3,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    34,    38,    47,    49,    64,
      79,    80,   125,   150,   175,   177,   179,   186,   187,   188,
     189,   174,   182,   183,    44,   129,   133,   134,   135,   174,
      25,    45,    25,   182,    20,    47,    49,   125,   187,   188,
     188,   188,   188,    47,   151,   152,   153,   154,   186,     4,
       5,   174,   175,   177,   179,   186,    49,    21,    46,    49,
      47,    49,    47,    47,    15,    16,    17,    18,    19,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    35,    36,    51,     3,    50,    45,    47,    48,   135,
       3,   174,    50,   186,   186,   190,   191,   190,    51,   186,
      48,    45,    50,    50,   174,   184,   184,   190,   190,   190,
     154,   155,   190,   186,   186,   186,   186,   186,   186,   186,
     186,   186,   186,   186,   186,   186,   186,   186,   186,   186,
     186,   186,   186,   127,   174,   136,   137,   138,   184,    44,
     173,    44,    25,    44,    48,    45,    50,   186,    45,   153,
     188,    45,    20,    21,    49,    50,    48,    50,    45,    48,
      48,    52,    47,   140,     3,    48,    45,    20,   186,    52,
     186,   186,   186,   184,   190,   154,    20,   142,   173,   138,
       6,     7,    16,   125,   139,    48,    50,    50,   186,     3,
      48,    65,    67,    68,    69,    70,    75,    76,    77,    78,
     128,   140,   144,   146,   147,   148,   156,   157,   158,   159,
     160,   164,   169,   170,   171,   172,   174,   186,     6,     7,
      46,    43,    49,    49,    47,   141,   145,   147,    49,    49,
      44,   186,   184,    44,    44,     3,    44,   184,   173,   186,
     186,   143,    67,   161,   174,   186,   186,    44,    44,   149,
      21,    50,    50,    48,   145,    49,    44,     3,    50,    44,
     184,   145,   145,   186,   162,   186,   149,    47,    66,    50,
      44,   165,   145,    44,   163,   186,    48,    71,    72,   166,
     167,    50,   186,    43,   145,    43,   143,   168,   168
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
     147,   147,   148,   149,   149,   149,   150,   151,   151,   152,
     152,   153,   153,   154,   155,   155,   156,   157,   157,   158,
     159,   160,   161,   161,   161,   162,   162,   163,   163,   164,
     165,   165,   165,   166,   167,   168,   169,   169,   170,   171,
     172,   173,   173,   174,   174,   174,   174,   174,   174,   174,
     174,   174,   174,   174,   174,   174,   174,   174,   174,   174,
     176,   175,   178,   177,   180,   179,   181,   181,   182,   182,
     183,   183,   184,   184,   185,   185,   185,   186,   186,   186,
     186,   186,   186,   186,   186,   186,   186,   186,   186,   186,
     186,   186,   186,   186,   186,   186,   186,   186,   186,   186,
     187,   187,   188,   188,   188,   188,   188,   189,   189,   189,
     189,   189,   189,   189,   189,   189,   189,   189,   189,   189,
     189,   189,   189,   189,   189,   189,   189,   189,   189,   189,
     189,   189,   190,   190,   191,   191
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
       1,     1,     4,     0,     2,     2,     3,     0,     1,     1,
       3,     1,     1,     5,     1,     3,     2,     5,     7,     5,
       7,     9,     0,     3,     1,     0,     1,     0,     1,     7,
       0,     2,     2,     4,     3,     1,     2,     3,     3,     2,
       2,     0,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       0,     5,     0,     7,     0,     5,     1,     1,     0,     1,
       2,     4,     1,     1,     1,     1,     1,     1,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     5,     6,
       1,     4,     1,     2,     2,     2,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     4,
       4,     4,     4,     4,     4,     4,     6,     5,     3,     3,
       4,     6,     0,     1,     1,     3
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
  "brace_init", "brace_elems", "brace_elem_list", "brace_elem", "map_pair",
  "map_pairs", "expr_stmt", "if_stmt", "while_stmt", "do_stmt", "for_stmt",
  "for_init", "for_cond", "for_post", "switch_stmt", "case_seq",
  "case_clause", "default_clause", "case_body", "return_stmt", "goto_stmt",
  "break_stmt", "continue_stmt", "opt_semi", "type", "array_type", "$@6",
  "map_type", "$@7", "set_type", "$@8", "ftype", "params", "param_list",
  "ident_like", "struct_name", "expr", "postfix_expr", "unary_expr",
  "primary", "args", "arg_list", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const short
  DevilParser::yyrline_[] =
  {
       0,   204,   204,   208,   216,   217,   221,   229,   230,   234,
     234,   235,   235,   239,   240,   241,   242,   243,   250,   260,
     270,   271,   280,   279,   295,   294,   308,   309,   317,   316,
     330,   331,   335,   336,   340,   348,   349,   353,   354,   355,
     359,   365,   373,   378,   383,   388,   393,   407,   419,   426,
     433,   434,   442,   443,   451,   452,   453,   457,   458,   462,
     469,   470,   471,   472,   473,   474,   475,   476,   477,   478,
     479,   480,   484,   491,   492,   495,   504,   508,   509,   513,
     518,   526,   527,   532,   542,   547,   555,   563,   567,   576,
     583,   590,   598,   599,   600,   604,   605,   609,   610,   614,
     621,   622,   627,   640,   650,   657,   661,   665,   672,   679,
     683,   687,   688,   694,   695,   696,   697,   698,   699,   700,
     701,   702,   703,   704,   705,   706,   707,   708,   709,   710,
     717,   717,   729,   729,   742,   742,   754,   755,   761,   762,
     766,   773,   782,   783,   789,   790,   791,   797,   798,   799,
     800,   801,   802,   803,   804,   805,   806,   807,   808,   809,
     810,   811,   812,   813,   814,   815,   816,   817,   822,   828,
     840,   841,   848,   849,   850,   851,   852,   856,   857,   858,
     859,   860,   861,   862,   863,   864,   865,   866,   867,   872,
     876,   881,   886,   892,   897,   910,   915,   920,   925,   930,
     934,   939,   947,   948,   952,   958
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
#line 3399 "generated/DevilParser.cpp"

#line 965 "DevilParser.y"

