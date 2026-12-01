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

  case 17: // global_var_decl: ftype "identifier" opt_init ";"
#line 228 "DevilParser.y"
      {
          if(!drv->DeclareGlobal(yystack_[2].location, yystack_[3].value.as < hgl::devil::TypeSpec > (), yystack_[2].value.as < std::string > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ())))
              YYABORT;
      }
#line 1021 "generated/DevilParser.cpp"
    break;

  case 18: // native_decl: "native" ftype "identifier" "(" params ")" ";"
#line 238 "DevilParser.y"
      {
          if(!drv->DeclareNative(yystack_[4].location, yystack_[5].value.as < hgl::devil::TypeSpec > (), yystack_[4].value.as < std::string > (), std::move(yystack_[2].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1030 "generated/DevilParser.cpp"
    break;

  case 19: // dotted_name: ident_like
#line 247 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1036 "generated/DevilParser.cpp"
    break;

  case 20: // dotted_name: dotted_name "." ident_like
#line 248 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + "." + yystack_[0].value.as < std::string > (); }
#line 1042 "generated/DevilParser.cpp"
    break;

  case 21: // $@3: %empty
#line 257 "DevilParser.y"
      {
          if(!drv->BeginFunc(yystack_[3].location, yystack_[4].value.as < hgl::devil::TypeSpec > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1051 "generated/DevilParser.cpp"
    break;

  case 22: // func_def: ftype "identifier" "(" params ")" $@3 top_block
#line 262 "DevilParser.y"
      {
          if(!drv->EndFunc(yystack_[0].location,std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ())))
              YYABORT;
      }
#line 1060 "generated/DevilParser.cpp"
    break;

  case 23: // $@4: %empty
#line 272 "DevilParser.y"
      {
          if(!drv->BeginEnum(yystack_[2].location, yystack_[2].value.as < std::string > (), static_cast<TokenType>(yystack_[0].value.as < int > ())))
              YYABORT;
      }
#line 1069 "generated/DevilParser.cpp"
    break;

  case 24: // enum_decl: "enum" ident_like ":" enum_utype $@4 "{" enum_items "}" opt_semi
#line 277 "DevilParser.y"
      {
          if(!drv->EndEnum(yystack_[8].location))
              YYABORT;
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeEnumDeclStmt();
      }
#line 1079 "generated/DevilParser.cpp"
    break;

  case 25: // enum_utype: "int"
#line 285 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::Int); }
#line 1085 "generated/DevilParser.cpp"
    break;

  case 26: // enum_utype: "uint"
#line 286 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::UInt); }
#line 1091 "generated/DevilParser.cpp"
    break;

  case 32: // enum_item: ident_like
#line 302 "DevilParser.y"
      {
          EnumValueSpec none;
          if(!drv->AddEnumItem(yylhs.location, yystack_[0].value.as < std::string > (), none))
              YYABORT;
      }
#line 1101 "generated/DevilParser.cpp"
    break;

  case 33: // enum_item: ident_like "=" enum_value
#line 308 "DevilParser.y"
      {
          if(!drv->AddEnumItem(yylhs.location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < hgl::devil::EnumValueSpec > ())))
              YYABORT;
      }
#line 1110 "generated/DevilParser.cpp"
    break;

  case 34: // enum_value: "integer constant"
#line 316 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1119 "generated/DevilParser.cpp"
    break;

  case 35: // enum_value: "-" "integer constant"
#line 321 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1128 "generated/DevilParser.cpp"
    break;

  case 36: // enum_value: "bit constant"
#line 326 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1137 "generated/DevilParser.cpp"
    break;

  case 37: // enum_value: "-" "bit constant"
#line 331 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1146 "generated/DevilParser.cpp"
    break;

  case 38: // enum_value: dotted_name
#line 336 "DevilParser.y"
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
#line 1164 "generated/DevilParser.cpp"
    break;

  case 39: // enum_value: dotted_name "::" ident_like "." ident_like
#line 350 "DevilParser.y"
      {
          if(!drv->CheckPackagePrefix(yystack_[4].location, yystack_[4].value.as < std::string > ()))
              YYABORT;
          EnumValueSpec v; v.kind=3; v.ref_enum=std::move(yystack_[2].value.as < std::string > ()); v.ref_value=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1175 "generated/DevilParser.cpp"
    break;

  case 40: // top_block: "{" top_stmt_seq "}"
#line 362 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1183 "generated/DevilParser.cpp"
    break;

  case 41: // block: "{" stmt_seq "}"
#line 369 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1191 "generated/DevilParser.cpp"
    break;

  case 42: // top_stmt_seq: %empty
#line 375 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1197 "generated/DevilParser.cpp"
    break;

  case 43: // top_stmt_seq: top_stmt_seq top_stmt
#line 377 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1206 "generated/DevilParser.cpp"
    break;

  case 44: // stmt_seq: %empty
#line 384 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1212 "generated/DevilParser.cpp"
    break;

  case 45: // stmt_seq: stmt_seq stmt
#line 386 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1221 "generated/DevilParser.cpp"
    break;

  case 46: // top_stmt: stmt_common
#line 393 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1227 "generated/DevilParser.cpp"
    break;

  case 47: // top_stmt: label_stmt
#line 394 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1233 "generated/DevilParser.cpp"
    break;

  case 48: // top_stmt: top_block
#line 395 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1239 "generated/DevilParser.cpp"
    break;

  case 49: // stmt: stmt_common
#line 399 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1245 "generated/DevilParser.cpp"
    break;

  case 50: // stmt: block
#line 400 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1251 "generated/DevilParser.cpp"
    break;

  case 51: // label_stmt: "identifier" ":" opt_semi
#line 405 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeLabelStmt(yystack_[2].value.as < std::string > ());
      }
#line 1259 "generated/DevilParser.cpp"
    break;

  case 52: // stmt_common: var_decl
#line 411 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1265 "generated/DevilParser.cpp"
    break;

  case 53: // stmt_common: expr_stmt
#line 412 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1271 "generated/DevilParser.cpp"
    break;

  case 54: // stmt_common: if_stmt
#line 413 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1277 "generated/DevilParser.cpp"
    break;

  case 55: // stmt_common: while_stmt
#line 414 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1283 "generated/DevilParser.cpp"
    break;

  case 56: // stmt_common: do_stmt
#line 415 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1289 "generated/DevilParser.cpp"
    break;

  case 57: // stmt_common: for_stmt
#line 416 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1295 "generated/DevilParser.cpp"
    break;

  case 58: // stmt_common: switch_stmt
#line 417 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1301 "generated/DevilParser.cpp"
    break;

  case 59: // stmt_common: enum_decl
#line 418 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1307 "generated/DevilParser.cpp"
    break;

  case 60: // stmt_common: return_stmt
#line 419 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1313 "generated/DevilParser.cpp"
    break;

  case 61: // stmt_common: goto_stmt
#line 420 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1319 "generated/DevilParser.cpp"
    break;

  case 62: // stmt_common: break_stmt
#line 421 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1325 "generated/DevilParser.cpp"
    break;

  case 63: // stmt_common: continue_stmt
#line 422 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1331 "generated/DevilParser.cpp"
    break;

  case 64: // var_decl: type "identifier" opt_init ";"
#line 427 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeVarDecl(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), yystack_[2].value.as < std::string > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1339 "generated/DevilParser.cpp"
    break;

  case 65: // opt_init: %empty
#line 433 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1345 "generated/DevilParser.cpp"
    break;

  case 66: // opt_init: "=" expr
#line 434 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1351 "generated/DevilParser.cpp"
    break;

  case 67: // expr_stmt: expr ";"
#line 439 "DevilParser.y"
      {
          /* 语句级表达式；顶层 AssignExpr 转为 AssignStmt（与 VM 字节码路径对齐） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeStmtFromExpr(yylhs.location, std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1360 "generated/DevilParser.cpp"
    break;

  case 68: // if_stmt: "if" "(" expr ")" stmt
#line 447 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location), nullptr);
      }
#line 1368 "generated/DevilParser.cpp"
    break;

  case 69: // if_stmt: "if" "(" expr ")" stmt "else" stmt
#line 451 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[2].location),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1378 "generated/DevilParser.cpp"
    break;

  case 70: // while_stmt: "while" "(" expr ")" stmt
#line 460 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeWhileStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1386 "generated/DevilParser.cpp"
    break;

  case 71: // do_stmt: "do" stmt "while" "(" expr ")" ";"
#line 467 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeDoWhileStmt(yylhs.location, drv->WrapInBlock(std::move(yystack_[5].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[5].location), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1394 "generated/DevilParser.cpp"
    break;

  case 72: // for_stmt: "for" "(" for_init ";" for_cond ";" for_post ")" stmt
#line 474 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForStmt(yylhs.location, std::move(yystack_[6].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1403 "generated/DevilParser.cpp"
    break;

  case 73: // for_init: %empty
#line 481 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = nullptr; }
#line 1409 "generated/DevilParser.cpp"
    break;

  case 74: // for_init: type "identifier" opt_init
#line 482 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForVarDecl(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), yystack_[1].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1415 "generated/DevilParser.cpp"
    break;

  case 75: // for_init: expr
#line 483 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeExprStmt(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1421 "generated/DevilParser.cpp"
    break;

  case 76: // for_cond: %empty
#line 487 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1427 "generated/DevilParser.cpp"
    break;

  case 77: // for_cond: expr
#line 488 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1433 "generated/DevilParser.cpp"
    break;

  case 78: // for_post: %empty
#line 492 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1439 "generated/DevilParser.cpp"
    break;

  case 79: // for_post: expr
#line 493 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1445 "generated/DevilParser.cpp"
    break;

  case 80: // switch_stmt: "switch" "(" expr ")" "{" case_seq "}"
#line 498 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeSwitchStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()));
      }
#line 1453 "generated/DevilParser.cpp"
    break;

  case 81: // case_seq: %empty
#line 504 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::make_unique<SwitchData>(); }
#line 1459 "generated/DevilParser.cpp"
    break;

  case 82: // case_seq: case_seq case_clause
#line 506 "DevilParser.y"
      {
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->cases.push_back(std::move(*yystack_[0].value.as < std::unique_ptr<SwitchCase> > ()));
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1468 "generated/DevilParser.cpp"
    break;

  case 83: // case_seq: case_seq default_clause
#line 511 "DevilParser.y"
      {
          if(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block)
          {
              drv->Error(yystack_[0].location, "duplicate default in switch");
              YYABORT;
          }
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1482 "generated/DevilParser.cpp"
    break;

  case 84: // case_clause: "case" expr ":" case_body
#line 524 "DevilParser.y"
      {
          auto sc = std::make_unique<SwitchCase>();
          sc->expr = std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ());
          sc->block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<SwitchCase> > () = std::move(sc);
      }
#line 1493 "generated/DevilParser.cpp"
    break;

  case 85: // default_clause: "default" ":" case_body
#line 534 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
      }
#line 1501 "generated/DevilParser.cpp"
    break;

  case 86: // case_body: stmt_seq
#line 540 "DevilParser.y"
                  { yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[0].value.as < hgl::devil::StmtSeq > ())); }
#line 1507 "generated/DevilParser.cpp"
    break;

  case 87: // return_stmt: "return" ";"
#line 545 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::unique_ptr<Expr>(nullptr));
      }
#line 1515 "generated/DevilParser.cpp"
    break;

  case 88: // return_stmt: "return" expr ";"
#line 549 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1523 "generated/DevilParser.cpp"
    break;

  case 89: // goto_stmt: "goto" ident_like ";"
#line 556 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeGotoStmt(yystack_[1].value.as < std::string > ());
      }
#line 1531 "generated/DevilParser.cpp"
    break;

  case 90: // break_stmt: "break" ";"
#line 562 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeBreakStmt(); }
#line 1537 "generated/DevilParser.cpp"
    break;

  case 91: // continue_stmt: "continue" ";"
#line 566 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeContinueStmt(); }
#line 1543 "generated/DevilParser.cpp"
    break;

  case 94: // type: "bool"
#line 577 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Bool,   "bool"); }
#line 1549 "generated/DevilParser.cpp"
    break;

  case 95: // type: "string"
#line 578 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::String, "string"); }
#line 1555 "generated/DevilParser.cpp"
    break;

  case 96: // type: "int"
#line 579 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int,    "int"); }
#line 1561 "generated/DevilParser.cpp"
    break;

  case 97: // type: "uint"
#line 580 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt,   "uint"); }
#line 1567 "generated/DevilParser.cpp"
    break;

  case 98: // type: "int8"
#line 581 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int8,   "int8"); }
#line 1573 "generated/DevilParser.cpp"
    break;

  case 99: // type: "uint8"
#line 582 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt8,  "uint8"); }
#line 1579 "generated/DevilParser.cpp"
    break;

  case 100: // type: "int16"
#line 583 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int16,  "int16"); }
#line 1585 "generated/DevilParser.cpp"
    break;

  case 101: // type: "uint16"
#line 584 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt16, "uint16"); }
#line 1591 "generated/DevilParser.cpp"
    break;

  case 102: // type: "int64"
#line 585 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int64,  "int64"); }
#line 1597 "generated/DevilParser.cpp"
    break;

  case 103: // type: "uint64"
#line 586 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt64, "uint64"); }
#line 1603 "generated/DevilParser.cpp"
    break;

  case 104: // type: "float"
#line 587 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Float,  "float"); }
#line 1609 "generated/DevilParser.cpp"
    break;

  case 105: // type: "double"
#line 588 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Double, "double"); }
#line 1615 "generated/DevilParser.cpp"
    break;

  case 106: // type: "enum type name"
#line 589 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Identifier, yystack_[0].value.as < std::string > ()); }
#line 1621 "generated/DevilParser.cpp"
    break;

  case 107: // ftype: type
#line 593 "DevilParser.y"
      { yylhs.value.as < hgl::devil::TypeSpec > () = yystack_[0].value.as < hgl::devil::TypeSpec > (); }
#line 1627 "generated/DevilParser.cpp"
    break;

  case 108: // ftype: "void"
#line 594 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Void, "void"); }
#line 1633 "generated/DevilParser.cpp"
    break;

  case 109: // params: %empty
#line 600 "DevilParser.y"
                  { yylhs.value.as < hgl::devil::ParamList > () = ParamList(); }
#line 1639 "generated/DevilParser.cpp"
    break;

  case 110: // params: param_list
#line 601 "DevilParser.y"
      { yylhs.value.as < hgl::devil::ParamList > () = yystack_[0].value.as < hgl::devil::ParamList > (); }
#line 1645 "generated/DevilParser.cpp"
    break;

  case 111: // param_list: type "identifier"
#line 606 "DevilParser.y"
      {
          ParamList p;
          p.types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          p.names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(p);
      }
#line 1656 "generated/DevilParser.cpp"
    break;

  case 112: // param_list: param_list "," type "identifier"
#line 613 "DevilParser.y"
      {
          yystack_[3].value.as < hgl::devil::ParamList > ().types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          yystack_[3].value.as < hgl::devil::ParamList > ().names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(yystack_[3].value.as < hgl::devil::ParamList > ());
      }
#line 1666 "generated/DevilParser.cpp"
    break;

  case 113: // ident_like: "identifier"
#line 621 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1672 "generated/DevilParser.cpp"
    break;

  case 114: // ident_like: "enum type name"
#line 622 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1678 "generated/DevilParser.cpp"
    break;

  case 115: // expr: unary_expr
#line 628 "DevilParser.y"
                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1684 "generated/DevilParser.cpp"
    break;

  case 116: // expr: expr "||" expr
#line 629 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Or,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1690 "generated/DevilParser.cpp"
    break;

  case 117: // expr: expr "&&" expr
#line 630 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::And, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1696 "generated/DevilParser.cpp"
    break;

  case 118: // expr: expr "|" expr
#line 631 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitOr,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1702 "generated/DevilParser.cpp"
    break;

  case 119: // expr: expr "^" expr
#line 632 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitXor, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1708 "generated/DevilParser.cpp"
    break;

  case 120: // expr: expr "&" expr
#line 633 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Amp, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1714 "generated/DevilParser.cpp"
    break;

  case 121: // expr: expr "==" expr
#line 634 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Equal,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1720 "generated/DevilParser.cpp"
    break;

  case 122: // expr: expr "!=" expr
#line 635 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::NotEqual,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1726 "generated/DevilParser.cpp"
    break;

  case 123: // expr: expr "<" expr
#line 636 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1732 "generated/DevilParser.cpp"
    break;

  case 124: // expr: expr ">" expr
#line 637 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1738 "generated/DevilParser.cpp"
    break;

  case 125: // expr: expr "<=" expr
#line 638 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1744 "generated/DevilParser.cpp"
    break;

  case 126: // expr: expr ">=" expr
#line 639 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1750 "generated/DevilParser.cpp"
    break;

  case 127: // expr: expr "<<" expr
#line 640 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftLeft, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1756 "generated/DevilParser.cpp"
    break;

  case 128: // expr: expr ">>" expr
#line 641 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRight, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1762 "generated/DevilParser.cpp"
    break;

  case 129: // expr: expr ">>>" expr
#line 642 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRightArith, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1768 "generated/DevilParser.cpp"
    break;

  case 130: // expr: expr "+" expr
#line 643 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Plus,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1774 "generated/DevilParser.cpp"
    break;

  case 131: // expr: expr "-" expr
#line 644 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Minus, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1780 "generated/DevilParser.cpp"
    break;

  case 132: // expr: expr "*" expr
#line 645 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Star,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1786 "generated/DevilParser.cpp"
    break;

  case 133: // expr: expr "/" expr
#line 646 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Slash,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1792 "generated/DevilParser.cpp"
    break;

  case 134: // expr: expr "%" expr
#line 647 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Percent,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1798 "generated/DevilParser.cpp"
    break;

  case 135: // expr: "identifier" "=" expr
#line 649 "DevilParser.y"
      {
          /* 赋值是表达式：右结合，目标须为标识符 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeAssignExpr(yystack_[1].location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1807 "generated/DevilParser.cpp"
    break;

  case 136: // unary_expr: primary
#line 656 "DevilParser.y"
              { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1813 "generated/DevilParser.cpp"
    break;

  case 137: // unary_expr: "-" unary_expr
#line 657 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Minus, std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1819 "generated/DevilParser.cpp"
    break;

  case 138: // unary_expr: "+" unary_expr
#line 658 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Plus,  std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1825 "generated/DevilParser.cpp"
    break;

  case 139: // unary_expr: "!" unary_expr
#line 659 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Not,   std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1831 "generated/DevilParser.cpp"
    break;

  case 140: // unary_expr: "~" unary_expr
#line 660 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::BitNot, std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1837 "generated/DevilParser.cpp"
    break;

  case 141: // primary: "integer constant"
#line 664 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIntLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1843 "generated/DevilParser.cpp"
    break;

  case 142: // primary: "bit constant"
#line 665 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeHexLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1849 "generated/DevilParser.cpp"
    break;

  case 143: // primary: "int64 constant"
#line 666 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeInt64Literal(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1855 "generated/DevilParser.cpp"
    break;

  case 144: // primary: "uint64 constant"
#line 667 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUInt64Literal(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1861 "generated/DevilParser.cpp"
    break;

  case 145: // primary: "float constant"
#line 668 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeFloatLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1867 "generated/DevilParser.cpp"
    break;

  case 146: // primary: "double constant"
#line 669 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeDoubleLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1873 "generated/DevilParser.cpp"
    break;

  case 147: // primary: "string constant"
#line 670 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 1879 "generated/DevilParser.cpp"
    break;

  case 148: // primary: "heredoc string"
#line 671 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 1885 "generated/DevilParser.cpp"
    break;

  case 149: // primary: "character constant"
#line 672 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCharLiteral(yystack_[0].value.as < int > ()); }
#line 1891 "generated/DevilParser.cpp"
    break;

  case 150: // primary: "true"
#line 673 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(true); }
#line 1897 "generated/DevilParser.cpp"
    break;

  case 151: // primary: "false"
#line 674 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(false); }
#line 1903 "generated/DevilParser.cpp"
    break;

  case 152: // primary: dotted_name
#line 676 "DevilParser.y"
      {
          /* 1 段=标识符；2 段=枚举成员 E.V；3+ 段=错误 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakePathExpr(yylhs.location, yystack_[0].value.as < std::string > ());
      }
#line 1912 "generated/DevilParser.cpp"
    break;

  case 153: // primary: dotted_name "(" args ")"
#line 681 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCallExpr(yylhs.location, yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 1920 "generated/DevilParser.cpp"
    break;

  case 154: // primary: dotted_name "::" ident_like "(" args ")"
#line 685 "DevilParser.y"
      {
          /* 限定调用 pkg::func(...) */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedCallExpr(yylhs.location, yystack_[5].value.as < std::string > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 1929 "generated/DevilParser.cpp"
    break;

  case 155: // primary: dotted_name "::" ident_like "." ident_like
#line 690 "DevilParser.y"
      {
          /* 限定枚举成员 pkg::Enum.member */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedEnumRefExpr(yylhs.location, yystack_[4].value.as < std::string > (), yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 1938 "generated/DevilParser.cpp"
    break;

  case 156: // primary: dotted_name "::" ident_like
#line 695 "DevilParser.y"
      {
          /* 限定标识符 pkg::name（全局量在后续阶段支持） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedIdentExpr(yylhs.location, yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 1947 "generated/DevilParser.cpp"
    break;

  case 157: // primary: "(" expr ")"
#line 700 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ());
      }
#line 1955 "generated/DevilParser.cpp"
    break;

  case 158: // primary: "(" type ")" unary_expr
#line 704 "DevilParser.y"
      {
          drv->WarnCast(yystack_[3].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1964 "generated/DevilParser.cpp"
    break;

  case 159: // primary: "cast" "(" type "," expr ")"
#line 709 "DevilParser.y"
      {
          drv->WarnCast(yystack_[5].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1973 "generated/DevilParser.cpp"
    break;

  case 160: // args: %empty
#line 716 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::vector<std::unique_ptr<hgl::devil::Expr>>(); }
#line 1979 "generated/DevilParser.cpp"
    break;

  case 161: // args: arg_list
#line 717 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[0].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()); }
#line 1985 "generated/DevilParser.cpp"
    break;

  case 162: // arg_list: expr
#line 722 "DevilParser.y"
      {
          std::vector<std::unique_ptr<hgl::devil::Expr>> v;
          v.push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(v);
      }
#line 1995 "generated/DevilParser.cpp"
    break;

  case 163: // arg_list: arg_list "," expr
#line 728 "DevilParser.y"
      {
          yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ().push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ());
      }
#line 2004 "generated/DevilParser.cpp"
    break;


#line 2008 "generated/DevilParser.cpp"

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


  const short DevilParser::yypact_ninf_ = -222;

  const signed char DevilParser::yytable_ninf_ = -107;

  const short
  DevilParser::yypact_[] =
  {
     -72,    24,    37,  -222,  -222,  -222,   -12,  -222,  -222,   -51,
      24,  -222,    24,  -222,     2,  -222,    58,  -222,  -222,   101,
    -222,   101,  -222,    24,  -222,  -222,  -222,  -222,  -222,  -222,
    -222,  -222,  -222,  -222,  -222,  -222,  -222,   170,  -222,  -222,
    -222,  -222,  -222,  -222,    69,  -222,    39,    79,   -16,   -41,
      35,   593,     8,    41,  -222,  -222,  -222,     8,    67,  -222,
    -222,  -222,  -222,  -222,  -222,  -222,  -222,  -222,   606,   606,
     606,   606,   501,    64,  -222,  -222,   -15,   906,  -222,  -222,
     110,    70,    77,  -222,    84,    82,   593,  -222,  -222,  -222,
    -222,    17,    83,   664,     8,    24,   593,   593,   593,   593,
     593,   593,   593,   593,   593,   593,   593,   593,   593,   593,
     593,   593,   593,   593,   593,   593,  -222,  -222,     8,    24,
      93,   906,   606,  -222,    91,   -14,   906,    88,    94,    -7,
      -7,  -222,  -222,  -222,   100,   100,   258,   258,   258,   258,
      59,    59,    59,   135,   323,   413,   200,   928,    95,   137,
      96,    98,  -222,   126,  -222,  -222,   593,    24,   593,  -222,
     593,  -222,  -222,  -222,   103,    24,    20,   693,  -222,    99,
     906,   231,  -222,  -222,  -222,  -222,  -222,    74,    -6,  -222,
    -222,  -222,    92,  -222,   106,   119,   411,   122,   127,   517,
      24,   133,   134,  -222,  -222,  -222,  -222,  -222,  -222,  -222,
    -222,  -222,  -222,  -222,  -222,  -222,  -222,  -222,  -222,   175,
     838,  -222,  -222,    24,   103,   593,   593,  -222,  -222,   113,
    -222,   501,   593,  -222,   861,   151,  -222,  -222,   176,  -222,
     180,  -222,   722,   751,   321,   148,   158,   199,   906,   780,
    -222,  -222,   161,    24,   411,   411,  -222,  -222,   593,   593,
     176,   159,  -222,  -222,   141,  -222,   809,   164,   906,  -222,
    -222,   411,   165,   593,    -3,  -222,  -222,   160,   906,  -222,
     593,   168,  -222,  -222,   411,   884,  -222,  -222,  -222,   411,
    -222,  -222
  };

  const unsigned char
  DevilParser::yydefact_[] =
  {
       0,     0,     0,     4,   113,   114,     0,    19,     1,     7,
       0,     3,     0,     5,     9,    20,     0,    11,     8,     0,
       6,     0,   106,     0,    94,    95,    96,    97,    98,    99,
     100,   101,   104,   108,   105,   102,   103,     0,    10,    16,
      15,    13,    14,   107,     0,    12,     0,     0,    65,     0,
       0,     0,   109,     0,    25,    26,    23,   109,   113,   141,
     142,   145,   146,   143,   144,   147,   148,   149,     0,     0,
       0,     0,     0,     0,   150,   151,   152,    66,   115,   136,
       0,     0,   110,    17,     0,     0,     0,   138,   137,   140,
     139,   114,     0,     0,     0,     0,   160,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   111,    21,     0,    27,
       0,   135,     0,   157,     0,   156,   162,     0,   161,   130,
     131,   132,   133,   134,   121,   122,   123,   124,   125,   126,
     127,   128,   129,   120,   118,   119,   117,   116,     0,     0,
       0,    28,    29,    32,    18,   158,     0,     0,   160,   153,
       0,    42,    22,   112,    92,    31,     0,     0,   155,     0,
     163,     0,    93,    24,    30,    34,    36,     0,    38,    33,
     159,   154,   113,    40,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    59,    48,    43,    47,    46,    52,    53,
      54,    55,    56,    57,    58,    60,    61,    62,    63,     0,
       0,    35,    37,     0,    92,     0,     0,    44,    50,     0,
      49,    73,     0,    87,     0,     0,    90,    91,    65,    67,
       0,    51,     0,     0,     0,     0,     0,     0,    75,     0,
      88,    89,     0,     0,     0,     0,    41,    45,     0,    76,
      65,     0,    64,    39,    68,    70,     0,     0,    77,    74,
      81,     0,     0,    78,     0,    69,    71,     0,    79,    80,
       0,     0,    82,    83,     0,     0,    44,    72,    44,    86,
      85,    84
  };

  const short
  DevilParser::yypgoto_[] =
  {
    -222,  -222,  -222,  -222,  -222,  -222,  -222,  -222,  -222,   190,
    -222,  -222,     3,  -222,  -222,    19,  -222,  -222,  -222,  -222,
      47,  -222,    48,  -222,  -222,    30,  -222,  -141,  -222,    78,
    -222,  -221,  -222,  -222,  -222,  -222,  -222,  -222,  -222,  -222,
    -222,  -222,  -222,  -222,   -30,  -222,  -222,  -222,  -222,    49,
      50,   228,   209,  -222,   -10,   -50,   -52,  -222,   109,  -222
  };

  const short
  DevilParser::yydefgoto_[] =
  {
       0,     2,     3,     9,    13,    14,    18,    19,    21,    38,
      39,    40,    76,    41,   148,   193,    84,    56,   150,   151,
     152,   179,   162,   218,   171,   279,   195,   247,   196,   220,
     198,    53,   199,   200,   201,   202,   203,   236,   257,   267,
     204,   264,   272,   273,   280,   205,   206,   207,   208,   173,
     209,    44,    81,    82,     7,   210,    78,    79,   127,   128
  };

  const short
  DevilParser::yytable_[] =
  {
      15,    77,    -2,    51,     6,    10,   157,   242,    10,    99,
     100,   101,    22,    46,    10,    16,    87,    88,    89,    90,
    -106,     1,    93,     4,     5,   175,   176,     4,     5,   259,
      95,    11,    52,    96,   158,   177,   121,     8,    42,   213,
      42,    54,    55,    12,   269,   219,   126,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,  -106,   270,   271,    43,
     155,    43,    48,    97,    98,    99,   100,   101,    10,   211,
     212,    49,    50,    57,    83,   125,    86,    43,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    17,    34,    35,
      36,    20,    80,   254,   255,    22,   167,    80,   126,   153,
     170,    86,    94,   116,    97,    98,    99,   100,   101,   117,
     265,   118,    92,   104,   105,   106,   107,   108,   109,   110,
     119,   120,   122,   277,   214,   156,   154,   159,   160,   224,
     163,   161,   165,   164,   124,   166,   172,   168,   181,    97,
      98,    99,   100,   101,   215,   153,   102,   103,   104,   105,
     106,   107,   108,   109,   110,   232,   233,   216,   149,   178,
     221,   238,   239,    23,    22,   222,   226,   227,   228,   235,
     225,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,   241,    51,   248,    37,   256,   258,
     243,   249,   250,   230,   252,   260,   261,   263,   266,   274,
     276,    45,   174,   268,    97,    98,    99,   100,   101,   194,
     275,   102,   103,   104,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   253,   182,    91,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,   234,   281,   197,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,   231,    70,    47,    85,   169,    71,     0,
       0,   237,    97,    98,    99,   100,   101,   161,   183,    72,
       0,     0,     0,     0,     0,   108,   109,   110,     0,     0,
       0,     0,     0,     0,    73,   184,     0,   185,   186,   187,
     188,     0,     0,    23,   189,   190,   191,   192,    74,    75,
       0,    24,    25,    26,    27,    28,    29,    30,    31,    32,
       0,    34,    35,    36,    58,    91,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    97,    98,    99,
     100,   101,     0,     0,   102,   103,   104,   105,   106,   107,
     108,   109,   110,   111,    70,   113,     0,     0,    71,     0,
       0,     0,     0,     0,     0,     0,     0,   217,   246,    72,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    73,   184,     0,   185,   186,   187,
     188,     0,     0,    23,   189,   190,   191,   192,    74,    75,
       0,    24,    25,    26,    27,    28,    29,    30,    31,    32,
       0,    34,    35,    36,    58,    91,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    97,    98,    99,
     100,   101,     0,     0,   102,   103,   104,   105,   106,   107,
     108,   109,   110,   111,    70,     0,     0,     0,    71,     0,
       0,     0,     0,     0,     0,     0,     0,   217,     0,    72,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    73,   184,     0,   185,   186,   187,
     188,     0,     0,    23,   189,   190,   191,   192,    74,    75,
       0,    24,    25,    26,    27,    28,    29,    30,    31,    32,
       0,    34,    35,    36,    58,    91,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,     0,     0,     0,
      58,     5,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,     0,    70,     0,     0,     0,    71,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    72,
      70,     0,     0,     0,    71,     0,     0,     0,     0,     0,
     223,     0,     0,     0,    73,    72,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    74,    75,
      73,    24,    25,    26,    27,    28,    29,    30,    31,    32,
       0,    34,    35,    36,    74,    75,    58,     5,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,     4,
       5,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,     0,     0,     0,     0,    70,     0,     0,     0,
      71,     0,     0,     0,     0,     0,     0,     0,     0,    70,
       0,    72,     0,    71,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    72,     0,    73,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    73,
      74,    75,     0,     0,     0,     0,     0,     0,    97,    98,
      99,   100,   101,    74,    75,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,     0,   114,   115,
       0,     0,     0,     0,     0,     0,     0,    97,    98,    99,
     100,   101,     0,   123,   102,   103,   104,   105,   106,   107,
     108,   109,   110,   111,   112,   113,     0,   114,   115,     0,
       0,     0,     0,     0,     0,     0,    97,    98,    99,   100,
     101,     0,   180,   102,   103,   104,   105,   106,   107,   108,
     109,   110,   111,   112,   113,     0,   114,   115,     0,     0,
       0,     0,     0,     0,     0,    97,    98,    99,   100,   101,
       0,   244,   102,   103,   104,   105,   106,   107,   108,   109,
     110,   111,   112,   113,     0,   114,   115,     0,     0,     0,
       0,     0,     0,     0,    97,    98,    99,   100,   101,     0,
     245,   102,   103,   104,   105,   106,   107,   108,   109,   110,
     111,   112,   113,     0,   114,   115,     0,     0,     0,     0,
       0,     0,     0,    97,    98,    99,   100,   101,     0,   251,
     102,   103,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,     0,   114,   115,     0,     0,     0,     0,     0,
       0,     0,    97,    98,    99,   100,   101,     0,   262,   102,
     103,   104,   105,   106,   107,   108,   109,   110,   111,   112,
     113,     0,   114,   115,     0,    97,    98,    99,   100,   101,
       0,   229,   102,   103,   104,   105,   106,   107,   108,   109,
     110,   111,   112,   113,     0,   114,   115,     0,    97,    98,
      99,   100,   101,     0,   240,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,     0,   114,   115,
      97,    98,    99,   100,   101,     0,   278,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,     0,
     114,   115,    97,    98,    99,   100,   101,     0,     0,   102,
     103,   104,   105,   106,   107,   108,   109,   110,   111,   112,
     113,     0,   114
  };

  const short
  DevilParser::yycheck_[] =
  {
      10,    51,     0,    19,     1,    20,    20,   228,    20,    16,
      17,    18,     4,    23,    20,    12,    68,    69,    70,    71,
       3,    93,    72,     3,     4,     5,     6,     3,     4,   250,
      45,    43,    48,    48,    48,    15,    86,     0,    19,    45,
      21,    82,    83,    94,    47,   186,    96,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,    49,    70,    71,    19,
     122,    21,     3,    14,    15,    16,    17,    18,    20,     5,
       6,    42,     3,    48,    43,    95,    19,    37,    80,    81,
      82,    83,    84,    85,    86,    87,    88,    95,    90,    91,
      92,    43,    52,   244,   245,     4,   156,    57,   158,   119,
     160,    19,    48,     3,    14,    15,    16,    17,    18,    49,
     261,    44,    72,    23,    24,    25,    26,    27,    28,    29,
      46,    49,    49,   274,    42,    44,    43,    49,    44,   189,
       3,    46,    44,    47,    94,    19,    43,   157,    49,    14,
      15,    16,    17,    18,    48,   165,    21,    22,    23,    24,
      25,    26,    27,    28,    29,   215,   216,    48,   118,   166,
      48,   221,   222,    72,     4,    48,    43,    43,     3,    66,
     190,    80,    81,    82,    83,    84,    85,    86,    87,    88,
      89,    90,    91,    92,    43,    19,    48,    96,   248,   249,
      20,    43,     3,   213,    43,    46,    65,    43,    43,    49,
      42,    21,   165,   263,    14,    15,    16,    17,    18,   171,
     270,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,   243,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,   217,   278,   171,
      80,    81,    82,    83,    84,    85,    86,    87,    88,    89,
      90,    91,    92,   214,    33,    37,    57,   158,    37,    -1,
      -1,   221,    14,    15,    16,    17,    18,    46,    47,    48,
      -1,    -1,    -1,    -1,    -1,    27,    28,    29,    -1,    -1,
      -1,    -1,    -1,    -1,    63,    64,    -1,    66,    67,    68,
      69,    -1,    -1,    72,    73,    74,    75,    76,    77,    78,
      -1,    80,    81,    82,    83,    84,    85,    86,    87,    88,
      -1,    90,    91,    92,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    14,    15,    16,
      17,    18,    -1,    -1,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    33,    32,    -1,    -1,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    46,    47,    48,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    63,    64,    -1,    66,    67,    68,
      69,    -1,    -1,    72,    73,    74,    75,    76,    77,    78,
      -1,    80,    81,    82,    83,    84,    85,    86,    87,    88,
      -1,    90,    91,    92,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    14,    15,    16,
      17,    18,    -1,    -1,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    33,    -1,    -1,    -1,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    46,    -1,    48,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    63,    64,    -1,    66,    67,    68,
      69,    -1,    -1,    72,    73,    74,    75,    76,    77,    78,
      -1,    80,    81,    82,    83,    84,    85,    86,    87,    88,
      -1,    90,    91,    92,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    14,    15,    -1,    -1,    -1,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    15,    -1,    33,    -1,    -1,    -1,    37,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      33,    -1,    -1,    -1,    37,    -1,    -1,    -1,    -1,    -1,
      43,    -1,    -1,    -1,    63,    48,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,
      63,    80,    81,    82,    83,    84,    85,    86,    87,    88,
      -1,    90,    91,    92,    77,    78,     3,     4,     5,     6,
       7,     8,     9,    10,    11,    12,    13,    14,    15,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    -1,    -1,    -1,    -1,    33,    -1,    -1,    -1,
      37,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    33,
      -1,    48,    -1,    37,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    -1,    63,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    63,
      77,    78,    -1,    -1,    -1,    -1,    -1,    -1,    14,    15,
      16,    17,    18,    77,    78,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    -1,    34,    35,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    14,    15,    16,
      17,    18,    -1,    49,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    -1,    34,    35,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    14,    15,    16,    17,
      18,    -1,    49,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    -1,    34,    35,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    14,    15,    16,    17,    18,
      -1,    49,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    -1,    34,    35,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    14,    15,    16,    17,    18,    -1,
      49,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    -1,    34,    35,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    14,    15,    16,    17,    18,    -1,    49,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    -1,    34,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    14,    15,    16,    17,    18,    -1,    49,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    -1,    34,    35,    -1,    14,    15,    16,    17,    18,
      -1,    43,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    -1,    34,    35,    -1,    14,    15,
      16,    17,    18,    -1,    43,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    -1,    34,    35,
      14,    15,    16,    17,    18,    -1,    42,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    -1,
      34,    35,    14,    15,    16,    17,    18,    -1,    -1,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    -1,    34
  };

  const unsigned char
  DevilParser::yystos_[] =
  {
       0,    93,   109,   110,     3,     4,   120,   162,     0,   111,
      20,    43,    94,   112,   113,   162,   120,    95,   114,   115,
      43,   116,     4,    72,    80,    81,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    96,   117,   118,
     119,   121,   123,   158,   159,   117,   162,   159,     3,    42,
       3,    19,    48,   139,    82,    83,   125,    48,     3,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      33,    37,    48,    63,    77,    78,   120,   163,   164,   165,
     158,   160,   161,    43,   124,   160,    19,   164,   164,   164,
     164,     4,   158,   163,    48,    45,    48,    14,    15,    16,
      17,    18,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    34,    35,     3,    49,    44,    46,
      49,   163,    49,    49,   158,   162,   163,   166,   167,   163,
     163,   163,   163,   163,   163,   163,   163,   163,   163,   163,
     163,   163,   163,   163,   163,   163,   163,   163,   122,   158,
     126,   127,   128,   162,    43,   164,    44,    20,    48,    49,
      44,    46,   130,     3,    47,    44,    19,   163,   162,   166,
     163,   132,    43,   157,   128,     5,     6,    15,   120,   129,
      49,    49,     3,    47,    64,    66,    67,    68,    69,    73,
      74,    75,    76,   123,   130,   134,   136,   137,   138,   140,
     141,   142,   143,   144,   148,   153,   154,   155,   156,   158,
     163,     5,     6,    45,    42,    48,    48,    46,   131,   135,
     137,    48,    48,    43,   163,   162,    43,    43,     3,    43,
     162,   157,   163,   163,   133,    66,   145,   158,   163,   163,
      43,    43,   139,    20,    49,    49,    47,   135,    48,    43,
       3,    49,    43,   162,   135,   135,   163,   146,   163,   139,
      46,    65,    49,    43,   149,   135,    43,   147,   163,    47,
      70,    71,   150,   151,    49,   163,    42,   135,    42,   133,
     152,   152
  };

  const unsigned char
  DevilParser::yyr1_[] =
  {
       0,   108,   109,   110,   111,   111,   112,   113,   113,   115,
     114,   116,   114,   117,   117,   117,   117,   118,   119,   120,
     120,   122,   121,   124,   123,   125,   125,   126,   126,   127,
     127,   127,   128,   128,   129,   129,   129,   129,   129,   129,
     130,   131,   132,   132,   133,   133,   134,   134,   134,   135,
     135,   136,   137,   137,   137,   137,   137,   137,   137,   137,
     137,   137,   137,   137,   138,   139,   139,   140,   141,   141,
     142,   143,   144,   145,   145,   145,   146,   146,   147,   147,
     148,   149,   149,   149,   150,   151,   152,   153,   153,   154,
     155,   156,   157,   157,   158,   158,   158,   158,   158,   158,
     158,   158,   158,   158,   158,   158,   158,   159,   159,   160,
     160,   161,   161,   162,   162,   163,   163,   163,   163,   163,
     163,   163,   163,   163,   163,   163,   163,   163,   163,   163,
     163,   163,   163,   163,   163,   163,   164,   164,   164,   164,
     164,   165,   165,   165,   165,   165,   165,   165,   165,   165,
     165,   165,   165,   165,   165,   165,   165,   165,   165,   165,
     166,   166,   167,   167
  };

  const signed char
  DevilParser::yyr2_[] =
  {
       0,     2,     3,     3,     0,     2,     3,     0,     2,     0,
       2,     0,     3,     1,     1,     1,     1,     4,     7,     1,
       3,     0,     7,     0,     9,     1,     1,     0,     1,     1,
       3,     2,     1,     3,     1,     2,     1,     2,     1,     5,
       3,     3,     0,     2,     0,     2,     1,     1,     1,     1,
       1,     3,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     4,     0,     2,     2,     5,     7,
       5,     7,     9,     0,     3,     1,     0,     1,     0,     1,
       7,     0,     2,     2,     4,     3,     1,     2,     3,     3,
       2,     2,     0,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       1,     2,     4,     1,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     1,     2,     2,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     4,     6,     5,     3,     3,     4,     6,
       0,     1,     1,     3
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
  "$@1", "$@2", "top_decl", "global_var_decl", "native_decl",
  "dotted_name", "func_def", "$@3", "enum_decl", "$@4", "enum_utype",
  "enum_items", "enum_item_list", "enum_item", "enum_value", "top_block",
  "block", "top_stmt_seq", "stmt_seq", "top_stmt", "stmt", "label_stmt",
  "stmt_common", "var_decl", "opt_init", "expr_stmt", "if_stmt",
  "while_stmt", "do_stmt", "for_stmt", "for_init", "for_cond", "for_post",
  "switch_stmt", "case_seq", "case_clause", "default_clause", "case_body",
  "return_stmt", "goto_stmt", "break_stmt", "continue_stmt", "opt_semi",
  "type", "ftype", "params", "param_list", "ident_like", "expr",
  "unary_expr", "primary", "args", "arg_list", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const short
  DevilParser::yyrline_[] =
  {
       0,   182,   182,   186,   194,   195,   199,   207,   208,   212,
     212,   213,   213,   217,   218,   219,   220,   227,   237,   247,
     248,   257,   256,   272,   271,   285,   286,   290,   291,   295,
     296,   297,   301,   307,   315,   320,   325,   330,   335,   349,
     361,   368,   375,   376,   384,   385,   393,   394,   395,   399,
     400,   404,   411,   412,   413,   414,   415,   416,   417,   418,
     419,   420,   421,   422,   426,   433,   434,   438,   446,   450,
     459,   466,   473,   481,   482,   483,   487,   488,   492,   493,
     497,   504,   505,   510,   523,   533,   540,   544,   548,   555,
     562,   566,   570,   571,   577,   578,   579,   580,   581,   582,
     583,   584,   585,   586,   587,   588,   589,   593,   594,   600,
     601,   605,   612,   621,   622,   628,   629,   630,   631,   632,
     633,   634,   635,   636,   637,   638,   639,   640,   641,   642,
     643,   644,   645,   646,   647,   648,   656,   657,   658,   659,
     660,   664,   665,   666,   667,   668,   669,   670,   671,   672,
     673,   674,   675,   680,   684,   689,   694,   699,   703,   708,
     716,   717,   721,   727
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
#line 2831 "generated/DevilParser.cpp"

#line 734 "DevilParser.y"

