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
#line 85 "DevilParser.y"

    #include "DevilFrontend.h"

    /* flex 扫描器入口（prefix="devil_"）；生成解析器内的 yylex 调用经宏转接 */
    extern hgl::devil::DevilParser::symbol_type devil_lex(void *yyscanner,hgl::devil::DevilParseDriver *drv);
    #define yylex devil_lex

#line 49 "generated/DevilParser.cpp"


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
#line 147 "generated/DevilParser.cpp"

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
      case symbol_kind::S_ftype: // ftype
        value.YY_MOVE_OR_COPY< hgl::devil::TypeSpec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.YY_MOVE_OR_COPY< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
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
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.YY_MOVE_OR_COPY< std::unique_ptr<hgl::devil::Expr> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_enum_decl: // enum_decl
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
      case symbol_kind::S_ftype: // ftype
        value.move< hgl::devil::TypeSpec > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.move< int > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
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
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.move< std::unique_ptr<hgl::devil::Expr> > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_enum_decl: // enum_decl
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
      case symbol_kind::S_ftype: // ftype
        value.copy< hgl::devil::TypeSpec > (that.value);
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.copy< int > (that.value);
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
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
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.copy< std::unique_ptr<hgl::devil::Expr> > (that.value);
        break;

      case symbol_kind::S_enum_decl: // enum_decl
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
      case symbol_kind::S_ftype: // ftype
        value.move< hgl::devil::TypeSpec > (that.value);
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        value.move< int > (that.value);
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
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
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        value.move< std::unique_ptr<hgl::devil::Expr> > (that.value);
        break;

      case symbol_kind::S_enum_decl: // enum_decl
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
      case symbol_kind::S_ftype: // ftype
        yylhs.value.emplace< hgl::devil::TypeSpec > ();
        break;

      case symbol_kind::S_CHARCODE: // "character constant"
      case symbol_kind::S_enum_utype: // enum_utype
        yylhs.value.emplace< int > ();
        break;

      case symbol_kind::S_IDENT: // "identifier"
      case symbol_kind::S_ENUMTYPE: // "enum type name"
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
      case symbol_kind::S_unary_expr: // unary_expr
      case symbol_kind::S_primary: // primary
        yylhs.value.emplace< std::unique_ptr<hgl::devil::Expr> > ();
        break;

      case symbol_kind::S_enum_decl: // enum_decl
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
#line 187 "DevilParser.y"
      {
          if(!drv->SetPackage(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 985 "generated/DevilParser.cpp"
    break;

  case 6: // import_decl: "import" dotted_name ";"
#line 200 "DevilParser.y"
      {
          if(!drv->AddImport(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 994 "generated/DevilParser.cpp"
    break;

  case 9: // $@1: %empty
#line 212 "DevilParser.y"
      { drv->cur_visibility = DevilVisibility::Package; }
#line 1000 "generated/DevilParser.cpp"
    break;

  case 11: // $@2: %empty
#line 213 "DevilParser.y"
                { drv->cur_visibility = DevilVisibility::Public; }
#line 1006 "generated/DevilParser.cpp"
    break;

  case 14: // top_decl: enum_decl
#line 218 "DevilParser.y"
                  {}
#line 1012 "generated/DevilParser.cpp"
    break;

  case 16: // native_decl: "native" ftype "identifier" "(" params ")" ";"
#line 226 "DevilParser.y"
      {
          if(!drv->DeclareNative(yystack_[4].location, yystack_[5].value.as < hgl::devil::TypeSpec > (), yystack_[4].value.as < std::string > (), std::move(yystack_[2].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1021 "generated/DevilParser.cpp"
    break;

  case 17: // dotted_name: ident_like
#line 235 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1027 "generated/DevilParser.cpp"
    break;

  case 18: // dotted_name: dotted_name "." ident_like
#line 236 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + "." + yystack_[0].value.as < std::string > (); }
#line 1033 "generated/DevilParser.cpp"
    break;

  case 19: // $@3: %empty
#line 245 "DevilParser.y"
      {
          if(!drv->BeginFunc(yystack_[3].location, yystack_[4].value.as < hgl::devil::TypeSpec > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1042 "generated/DevilParser.cpp"
    break;

  case 20: // func_def: ftype "identifier" "(" params ")" $@3 top_block
#line 250 "DevilParser.y"
      {
          if(!drv->EndFunc(yystack_[0].location,std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ())))
              YYABORT;
      }
#line 1051 "generated/DevilParser.cpp"
    break;

  case 21: // $@4: %empty
#line 260 "DevilParser.y"
      {
          if(!drv->BeginEnum(yystack_[2].location, yystack_[2].value.as < std::string > (), static_cast<TokenType>(yystack_[0].value.as < int > ())))
              YYABORT;
      }
#line 1060 "generated/DevilParser.cpp"
    break;

  case 22: // enum_decl: "enum" ident_like ":" enum_utype $@4 "{" enum_items "}" opt_semi
#line 265 "DevilParser.y"
      {
          if(!drv->EndEnum(yystack_[8].location))
              YYABORT;
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeEnumDeclStmt();
      }
#line 1070 "generated/DevilParser.cpp"
    break;

  case 23: // enum_utype: "int"
#line 273 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::Int); }
#line 1076 "generated/DevilParser.cpp"
    break;

  case 24: // enum_utype: "uint"
#line 274 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::UInt); }
#line 1082 "generated/DevilParser.cpp"
    break;

  case 30: // enum_item: ident_like
#line 290 "DevilParser.y"
      {
          EnumValueSpec none;
          if(!drv->AddEnumItem(yylhs.location, yystack_[0].value.as < std::string > (), none))
              YYABORT;
      }
#line 1092 "generated/DevilParser.cpp"
    break;

  case 31: // enum_item: ident_like "=" enum_value
#line 296 "DevilParser.y"
      {
          if(!drv->AddEnumItem(yylhs.location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < hgl::devil::EnumValueSpec > ())))
              YYABORT;
      }
#line 1101 "generated/DevilParser.cpp"
    break;

  case 32: // enum_value: "integer constant"
#line 304 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1110 "generated/DevilParser.cpp"
    break;

  case 33: // enum_value: "-" "integer constant"
#line 309 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1119 "generated/DevilParser.cpp"
    break;

  case 34: // enum_value: "bit constant"
#line 314 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1128 "generated/DevilParser.cpp"
    break;

  case 35: // enum_value: "-" "bit constant"
#line 319 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1137 "generated/DevilParser.cpp"
    break;

  case 36: // enum_value: dotted_name
#line 324 "DevilParser.y"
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
#line 1155 "generated/DevilParser.cpp"
    break;

  case 37: // enum_value: dotted_name "::" ident_like "." ident_like
#line 338 "DevilParser.y"
      {
          if(!drv->CheckPackagePrefix(yystack_[4].location, yystack_[4].value.as < std::string > ()))
              YYABORT;
          EnumValueSpec v; v.kind=3; v.ref_enum=std::move(yystack_[2].value.as < std::string > ()); v.ref_value=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1166 "generated/DevilParser.cpp"
    break;

  case 38: // top_block: "{" top_stmt_seq "}"
#line 350 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1174 "generated/DevilParser.cpp"
    break;

  case 39: // block: "{" stmt_seq "}"
#line 357 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1182 "generated/DevilParser.cpp"
    break;

  case 40: // top_stmt_seq: %empty
#line 363 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1188 "generated/DevilParser.cpp"
    break;

  case 41: // top_stmt_seq: top_stmt_seq top_stmt
#line 365 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1197 "generated/DevilParser.cpp"
    break;

  case 42: // stmt_seq: %empty
#line 372 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1203 "generated/DevilParser.cpp"
    break;

  case 43: // stmt_seq: stmt_seq stmt
#line 374 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1212 "generated/DevilParser.cpp"
    break;

  case 44: // top_stmt: stmt_common
#line 381 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1218 "generated/DevilParser.cpp"
    break;

  case 45: // top_stmt: label_stmt
#line 382 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1224 "generated/DevilParser.cpp"
    break;

  case 46: // top_stmt: top_block
#line 383 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1230 "generated/DevilParser.cpp"
    break;

  case 47: // stmt: stmt_common
#line 387 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1236 "generated/DevilParser.cpp"
    break;

  case 48: // stmt: block
#line 388 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1242 "generated/DevilParser.cpp"
    break;

  case 49: // label_stmt: "identifier" ":" opt_semi
#line 393 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeLabelStmt(yystack_[2].value.as < std::string > ());
      }
#line 1250 "generated/DevilParser.cpp"
    break;

  case 50: // stmt_common: var_decl
#line 399 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1256 "generated/DevilParser.cpp"
    break;

  case 51: // stmt_common: expr_stmt
#line 400 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1262 "generated/DevilParser.cpp"
    break;

  case 52: // stmt_common: if_stmt
#line 401 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1268 "generated/DevilParser.cpp"
    break;

  case 53: // stmt_common: while_stmt
#line 402 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1274 "generated/DevilParser.cpp"
    break;

  case 54: // stmt_common: do_stmt
#line 403 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1280 "generated/DevilParser.cpp"
    break;

  case 55: // stmt_common: for_stmt
#line 404 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1286 "generated/DevilParser.cpp"
    break;

  case 56: // stmt_common: switch_stmt
#line 405 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1292 "generated/DevilParser.cpp"
    break;

  case 57: // stmt_common: enum_decl
#line 406 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1298 "generated/DevilParser.cpp"
    break;

  case 58: // stmt_common: return_stmt
#line 407 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1304 "generated/DevilParser.cpp"
    break;

  case 59: // stmt_common: goto_stmt
#line 408 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1310 "generated/DevilParser.cpp"
    break;

  case 60: // stmt_common: break_stmt
#line 409 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1316 "generated/DevilParser.cpp"
    break;

  case 61: // stmt_common: continue_stmt
#line 410 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1322 "generated/DevilParser.cpp"
    break;

  case 62: // var_decl: type "identifier" opt_init ";"
#line 415 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeVarDecl(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), yystack_[2].value.as < std::string > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1330 "generated/DevilParser.cpp"
    break;

  case 63: // opt_init: %empty
#line 421 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1336 "generated/DevilParser.cpp"
    break;

  case 64: // opt_init: "=" expr
#line 422 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1342 "generated/DevilParser.cpp"
    break;

  case 65: // expr_stmt: expr ";"
#line 427 "DevilParser.y"
      {
          /* 语句级表达式；顶层 AssignExpr 转为 AssignStmt（与 VM 字节码路径对齐） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeStmtFromExpr(yylhs.location, std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1351 "generated/DevilParser.cpp"
    break;

  case 66: // if_stmt: "if" "(" expr ")" stmt
#line 435 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location), nullptr);
      }
#line 1359 "generated/DevilParser.cpp"
    break;

  case 67: // if_stmt: "if" "(" expr ")" stmt "else" stmt
#line 439 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[2].location),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1369 "generated/DevilParser.cpp"
    break;

  case 68: // while_stmt: "while" "(" expr ")" stmt
#line 448 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeWhileStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1377 "generated/DevilParser.cpp"
    break;

  case 69: // do_stmt: "do" stmt "while" "(" expr ")" ";"
#line 455 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeDoWhileStmt(yylhs.location, drv->WrapInBlock(std::move(yystack_[5].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[5].location), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1385 "generated/DevilParser.cpp"
    break;

  case 70: // for_stmt: "for" "(" for_init ";" for_cond ";" for_post ")" stmt
#line 462 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForStmt(yylhs.location, std::move(yystack_[6].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1394 "generated/DevilParser.cpp"
    break;

  case 71: // for_init: %empty
#line 469 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = nullptr; }
#line 1400 "generated/DevilParser.cpp"
    break;

  case 72: // for_init: type "identifier" opt_init
#line 470 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForVarDecl(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), yystack_[1].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1406 "generated/DevilParser.cpp"
    break;

  case 73: // for_init: expr
#line 471 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeExprStmt(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1412 "generated/DevilParser.cpp"
    break;

  case 74: // for_cond: %empty
#line 475 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1418 "generated/DevilParser.cpp"
    break;

  case 75: // for_cond: expr
#line 476 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1424 "generated/DevilParser.cpp"
    break;

  case 76: // for_post: %empty
#line 480 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1430 "generated/DevilParser.cpp"
    break;

  case 77: // for_post: expr
#line 481 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1436 "generated/DevilParser.cpp"
    break;

  case 78: // switch_stmt: "switch" "(" expr ")" "{" case_seq "}"
#line 486 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeSwitchStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()));
      }
#line 1444 "generated/DevilParser.cpp"
    break;

  case 79: // case_seq: %empty
#line 492 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::make_unique<SwitchData>(); }
#line 1450 "generated/DevilParser.cpp"
    break;

  case 80: // case_seq: case_seq case_clause
#line 494 "DevilParser.y"
      {
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->cases.push_back(std::move(*yystack_[0].value.as < std::unique_ptr<SwitchCase> > ()));
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1459 "generated/DevilParser.cpp"
    break;

  case 81: // case_seq: case_seq default_clause
#line 499 "DevilParser.y"
      {
          if(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block)
          {
              drv->Error(yystack_[0].location, "duplicate default in switch");
              YYABORT;
          }
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1473 "generated/DevilParser.cpp"
    break;

  case 82: // case_clause: "case" expr ":" case_body
#line 512 "DevilParser.y"
      {
          auto sc = std::make_unique<SwitchCase>();
          sc->expr = std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ());
          sc->block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<SwitchCase> > () = std::move(sc);
      }
#line 1484 "generated/DevilParser.cpp"
    break;

  case 83: // default_clause: "default" ":" case_body
#line 522 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
      }
#line 1492 "generated/DevilParser.cpp"
    break;

  case 84: // case_body: stmt_seq
#line 528 "DevilParser.y"
                  { yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[0].value.as < hgl::devil::StmtSeq > ())); }
#line 1498 "generated/DevilParser.cpp"
    break;

  case 85: // return_stmt: "return" ";"
#line 533 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::unique_ptr<Expr>(nullptr));
      }
#line 1506 "generated/DevilParser.cpp"
    break;

  case 86: // return_stmt: "return" expr ";"
#line 537 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1514 "generated/DevilParser.cpp"
    break;

  case 87: // goto_stmt: "goto" ident_like ";"
#line 544 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeGotoStmt(yystack_[1].value.as < std::string > ());
      }
#line 1522 "generated/DevilParser.cpp"
    break;

  case 88: // break_stmt: "break" ";"
#line 550 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeBreakStmt(); }
#line 1528 "generated/DevilParser.cpp"
    break;

  case 89: // continue_stmt: "continue" ";"
#line 554 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeContinueStmt(); }
#line 1534 "generated/DevilParser.cpp"
    break;

  case 92: // type: "bool"
#line 565 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Bool,   "bool"); }
#line 1540 "generated/DevilParser.cpp"
    break;

  case 93: // type: "string"
#line 566 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::String, "string"); }
#line 1546 "generated/DevilParser.cpp"
    break;

  case 94: // type: "int"
#line 567 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int,    "int"); }
#line 1552 "generated/DevilParser.cpp"
    break;

  case 95: // type: "uint"
#line 568 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt,   "uint"); }
#line 1558 "generated/DevilParser.cpp"
    break;

  case 96: // type: "int8"
#line 569 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int8,   "int8"); }
#line 1564 "generated/DevilParser.cpp"
    break;

  case 97: // type: "uint8"
#line 570 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt8,  "uint8"); }
#line 1570 "generated/DevilParser.cpp"
    break;

  case 98: // type: "int16"
#line 571 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int16,  "int16"); }
#line 1576 "generated/DevilParser.cpp"
    break;

  case 99: // type: "uint16"
#line 572 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt16, "uint16"); }
#line 1582 "generated/DevilParser.cpp"
    break;

  case 100: // type: "int64"
#line 573 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int64,  "int64"); }
#line 1588 "generated/DevilParser.cpp"
    break;

  case 101: // type: "uint64"
#line 574 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt64, "uint64"); }
#line 1594 "generated/DevilParser.cpp"
    break;

  case 102: // type: "float"
#line 575 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Float,  "float"); }
#line 1600 "generated/DevilParser.cpp"
    break;

  case 103: // type: "double"
#line 576 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Double, "double"); }
#line 1606 "generated/DevilParser.cpp"
    break;

  case 104: // type: "enum type name"
#line 577 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Identifier, yystack_[0].value.as < std::string > ()); }
#line 1612 "generated/DevilParser.cpp"
    break;

  case 105: // ftype: type
#line 581 "DevilParser.y"
      { yylhs.value.as < hgl::devil::TypeSpec > () = yystack_[0].value.as < hgl::devil::TypeSpec > (); }
#line 1618 "generated/DevilParser.cpp"
    break;

  case 106: // ftype: "void"
#line 582 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Void, "void"); }
#line 1624 "generated/DevilParser.cpp"
    break;

  case 107: // params: %empty
#line 588 "DevilParser.y"
                  { yylhs.value.as < hgl::devil::ParamList > () = ParamList(); }
#line 1630 "generated/DevilParser.cpp"
    break;

  case 108: // params: param_list
#line 589 "DevilParser.y"
      { yylhs.value.as < hgl::devil::ParamList > () = yystack_[0].value.as < hgl::devil::ParamList > (); }
#line 1636 "generated/DevilParser.cpp"
    break;

  case 109: // param_list: type "identifier"
#line 594 "DevilParser.y"
      {
          ParamList p;
          p.types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          p.names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(p);
      }
#line 1647 "generated/DevilParser.cpp"
    break;

  case 110: // param_list: param_list "," type "identifier"
#line 601 "DevilParser.y"
      {
          yystack_[3].value.as < hgl::devil::ParamList > ().types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          yystack_[3].value.as < hgl::devil::ParamList > ().names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(yystack_[3].value.as < hgl::devil::ParamList > ());
      }
#line 1657 "generated/DevilParser.cpp"
    break;

  case 111: // ident_like: "identifier"
#line 609 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1663 "generated/DevilParser.cpp"
    break;

  case 112: // ident_like: "enum type name"
#line 610 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1669 "generated/DevilParser.cpp"
    break;

  case 113: // expr: unary_expr
#line 616 "DevilParser.y"
                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1675 "generated/DevilParser.cpp"
    break;

  case 114: // expr: expr "||" expr
#line 617 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Or,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1681 "generated/DevilParser.cpp"
    break;

  case 115: // expr: expr "&&" expr
#line 618 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::And, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1687 "generated/DevilParser.cpp"
    break;

  case 116: // expr: expr "|" expr
#line 619 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitOr,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1693 "generated/DevilParser.cpp"
    break;

  case 117: // expr: expr "^" expr
#line 620 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitXor, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1699 "generated/DevilParser.cpp"
    break;

  case 118: // expr: expr "&" expr
#line 621 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Amp, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1705 "generated/DevilParser.cpp"
    break;

  case 119: // expr: expr "==" expr
#line 622 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Equal,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1711 "generated/DevilParser.cpp"
    break;

  case 120: // expr: expr "!=" expr
#line 623 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::NotEqual,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1717 "generated/DevilParser.cpp"
    break;

  case 121: // expr: expr "<" expr
#line 624 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1723 "generated/DevilParser.cpp"
    break;

  case 122: // expr: expr ">" expr
#line 625 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1729 "generated/DevilParser.cpp"
    break;

  case 123: // expr: expr "<=" expr
#line 626 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1735 "generated/DevilParser.cpp"
    break;

  case 124: // expr: expr ">=" expr
#line 627 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1741 "generated/DevilParser.cpp"
    break;

  case 125: // expr: expr "<<" expr
#line 628 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftLeft, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1747 "generated/DevilParser.cpp"
    break;

  case 126: // expr: expr ">>" expr
#line 629 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRight, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1753 "generated/DevilParser.cpp"
    break;

  case 127: // expr: expr ">>>" expr
#line 630 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRightArith, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1759 "generated/DevilParser.cpp"
    break;

  case 128: // expr: expr "+" expr
#line 631 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Plus,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1765 "generated/DevilParser.cpp"
    break;

  case 129: // expr: expr "-" expr
#line 632 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Minus, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1771 "generated/DevilParser.cpp"
    break;

  case 130: // expr: expr "*" expr
#line 633 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Star,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1777 "generated/DevilParser.cpp"
    break;

  case 131: // expr: expr "/" expr
#line 634 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Slash,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1783 "generated/DevilParser.cpp"
    break;

  case 132: // expr: expr "%" expr
#line 635 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Percent,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1789 "generated/DevilParser.cpp"
    break;

  case 133: // expr: "identifier" "=" expr
#line 637 "DevilParser.y"
      {
          /* 赋值是表达式：右结合，目标须为标识符 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeAssignExpr(yystack_[1].location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1798 "generated/DevilParser.cpp"
    break;

  case 134: // unary_expr: primary
#line 644 "DevilParser.y"
              { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1804 "generated/DevilParser.cpp"
    break;

  case 135: // unary_expr: "-" unary_expr
#line 645 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Minus, std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1810 "generated/DevilParser.cpp"
    break;

  case 136: // unary_expr: "+" unary_expr
#line 646 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Plus,  std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1816 "generated/DevilParser.cpp"
    break;

  case 137: // unary_expr: "!" unary_expr
#line 647 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Not,   std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1822 "generated/DevilParser.cpp"
    break;

  case 138: // primary: "integer constant"
#line 651 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIntLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1828 "generated/DevilParser.cpp"
    break;

  case 139: // primary: "bit constant"
#line 652 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeHexLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1834 "generated/DevilParser.cpp"
    break;

  case 140: // primary: "int64 constant"
#line 653 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeInt64Literal(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1840 "generated/DevilParser.cpp"
    break;

  case 141: // primary: "uint64 constant"
#line 654 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUInt64Literal(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1846 "generated/DevilParser.cpp"
    break;

  case 142: // primary: "float constant"
#line 655 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeFloatLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1852 "generated/DevilParser.cpp"
    break;

  case 143: // primary: "double constant"
#line 656 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeDoubleLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1858 "generated/DevilParser.cpp"
    break;

  case 144: // primary: "string constant"
#line 657 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 1864 "generated/DevilParser.cpp"
    break;

  case 145: // primary: "heredoc string"
#line 658 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 1870 "generated/DevilParser.cpp"
    break;

  case 146: // primary: "character constant"
#line 659 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCharLiteral(yystack_[0].value.as < int > ()); }
#line 1876 "generated/DevilParser.cpp"
    break;

  case 147: // primary: "true"
#line 660 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(true); }
#line 1882 "generated/DevilParser.cpp"
    break;

  case 148: // primary: "false"
#line 661 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(false); }
#line 1888 "generated/DevilParser.cpp"
    break;

  case 149: // primary: dotted_name
#line 663 "DevilParser.y"
      {
          /* 1 段=标识符；2 段=枚举成员 E.V；3+ 段=错误 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakePathExpr(yylhs.location, yystack_[0].value.as < std::string > ());
      }
#line 1897 "generated/DevilParser.cpp"
    break;

  case 150: // primary: dotted_name "(" args ")"
#line 668 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCallExpr(yylhs.location, yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 1905 "generated/DevilParser.cpp"
    break;

  case 151: // primary: dotted_name "::" ident_like "(" args ")"
#line 672 "DevilParser.y"
      {
          /* 限定调用 pkg::func(...) */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedCallExpr(yylhs.location, yystack_[5].value.as < std::string > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 1914 "generated/DevilParser.cpp"
    break;

  case 152: // primary: dotted_name "::" ident_like "." ident_like
#line 677 "DevilParser.y"
      {
          /* 限定枚举成员 pkg::Enum.member */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedEnumRefExpr(yylhs.location, yystack_[4].value.as < std::string > (), yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 1923 "generated/DevilParser.cpp"
    break;

  case 153: // primary: dotted_name "::" ident_like
#line 682 "DevilParser.y"
      {
          /* 限定标识符 pkg::name（全局量在后续阶段支持） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedIdentExpr(yylhs.location, yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 1932 "generated/DevilParser.cpp"
    break;

  case 154: // primary: "(" expr ")"
#line 687 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ());
      }
#line 1940 "generated/DevilParser.cpp"
    break;

  case 155: // primary: "(" type ")" unary_expr
#line 691 "DevilParser.y"
      {
          drv->WarnCast(yystack_[3].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1949 "generated/DevilParser.cpp"
    break;

  case 156: // primary: "cast" "(" type "," expr ")"
#line 696 "DevilParser.y"
      {
          drv->WarnCast(yystack_[5].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1958 "generated/DevilParser.cpp"
    break;

  case 157: // args: %empty
#line 703 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::vector<std::unique_ptr<hgl::devil::Expr>>(); }
#line 1964 "generated/DevilParser.cpp"
    break;

  case 158: // args: arg_list
#line 704 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[0].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()); }
#line 1970 "generated/DevilParser.cpp"
    break;

  case 159: // arg_list: expr
#line 709 "DevilParser.y"
      {
          std::vector<std::unique_ptr<hgl::devil::Expr>> v;
          v.push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(v);
      }
#line 1980 "generated/DevilParser.cpp"
    break;

  case 160: // arg_list: arg_list "," expr
#line 715 "DevilParser.y"
      {
          yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ().push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ());
      }
#line 1989 "generated/DevilParser.cpp"
    break;


#line 1993 "generated/DevilParser.cpp"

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


  const signed char DevilParser::yypact_ninf_ = -106;

  const signed char DevilParser::yytable_ninf_ = -105;

  const short
  DevilParser::yypact_[] =
  {
     -76,    16,    24,  -106,  -106,  -106,    -2,  -106,  -106,   -63,
      16,  -106,    16,  -106,     2,  -106,     3,  -106,  -106,    29,
    -106,    29,  -106,    16,  -106,  -106,  -106,  -106,  -106,  -106,
    -106,  -106,  -106,  -106,  -106,  -106,  -106,   102,  -106,  -106,
    -106,  -106,  -106,    42,  -106,     8,    60,    40,   -23,    46,
     192,  -106,  -106,  -106,   192,    61,    49,    51,    53,    59,
    -106,  -106,   192,    16,    62,    76,   123,    80,    85,  -106,
     112,  -106,  -106,  -106,  -106,    90,    16,   194,   166,  -106,
    -106,  -106,  -106,  -106,    56,    -9,  -106,     6,     0,  -106,
    -106,  -106,  -106,  -106,  -106,  -106,  -106,  -106,   528,   528,
     528,  -106,   436,    86,    89,    93,   346,   100,   101,   452,
      16,    95,   116,  -106,  -106,    -5,  -106,  -106,  -106,  -106,
    -106,  -106,  -106,  -106,  -106,  -106,  -106,  -106,  -106,  -106,
    -106,  -106,   158,   744,  -106,  -106,  -106,  -106,    16,   541,
      90,  -106,  -106,  -106,   143,   114,   350,   192,   541,   541,
    -106,  -106,    99,  -106,   436,   541,  -106,   767,   124,  -106,
    -106,    16,   541,   147,   541,   541,   541,   541,   541,   541,
     541,   541,   541,   541,   541,   541,   541,   541,   541,   541,
     541,   541,   541,  -106,   175,   812,  -106,   528,  -106,   157,
     599,   628,   256,   154,   161,   202,   812,   657,  -106,  -106,
      -4,   812,   159,   162,   541,   164,    38,    38,  -106,  -106,
    -106,   129,   129,    75,    75,    75,    75,    12,    12,    12,
     454,   545,   874,   855,   834,    16,  -106,   541,   346,   346,
    -106,  -106,   541,   541,   147,   165,    16,   541,  -106,   541,
     812,  -106,  -106,   686,   145,  -106,   715,   173,   812,  -106,
    -106,  -106,   168,   812,  -106,   346,   176,   541,   -33,  -106,
    -106,  -106,   169,   812,  -106,   541,   178,  -106,  -106,   346,
     790,  -106,  -106,  -106,   346,  -106,  -106
  };

  const unsigned char
  DevilParser::yydefact_[] =
  {
       0,     0,     0,     4,   111,   112,     0,    17,     1,     7,
       0,     3,     0,     5,     9,    18,     0,    11,     8,     0,
       6,     0,   104,     0,    92,    93,    94,    95,    96,    97,
      98,    99,   102,   106,   103,   100,   101,     0,    10,    15,
      13,    14,   105,     0,    12,     0,     0,     0,     0,     0,
     107,    23,    24,    21,   107,     0,     0,   108,     0,     0,
     109,    19,     0,    25,     0,     0,     0,     0,    26,    27,
      30,    16,    40,    20,   110,    90,    29,     0,     0,    91,
      22,    28,    32,    34,     0,    36,    31,   111,   112,   138,
     139,   142,   143,   140,   141,   144,   145,   146,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   147,   148,   149,    57,    46,    41,    45,
      44,    50,    51,    52,    53,    54,    55,    56,    58,    59,
      60,    61,     0,     0,   113,   134,    33,    35,     0,     0,
      90,   136,   135,   137,   111,     0,     0,     0,     0,     0,
      42,    48,     0,    47,    71,     0,    85,     0,     0,    88,
      89,     0,   157,    63,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    65,     0,   133,    49,     0,   154,     0,
       0,     0,     0,     0,     0,     0,    73,     0,    86,    87,
     153,   159,     0,   158,     0,     0,   128,   129,   130,   131,
     132,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     118,   116,   117,   115,   114,     0,   155,     0,     0,     0,
      39,    43,     0,    74,    63,     0,     0,   157,   150,     0,
      64,    62,    37,     0,    66,    68,     0,     0,    75,    72,
      79,   152,     0,   160,   156,     0,     0,    76,     0,   151,
      67,    69,     0,    77,    78,     0,     0,    80,    81,     0,
       0,    42,    70,    42,    84,    83,    82
  };

  const short
  DevilParser::yypgoto_[] =
  {
    -106,  -106,  -106,  -106,  -106,  -106,  -106,  -106,  -106,   200,
    -106,     9,  -106,  -106,    13,  -106,  -106,  -106,  -106,   146,
    -106,   149,  -106,  -106,    73,  -106,  -105,  -106,   150,  -106,
      -3,  -106,  -106,  -106,  -106,  -106,  -106,  -106,  -106,  -106,
    -106,  -106,  -106,   -49,  -106,  -106,  -106,  -106,    96,   -15,
     188,   183,  -106,   -10,   -97,   -91,  -106,    18,  -106
  };

  const short
  DevilParser::yydefgoto_[] =
  {
       0,     2,     3,     9,    13,    14,    18,    19,    21,    38,
      39,   115,    40,    65,   116,    58,    53,    67,    68,    69,
      86,    73,   151,    78,   274,   118,   231,   119,   153,   121,
     205,   122,   123,   124,   125,   126,   194,   247,   262,   127,
     258,   267,   268,   275,   128,   129,   130,   131,    80,   132,
      43,    56,    57,     7,   133,   134,   135,   202,   203
  };

  const short
  DevilParser::yytable_[] =
  {
      15,   152,    -2,  -104,    42,   146,    42,   141,   142,   143,
       6,    10,   157,    45,   264,    10,   236,     1,    10,     4,
       5,    16,    42,    10,     8,   139,   164,   165,   166,   167,
     168,    12,    41,    22,    41,    55,   138,   265,   266,    55,
     161,    11,   185,   162,   237,    47,    20,    66,   140,  -104,
      48,   190,   191,    70,   166,   167,   168,   196,   197,    51,
      52,   136,   137,    49,    60,   201,    70,   206,   207,   208,
     209,   210,   211,   212,   213,   214,   215,   216,   217,   218,
     219,   220,   221,   222,   223,   224,    85,   145,    50,   164,
     165,   166,   167,   168,    54,    62,   226,    17,    61,    63,
     158,    23,   175,   176,   177,    71,    22,   240,    64,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    72,   244,   245,    37,    74,    75,   184,    76,
     243,    77,   189,    79,   147,   246,   248,   148,   159,   195,
     201,   149,   253,   164,   165,   166,   167,   168,   154,   155,
     260,   200,   171,   172,   173,   174,   175,   176,   177,   160,
     263,   163,   139,   187,   272,   193,   204,   199,   270,    87,
      88,    89,    90,    91,    92,    93,    94,    95,    96,    97,
      98,    99,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,   225,    22,     4,     5,    82,
      83,   227,   232,   100,   233,   234,   239,   241,   238,    84,
     255,   250,    72,   101,   102,   242,   257,   259,   269,   261,
     271,    44,    81,   192,   276,    46,   251,   117,   120,   103,
     104,   249,   105,   106,   107,   108,   186,    59,    23,   109,
     110,   111,   112,   113,   114,     0,    24,    25,    26,    27,
      28,    29,    30,    31,    32,   252,    34,    35,    36,   144,
      88,    89,    90,    91,    92,    93,    94,    95,    96,    97,
      98,    99,    24,    25,    26,    27,    28,    29,    30,    31,
      32,     0,    34,    35,    36,     0,     0,     0,     0,     0,
       0,     0,     0,   100,     0,     0,     0,     0,     0,     0,
       0,     0,   150,   230,   102,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   103,
     104,     0,   105,   106,   107,   108,     0,     0,    23,   109,
     110,   111,   112,   113,   114,     0,    24,    25,    26,    27,
      28,    29,    30,    31,    32,     0,    34,    35,    36,   144,
      88,    89,    90,    91,    92,    93,    94,    95,    96,    97,
      98,    99,     0,     0,   164,   165,   166,   167,   168,     0,
       0,   169,   170,   171,   172,   173,   174,   175,   176,   177,
     178,   179,   180,   100,   181,   182,     0,     0,     0,     0,
       0,     0,   150,     0,   102,     0,     0,     0,     0,   188,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   103,
     104,     0,   105,   106,   107,   108,     0,     0,    23,   109,
     110,   111,   112,   113,   114,     0,    24,    25,    26,    27,
      28,    29,    30,    31,    32,     0,    34,    35,    36,   144,
      88,    89,    90,    91,    92,    93,    94,    95,    96,    97,
      98,    99,     0,     0,     0,   144,     5,    89,    90,    91,
      92,    93,    94,    95,    96,    97,    98,    99,   164,   165,
     166,   167,   168,   100,     0,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   102,     0,     0,     0,     0,   100,
       0,     0,     0,     0,     0,   156,     0,     0,     0,   103,
     102,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   113,   114,   103,    24,    25,    26,    27,
      28,    29,    30,    31,    32,     0,    34,    35,    36,   113,
     114,     4,     5,    89,    90,    91,    92,    93,    94,    95,
      96,    97,    98,    99,   144,     5,    89,    90,    91,    92,
      93,    94,    95,    96,    97,    98,    99,     0,     0,   164,
     165,   166,   167,   168,     0,   100,   169,   170,   171,   172,
     173,   174,   175,   176,   177,   178,   102,   180,   100,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   102,
       0,   103,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   103,   113,   114,     0,     0,     0,
       0,     0,     0,   164,   165,   166,   167,   168,   113,   114,
     169,   170,   171,   172,   173,   174,   175,   176,   177,   178,
     179,   180,     0,   181,   182,     0,     0,     0,     0,     0,
       0,     0,   164,   165,   166,   167,   168,     0,   228,   169,
     170,   171,   172,   173,   174,   175,   176,   177,   178,   179,
     180,     0,   181,   182,     0,     0,     0,     0,     0,     0,
       0,   164,   165,   166,   167,   168,     0,   229,   169,   170,
     171,   172,   173,   174,   175,   176,   177,   178,   179,   180,
       0,   181,   182,     0,     0,     0,     0,     0,     0,     0,
     164,   165,   166,   167,   168,     0,   235,   169,   170,   171,
     172,   173,   174,   175,   176,   177,   178,   179,   180,     0,
     181,   182,     0,     0,     0,     0,     0,     0,     0,   164,
     165,   166,   167,   168,     0,   254,   169,   170,   171,   172,
     173,   174,   175,   176,   177,   178,   179,   180,     0,   181,
     182,     0,     0,     0,     0,     0,     0,     0,   164,   165,
     166,   167,   168,     0,   256,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   178,   179,   180,     0,   181,   182,
       0,   164,   165,   166,   167,   168,     0,   183,   169,   170,
     171,   172,   173,   174,   175,   176,   177,   178,   179,   180,
       0,   181,   182,     0,   164,   165,   166,   167,   168,     0,
     198,   169,   170,   171,   172,   173,   174,   175,   176,   177,
     178,   179,   180,     0,   181,   182,   164,   165,   166,   167,
     168,     0,   273,   169,   170,   171,   172,   173,   174,   175,
     176,   177,   178,   179,   180,     0,   181,   182,   164,   165,
     166,   167,   168,     0,     0,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   178,   179,   180,     0,   181,   164,
     165,   166,   167,   168,     0,     0,   169,   170,   171,   172,
     173,   174,   175,   176,   177,   178,   179,   180,   164,   165,
     166,   167,   168,     0,     0,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   178
  };

  const short
  DevilParser::yycheck_[] =
  {
      10,   106,     0,     3,    19,   102,    21,    98,    99,   100,
       1,    20,   109,    23,    47,    20,    20,    93,    20,     3,
       4,    12,    37,    20,     0,    19,    14,    15,    16,    17,
      18,    94,    19,     4,    21,    50,    45,    70,    71,    54,
      45,    43,   139,    48,    48,     3,    43,    62,    42,    49,
      42,   148,   149,    63,    16,    17,    18,   154,   155,    82,
      83,     5,     6,     3,     3,   162,    76,   164,   165,   166,
     167,   168,   169,   170,   171,   172,   173,   174,   175,   176,
     177,   178,   179,   180,   181,   182,    77,   102,    48,    14,
      15,    16,    17,    18,    48,    44,   187,    95,    49,    46,
     110,    72,    27,    28,    29,    43,     4,   204,    49,    80,
      81,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      91,    92,    46,   228,   229,    96,     3,    47,   138,    44,
     227,    19,   147,    43,    48,   232,   233,    48,    43,   154,
     237,    48,   239,    14,    15,    16,    17,    18,    48,    48,
     255,   161,    23,    24,    25,    26,    27,    28,    29,    43,
     257,     3,    19,    49,   269,    66,    19,    43,   265,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    80,    81,    82,    83,    84,    85,    86,    87,
      88,    89,    90,    91,    92,    20,     4,     3,     4,     5,
       6,    44,    48,    37,    43,     3,    44,    43,    49,    15,
      65,    46,    46,    47,    48,   225,    43,    49,    49,    43,
      42,    21,    76,   150,   273,    37,   236,    78,    78,    63,
      64,   234,    66,    67,    68,    69,   140,    54,    72,    73,
      74,    75,    76,    77,    78,    -1,    80,    81,    82,    83,
      84,    85,    86,    87,    88,   237,    90,    91,    92,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    80,    81,    82,    83,    84,    85,    86,    87,
      88,    -1,    90,    91,    92,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    37,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    46,    47,    48,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    63,
      64,    -1,    66,    67,    68,    69,    -1,    -1,    72,    73,
      74,    75,    76,    77,    78,    -1,    80,    81,    82,    83,
      84,    85,    86,    87,    88,    -1,    90,    91,    92,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    -1,    -1,    14,    15,    16,    17,    18,    -1,
      -1,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    37,    34,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    46,    -1,    48,    -1,    -1,    -1,    -1,    49,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    63,
      64,    -1,    66,    67,    68,    69,    -1,    -1,    72,    73,
      74,    75,    76,    77,    78,    -1,    80,    81,    82,    83,
      84,    85,    86,    87,    88,    -1,    90,    91,    92,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    -1,    -1,    -1,     3,     4,     5,     6,     7,
       8,     9,    10,    11,    12,    13,    14,    15,    14,    15,
      16,    17,    18,    37,    -1,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    48,    -1,    -1,    -1,    -1,    37,
      -1,    -1,    -1,    -1,    -1,    43,    -1,    -1,    -1,    63,
      48,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    63,    80,    81,    82,    83,
      84,    85,    86,    87,    88,    -1,    90,    91,    92,    77,
      78,     3,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    14,    15,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    -1,    -1,    14,
      15,    16,    17,    18,    -1,    37,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    48,    32,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      -1,    63,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    63,    77,    78,    -1,    -1,    -1,
      -1,    -1,    -1,    14,    15,    16,    17,    18,    77,    78,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    -1,    34,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    14,    15,    16,    17,    18,    -1,    49,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    -1,    34,    35,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    14,    15,    16,    17,    18,    -1,    49,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      -1,    34,    35,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      14,    15,    16,    17,    18,    -1,    49,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    -1,
      34,    35,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    14,
      15,    16,    17,    18,    -1,    49,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    -1,    34,
      35,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    14,    15,
      16,    17,    18,    -1,    49,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    -1,    34,    35,
      -1,    14,    15,    16,    17,    18,    -1,    43,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      -1,    34,    35,    -1,    14,    15,    16,    17,    18,    -1,
      43,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    -1,    34,    35,    14,    15,    16,    17,
      18,    -1,    42,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    -1,    34,    35,    14,    15,
      16,    17,    18,    -1,    -1,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    -1,    34,    14,
      15,    16,    17,    18,    -1,    -1,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    14,    15,
      16,    17,    18,    -1,    -1,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30
  };

  const unsigned char
  DevilParser::yystos_[] =
  {
       0,    93,   109,   110,     3,     4,   119,   161,     0,   111,
      20,    43,    94,   112,   113,   161,   119,    95,   114,   115,
      43,   116,     4,    72,    80,    81,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    96,   117,   118,
     120,   122,   157,   158,   117,   161,   158,     3,    42,     3,
      48,    82,    83,   124,    48,   157,   159,   160,   123,   159,
       3,    49,    44,    46,    49,   121,   157,   125,   126,   127,
     161,    43,    46,   129,     3,    47,    44,    19,   131,    43,
     156,   127,     5,     6,    15,   119,   128,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      37,    47,    48,    63,    64,    66,    67,    68,    69,    73,
      74,    75,    76,    77,    78,   119,   122,   129,   133,   135,
     136,   137,   139,   140,   141,   142,   143,   147,   152,   153,
     154,   155,   157,   162,   163,   164,     5,     6,    45,    19,
      42,   163,   163,   163,     3,   157,   162,    48,    48,    48,
      46,   130,   134,   136,    48,    48,    43,   162,   161,    43,
      43,    45,    48,     3,    14,    15,    16,    17,    18,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    34,    35,    43,   161,   162,   156,    49,    49,   157,
     162,   162,   132,    66,   144,   157,   162,   162,    43,    43,
     161,   162,   165,   166,    19,   138,   162,   162,   162,   162,
     162,   162,   162,   162,   162,   162,   162,   162,   162,   162,
     162,   162,   162,   162,   162,    20,   163,    44,    49,    49,
      47,   134,    48,    43,     3,    49,    20,    48,    49,    44,
     162,    43,   161,   162,   134,   134,   162,   145,   162,   138,
      46,   161,   165,   162,    49,    65,    49,    43,   148,    49,
     134,    43,   146,   162,    47,    70,    71,   149,   150,    49,
     162,    42,   134,    42,   132,   151,   151
  };

  const unsigned char
  DevilParser::yyr1_[] =
  {
       0,   108,   109,   110,   111,   111,   112,   113,   113,   115,
     114,   116,   114,   117,   117,   117,   118,   119,   119,   121,
     120,   123,   122,   124,   124,   125,   125,   126,   126,   126,
     127,   127,   128,   128,   128,   128,   128,   128,   129,   130,
     131,   131,   132,   132,   133,   133,   133,   134,   134,   135,
     136,   136,   136,   136,   136,   136,   136,   136,   136,   136,
     136,   136,   137,   138,   138,   139,   140,   140,   141,   142,
     143,   144,   144,   144,   145,   145,   146,   146,   147,   148,
     148,   148,   149,   150,   151,   152,   152,   153,   154,   155,
     156,   156,   157,   157,   157,   157,   157,   157,   157,   157,
     157,   157,   157,   157,   157,   158,   158,   159,   159,   160,
     160,   161,   161,   162,   162,   162,   162,   162,   162,   162,
     162,   162,   162,   162,   162,   162,   162,   162,   162,   162,
     162,   162,   162,   162,   163,   163,   163,   163,   164,   164,
     164,   164,   164,   164,   164,   164,   164,   164,   164,   164,
     164,   164,   164,   164,   164,   164,   164,   165,   165,   166,
     166
  };

  const signed char
  DevilParser::yyr2_[] =
  {
       0,     2,     3,     3,     0,     2,     3,     0,     2,     0,
       2,     0,     3,     1,     1,     1,     7,     1,     3,     0,
       7,     0,     9,     1,     1,     0,     1,     1,     3,     2,
       1,     3,     1,     2,     1,     2,     1,     5,     3,     3,
       0,     2,     0,     2,     1,     1,     1,     1,     1,     3,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     4,     0,     2,     2,     5,     7,     5,     7,
       9,     0,     3,     1,     0,     1,     0,     1,     7,     0,
       2,     2,     4,     3,     1,     2,     3,     3,     2,     2,
       0,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     0,     1,     2,
       4,     1,     1,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     1,     2,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       4,     6,     5,     3,     3,     4,     6,     0,     1,     1,
       3
  };


#if YYDEBUG || 1
  // YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
  // First, the terminals, then, starting at \a YYNTOKENS, nonterminals.
  const char*
  const DevilParser::yytname_[] =
  {
  "\"end of file\"", "error", "\"invalid token\"", "\"identifier\"",
  "\"enum type name\"", "\"integer constant\"", "\"bit constant\"",
  "\"float constant\"", "\"double constant\"", "\"int64 constant\"",
  "\"uint64 constant\"", "\"string constant\"", "\"heredoc string\"",
  "\"character constant\"", "\"+\"", "\"-\"", "\"*\"", "\"/\"", "\"%\"",
  "\"=\"", "\".\"", "\"==\"", "\"!=\"", "\"<\"", "\">\"", "\"<=\"",
  "\">=\"", "\"<<\"", "\">>\"", "\">>>\"", "\"&\"", "\"|\"", "\"^\"",
  "\"~\"", "\"&&\"", "\"||\"", "\"^^\"", "\"!\"", "\"++\"", "\"--\"",
  "\"?\"", "\"@\"", "\":\"", "\";\"", "\",\"", "\"::\"", "\"{\"", "\"}\"",
  "\"(\"", "\")\"", "\"[\"", "\"]\"", "\"+=\"", "\"-=\"", "\"*=\"",
  "\"/=\"", "\"%=\"", "\"|=\"", "\"&=\"", "\"^=\"", "\"<<=\"", "\">>=\"",
  "\">>>=\"", "\"cast\"", "\"if\"", "\"else\"", "\"while\"", "\"do\"",
  "\"for\"", "\"switch\"", "\"case\"", "\"default\"", "\"enum\"",
  "\"return\"", "\"goto\"", "\"break\"", "\"continue\"", "\"true\"",
  "\"false\"", "\"func\"", "\"bool\"", "\"string\"", "\"int\"", "\"uint\"",
  "\"int8\"", "\"uint8\"", "\"int16\"", "\"uint16\"", "\"float\"",
  "\"void\"", "\"double\"", "\"int64\"", "\"uint64\"", "\"package\"",
  "\"import\"", "\"public\"", "\"native\"", "\"const\"", "\"class\"",
  "\"interface\"", "\"private\"", "\"in\"", "\"inout\"", "\"out\"",
  "\"null\"", "NEG", "CASTP", "NOELSE", "$accept", "program",
  "package_decl", "import_list", "import_decl", "top_items", "top_item",
  "$@1", "$@2", "top_decl", "native_decl", "dotted_name", "func_def",
  "$@3", "enum_decl", "$@4", "enum_utype", "enum_items", "enum_item_list",
  "enum_item", "enum_value", "top_block", "block", "top_stmt_seq",
  "stmt_seq", "top_stmt", "stmt", "label_stmt", "stmt_common", "var_decl",
  "opt_init", "expr_stmt", "if_stmt", "while_stmt", "do_stmt", "for_stmt",
  "for_init", "for_cond", "for_post", "switch_stmt", "case_seq",
  "case_clause", "default_clause", "case_body", "return_stmt", "goto_stmt",
  "break_stmt", "continue_stmt", "opt_semi", "type", "ftype", "params",
  "param_list", "ident_like", "expr", "unary_expr", "primary", "args",
  "arg_list", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const short
  DevilParser::yyrline_[] =
  {
       0,   182,   182,   186,   194,   195,   199,   207,   208,   212,
     212,   213,   213,   217,   218,   219,   225,   235,   236,   245,
     244,   260,   259,   273,   274,   278,   279,   283,   284,   285,
     289,   295,   303,   308,   313,   318,   323,   337,   349,   356,
     363,   364,   372,   373,   381,   382,   383,   387,   388,   392,
     399,   400,   401,   402,   403,   404,   405,   406,   407,   408,
     409,   410,   414,   421,   422,   426,   434,   438,   447,   454,
     461,   469,   470,   471,   475,   476,   480,   481,   485,   492,
     493,   498,   511,   521,   528,   532,   536,   543,   550,   554,
     558,   559,   565,   566,   567,   568,   569,   570,   571,   572,
     573,   574,   575,   576,   577,   581,   582,   588,   589,   593,
     600,   609,   610,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   629,   630,   631,   632,
     633,   634,   635,   636,   644,   645,   646,   647,   651,   652,
     653,   654,   655,   656,   657,   658,   659,   660,   661,   662,
     667,   671,   676,   681,   686,   690,   695,   703,   704,   708,
     714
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
#line 2801 "generated/DevilParser.cpp"

#line 721 "DevilParser.y"

