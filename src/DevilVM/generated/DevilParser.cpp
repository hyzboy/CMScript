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
#line 185 "DevilParser.y"
      {
          if(!drv->SetPackage(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 975 "generated/DevilParser.cpp"
    break;

  case 6: // import_decl: "import" dotted_name ";"
#line 198 "DevilParser.y"
      {
          if(!drv->AddImport(yystack_[1].location, yystack_[1].value.as < std::string > ()))
              YYABORT;
      }
#line 984 "generated/DevilParser.cpp"
    break;

  case 9: // $@1: %empty
#line 210 "DevilParser.y"
      { drv->cur_visibility = DevilVisibility::Package; }
#line 990 "generated/DevilParser.cpp"
    break;

  case 11: // $@2: %empty
#line 211 "DevilParser.y"
                { drv->cur_visibility = DevilVisibility::Public; }
#line 996 "generated/DevilParser.cpp"
    break;

  case 14: // top_decl: enum_decl
#line 216 "DevilParser.y"
                  {}
#line 1002 "generated/DevilParser.cpp"
    break;

  case 16: // native_decl: "native" ftype "identifier" "(" params ")" ";"
#line 224 "DevilParser.y"
      {
          if(!drv->DeclareNative(yystack_[4].location, yystack_[5].value.as < hgl::devil::TypeSpec > (), yystack_[4].value.as < std::string > (), std::move(yystack_[2].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1011 "generated/DevilParser.cpp"
    break;

  case 17: // dotted_name: ident_like
#line 233 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1017 "generated/DevilParser.cpp"
    break;

  case 18: // dotted_name: dotted_name "." ident_like
#line 234 "DevilParser.y"
                                    { yylhs.value.as < std::string > () = yystack_[2].value.as < std::string > () + "." + yystack_[0].value.as < std::string > (); }
#line 1023 "generated/DevilParser.cpp"
    break;

  case 19: // $@3: %empty
#line 243 "DevilParser.y"
      {
          if(!drv->BeginFunc(yystack_[3].location, yystack_[4].value.as < hgl::devil::TypeSpec > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < hgl::devil::ParamList > ())))
              YYABORT;
      }
#line 1032 "generated/DevilParser.cpp"
    break;

  case 20: // func_def: ftype "identifier" "(" params ")" $@3 top_block
#line 248 "DevilParser.y"
      {
          if(!drv->EndFunc(yystack_[0].location,std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ())))
              YYABORT;
      }
#line 1041 "generated/DevilParser.cpp"
    break;

  case 21: // $@4: %empty
#line 258 "DevilParser.y"
      {
          if(!drv->BeginEnum(yystack_[2].location, yystack_[2].value.as < std::string > (), static_cast<TokenType>(yystack_[0].value.as < int > ())))
              YYABORT;
      }
#line 1050 "generated/DevilParser.cpp"
    break;

  case 22: // enum_decl: "enum" ident_like ":" enum_utype $@4 "{" enum_items "}" opt_semi
#line 263 "DevilParser.y"
      {
          if(!drv->EndEnum(yystack_[8].location))
              YYABORT;
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeEnumDeclStmt();
      }
#line 1060 "generated/DevilParser.cpp"
    break;

  case 23: // enum_utype: "int"
#line 271 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::Int); }
#line 1066 "generated/DevilParser.cpp"
    break;

  case 24: // enum_utype: "uint"
#line 272 "DevilParser.y"
              { yylhs.value.as < int > () = static_cast<int>(TokenType::UInt); }
#line 1072 "generated/DevilParser.cpp"
    break;

  case 30: // enum_item: ident_like
#line 288 "DevilParser.y"
      {
          EnumValueSpec none;
          if(!drv->AddEnumItem(yylhs.location, yystack_[0].value.as < std::string > (), none))
              YYABORT;
      }
#line 1082 "generated/DevilParser.cpp"
    break;

  case 31: // enum_item: ident_like "=" enum_value
#line 294 "DevilParser.y"
      {
          if(!drv->AddEnumItem(yylhs.location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < hgl::devil::EnumValueSpec > ())))
              YYABORT;
      }
#line 1091 "generated/DevilParser.cpp"
    break;

  case 32: // enum_value: "integer constant"
#line 302 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1100 "generated/DevilParser.cpp"
    break;

  case 33: // enum_value: "-" "integer constant"
#line 307 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=1; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1109 "generated/DevilParser.cpp"
    break;

  case 34: // enum_value: "bit constant"
#line 312 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1118 "generated/DevilParser.cpp"
    break;

  case 35: // enum_value: "-" "bit constant"
#line 317 "DevilParser.y"
      {
          EnumValueSpec v; v.kind=2; v.negative=true; v.text=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1127 "generated/DevilParser.cpp"
    break;

  case 36: // enum_value: dotted_name
#line 322 "DevilParser.y"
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
#line 1145 "generated/DevilParser.cpp"
    break;

  case 37: // enum_value: dotted_name "::" ident_like "." ident_like
#line 336 "DevilParser.y"
      {
          if(!drv->CheckPackagePrefix(yystack_[4].location, yystack_[4].value.as < std::string > ()))
              YYABORT;
          EnumValueSpec v; v.kind=3; v.ref_enum=std::move(yystack_[2].value.as < std::string > ()); v.ref_value=std::move(yystack_[0].value.as < std::string > ());
          yylhs.value.as < hgl::devil::EnumValueSpec > () = std::move(v);
      }
#line 1156 "generated/DevilParser.cpp"
    break;

  case 38: // top_block: "{" top_stmt_seq "}"
#line 348 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1164 "generated/DevilParser.cpp"
    break;

  case 39: // block: "{" stmt_seq "}"
#line 355 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ()));
      }
#line 1172 "generated/DevilParser.cpp"
    break;

  case 40: // top_stmt_seq: %empty
#line 361 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1178 "generated/DevilParser.cpp"
    break;

  case 41: // top_stmt_seq: top_stmt_seq top_stmt
#line 363 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1187 "generated/DevilParser.cpp"
    break;

  case 42: // stmt_seq: %empty
#line 370 "DevilParser.y"
                { yylhs.value.as < hgl::devil::StmtSeq > () = StmtSeq(); }
#line 1193 "generated/DevilParser.cpp"
    break;

  case 43: // stmt_seq: stmt_seq stmt
#line 372 "DevilParser.y"
      {
          yystack_[1].value.as < hgl::devil::StmtSeq > ().Push(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), drv->MakeLoc(yystack_[0].location));
          yylhs.value.as < hgl::devil::StmtSeq > () = std::move(yystack_[1].value.as < hgl::devil::StmtSeq > ());
      }
#line 1202 "generated/DevilParser.cpp"
    break;

  case 44: // top_stmt: stmt_common
#line 379 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1208 "generated/DevilParser.cpp"
    break;

  case 45: // top_stmt: label_stmt
#line 380 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1214 "generated/DevilParser.cpp"
    break;

  case 46: // top_stmt: top_block
#line 381 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1220 "generated/DevilParser.cpp"
    break;

  case 47: // stmt: stmt_common
#line 385 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1226 "generated/DevilParser.cpp"
    break;

  case 48: // stmt: block
#line 386 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ()); }
#line 1232 "generated/DevilParser.cpp"
    break;

  case 49: // label_stmt: "identifier" ":" opt_semi
#line 391 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeLabelStmt(yystack_[2].value.as < std::string > ());
      }
#line 1240 "generated/DevilParser.cpp"
    break;

  case 50: // stmt_common: var_decl
#line 397 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1246 "generated/DevilParser.cpp"
    break;

  case 51: // stmt_common: expr_stmt
#line 398 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1252 "generated/DevilParser.cpp"
    break;

  case 52: // stmt_common: if_stmt
#line 399 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1258 "generated/DevilParser.cpp"
    break;

  case 53: // stmt_common: while_stmt
#line 400 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1264 "generated/DevilParser.cpp"
    break;

  case 54: // stmt_common: do_stmt
#line 401 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1270 "generated/DevilParser.cpp"
    break;

  case 55: // stmt_common: for_stmt
#line 402 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1276 "generated/DevilParser.cpp"
    break;

  case 56: // stmt_common: switch_stmt
#line 403 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1282 "generated/DevilParser.cpp"
    break;

  case 57: // stmt_common: enum_decl
#line 404 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1288 "generated/DevilParser.cpp"
    break;

  case 58: // stmt_common: return_stmt
#line 405 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1294 "generated/DevilParser.cpp"
    break;

  case 59: // stmt_common: goto_stmt
#line 406 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1300 "generated/DevilParser.cpp"
    break;

  case 60: // stmt_common: break_stmt
#line 407 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1306 "generated/DevilParser.cpp"
    break;

  case 61: // stmt_common: continue_stmt
#line 408 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()); }
#line 1312 "generated/DevilParser.cpp"
    break;

  case 62: // var_decl: type "identifier" opt_init ";"
#line 413 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeVarDecl(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), yystack_[2].value.as < std::string > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1320 "generated/DevilParser.cpp"
    break;

  case 63: // opt_init: %empty
#line 419 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1326 "generated/DevilParser.cpp"
    break;

  case 64: // opt_init: "=" expr
#line 420 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1332 "generated/DevilParser.cpp"
    break;

  case 65: // expr_stmt: expr ";"
#line 425 "DevilParser.y"
      {
          /* 语句级表达式；顶层 AssignExpr 转为 AssignStmt（与 VM 字节码路径对齐） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeStmtFromExpr(yylhs.location, std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1341 "generated/DevilParser.cpp"
    break;

  case 66: // if_stmt: "if" "(" expr ")" stmt
#line 433 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location), nullptr);
      }
#line 1349 "generated/DevilParser.cpp"
    break;

  case 67: // if_stmt: "if" "(" expr ")" stmt "else" stmt
#line 437 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeIfStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[2].location),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1359 "generated/DevilParser.cpp"
    break;

  case 68: // while_stmt: "while" "(" expr ")" stmt
#line 446 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeWhileStmt(yylhs.location, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1367 "generated/DevilParser.cpp"
    break;

  case 69: // do_stmt: "do" stmt "while" "(" expr ")" ";"
#line 453 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeDoWhileStmt(yylhs.location, drv->WrapInBlock(std::move(yystack_[5].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[5].location), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1375 "generated/DevilParser.cpp"
    break;

  case 70: // for_stmt: "for" "(" for_init ";" for_cond ";" for_post ")" stmt
#line 460 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForStmt(yylhs.location, std::move(yystack_[6].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()),
              drv->WrapInBlock(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Stmt> > ()), yystack_[0].location));
      }
#line 1384 "generated/DevilParser.cpp"
    break;

  case 71: // for_init: %empty
#line 467 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = nullptr; }
#line 1390 "generated/DevilParser.cpp"
    break;

  case 72: // for_init: type "identifier" opt_init
#line 468 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeForVarDecl(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), yystack_[1].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1396 "generated/DevilParser.cpp"
    break;

  case 73: // for_init: expr
#line 469 "DevilParser.y"
                            { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeExprStmt(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1402 "generated/DevilParser.cpp"
    break;

  case 74: // for_cond: %empty
#line 473 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1408 "generated/DevilParser.cpp"
    break;

  case 75: // for_cond: expr
#line 474 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1414 "generated/DevilParser.cpp"
    break;

  case 76: // for_post: %empty
#line 478 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = nullptr; }
#line 1420 "generated/DevilParser.cpp"
    break;

  case 77: // for_post: expr
#line 479 "DevilParser.y"
                { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1426 "generated/DevilParser.cpp"
    break;

  case 78: // switch_stmt: "switch" "(" expr ")" "{" case_seq "}"
#line 484 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeSwitchStmt(yylhs.location, std::move(yystack_[4].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()));
      }
#line 1434 "generated/DevilParser.cpp"
    break;

  case 79: // case_seq: %empty
#line 490 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::make_unique<SwitchData>(); }
#line 1440 "generated/DevilParser.cpp"
    break;

  case 80: // case_seq: case_seq case_clause
#line 492 "DevilParser.y"
      {
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->cases.push_back(std::move(*yystack_[0].value.as < std::unique_ptr<SwitchCase> > ()));
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1449 "generated/DevilParser.cpp"
    break;

  case 81: // case_seq: case_seq default_clause
#line 497 "DevilParser.y"
      {
          if(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block)
          {
              drv->Error(yystack_[0].location, "duplicate default in switch");
              YYABORT;
          }
          yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ()->default_block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<hgl::devil::SwitchData> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::SwitchData> > ());
      }
#line 1463 "generated/DevilParser.cpp"
    break;

  case 82: // case_clause: "case" expr ":" case_body
#line 510 "DevilParser.y"
      {
          auto sc = std::make_unique<SwitchCase>();
          sc->expr = std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ());
          sc->block = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
          yylhs.value.as < std::unique_ptr<SwitchCase> > () = std::move(sc);
      }
#line 1474 "generated/DevilParser.cpp"
    break;

  case 83: // default_clause: "default" ":" case_body
#line 520 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::BlockStmt> > ());
      }
#line 1482 "generated/DevilParser.cpp"
    break;

  case 84: // case_body: stmt_seq
#line 526 "DevilParser.y"
                  { yylhs.value.as < std::unique_ptr<hgl::devil::BlockStmt> > () = drv->MakeBlock(std::move(yystack_[0].value.as < hgl::devil::StmtSeq > ())); }
#line 1488 "generated/DevilParser.cpp"
    break;

  case 85: // return_stmt: "return" ";"
#line 531 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::unique_ptr<Expr>(nullptr));
      }
#line 1496 "generated/DevilParser.cpp"
    break;

  case 86: // return_stmt: "return" expr ";"
#line 535 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeReturnStmt(std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1504 "generated/DevilParser.cpp"
    break;

  case 87: // goto_stmt: "goto" ident_like ";"
#line 542 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeGotoStmt(yystack_[1].value.as < std::string > ());
      }
#line 1512 "generated/DevilParser.cpp"
    break;

  case 88: // break_stmt: "break" ";"
#line 548 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeBreakStmt(); }
#line 1518 "generated/DevilParser.cpp"
    break;

  case 89: // continue_stmt: "continue" ";"
#line 552 "DevilParser.y"
                    { yylhs.value.as < std::unique_ptr<hgl::devil::Stmt> > () = drv->MakeContinueStmt(); }
#line 1524 "generated/DevilParser.cpp"
    break;

  case 92: // type: "bool"
#line 563 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Bool,   "bool"); }
#line 1530 "generated/DevilParser.cpp"
    break;

  case 93: // type: "string"
#line 564 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::String, "string"); }
#line 1536 "generated/DevilParser.cpp"
    break;

  case 94: // type: "int"
#line 565 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int,    "int"); }
#line 1542 "generated/DevilParser.cpp"
    break;

  case 95: // type: "uint"
#line 566 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt,   "uint"); }
#line 1548 "generated/DevilParser.cpp"
    break;

  case 96: // type: "int8"
#line 567 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int8,   "int8"); }
#line 1554 "generated/DevilParser.cpp"
    break;

  case 97: // type: "uint8"
#line 568 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt8,  "uint8"); }
#line 1560 "generated/DevilParser.cpp"
    break;

  case 98: // type: "int16"
#line 569 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Int16,  "int16"); }
#line 1566 "generated/DevilParser.cpp"
    break;

  case 99: // type: "uint16"
#line 570 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::UInt16, "uint16"); }
#line 1572 "generated/DevilParser.cpp"
    break;

  case 100: // type: "float"
#line 571 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Float,  "float"); }
#line 1578 "generated/DevilParser.cpp"
    break;

  case 101: // type: "enum type name"
#line 572 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Identifier, yystack_[0].value.as < std::string > ()); }
#line 1584 "generated/DevilParser.cpp"
    break;

  case 102: // ftype: type
#line 576 "DevilParser.y"
      { yylhs.value.as < hgl::devil::TypeSpec > () = yystack_[0].value.as < hgl::devil::TypeSpec > (); }
#line 1590 "generated/DevilParser.cpp"
    break;

  case 103: // ftype: "void"
#line 577 "DevilParser.y"
                { yylhs.value.as < hgl::devil::TypeSpec > () = drv->MakeType(TokenType::Void, "void"); }
#line 1596 "generated/DevilParser.cpp"
    break;

  case 104: // params: %empty
#line 583 "DevilParser.y"
                  { yylhs.value.as < hgl::devil::ParamList > () = ParamList(); }
#line 1602 "generated/DevilParser.cpp"
    break;

  case 105: // params: param_list
#line 584 "DevilParser.y"
      { yylhs.value.as < hgl::devil::ParamList > () = yystack_[0].value.as < hgl::devil::ParamList > (); }
#line 1608 "generated/DevilParser.cpp"
    break;

  case 106: // param_list: type "identifier"
#line 589 "DevilParser.y"
      {
          ParamList p;
          p.types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          p.names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(p);
      }
#line 1619 "generated/DevilParser.cpp"
    break;

  case 107: // param_list: param_list "," type "identifier"
#line 596 "DevilParser.y"
      {
          yystack_[3].value.as < hgl::devil::ParamList > ().types.push_back(yystack_[1].value.as < hgl::devil::TypeSpec > ());
          yystack_[3].value.as < hgl::devil::ParamList > ().names.push_back(std::move(yystack_[0].value.as < std::string > ()));
          yylhs.value.as < hgl::devil::ParamList > () = std::move(yystack_[3].value.as < hgl::devil::ParamList > ());
      }
#line 1629 "generated/DevilParser.cpp"
    break;

  case 108: // ident_like: "identifier"
#line 604 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1635 "generated/DevilParser.cpp"
    break;

  case 109: // ident_like: "enum type name"
#line 605 "DevilParser.y"
                { yylhs.value.as < std::string > () = std::move(yystack_[0].value.as < std::string > ()); }
#line 1641 "generated/DevilParser.cpp"
    break;

  case 110: // expr: unary_expr
#line 611 "DevilParser.y"
                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1647 "generated/DevilParser.cpp"
    break;

  case 111: // expr: expr "||" expr
#line 612 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Or,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1653 "generated/DevilParser.cpp"
    break;

  case 112: // expr: expr "&&" expr
#line 613 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::And, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1659 "generated/DevilParser.cpp"
    break;

  case 113: // expr: expr "|" expr
#line 614 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitOr,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1665 "generated/DevilParser.cpp"
    break;

  case 114: // expr: expr "^" expr
#line 615 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitXor, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1671 "generated/DevilParser.cpp"
    break;

  case 115: // expr: expr "&" expr
#line 616 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Amp, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1677 "generated/DevilParser.cpp"
    break;

  case 116: // expr: expr "==" expr
#line 617 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Equal,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1683 "generated/DevilParser.cpp"
    break;

  case 117: // expr: expr "!=" expr
#line 618 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::NotEqual,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1689 "generated/DevilParser.cpp"
    break;

  case 118: // expr: expr "<" expr
#line 619 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1695 "generated/DevilParser.cpp"
    break;

  case 119: // expr: expr ">" expr
#line 620 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThan, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1701 "generated/DevilParser.cpp"
    break;

  case 120: // expr: expr "<=" expr
#line 621 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::LessThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1707 "generated/DevilParser.cpp"
    break;

  case 121: // expr: expr ">=" expr
#line 622 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::GreaterThanOrEqual, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1713 "generated/DevilParser.cpp"
    break;

  case 122: // expr: expr "<<" expr
#line 623 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftLeft, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1719 "generated/DevilParser.cpp"
    break;

  case 123: // expr: expr ">>" expr
#line 624 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRight, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1725 "generated/DevilParser.cpp"
    break;

  case 124: // expr: expr ">>>" expr
#line 625 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::BitShiftRightArith, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1731 "generated/DevilParser.cpp"
    break;

  case 125: // expr: expr "+" expr
#line 626 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Plus,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1737 "generated/DevilParser.cpp"
    break;

  case 126: // expr: expr "-" expr
#line 627 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Minus, std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1743 "generated/DevilParser.cpp"
    break;

  case 127: // expr: expr "*" expr
#line 628 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Star,   std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1749 "generated/DevilParser.cpp"
    break;

  case 128: // expr: expr "/" expr
#line 629 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Slash,  std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1755 "generated/DevilParser.cpp"
    break;

  case 129: // expr: expr "%" expr
#line 630 "DevilParser.y"
                        { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBinary(yylhs.location, TokenType::Percent,std::move(yystack_[2].value.as < std::unique_ptr<hgl::devil::Expr> > ()), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1761 "generated/DevilParser.cpp"
    break;

  case 130: // expr: "identifier" "=" expr
#line 632 "DevilParser.y"
      {
          /* 赋值是表达式：右结合，目标须为标识符 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeAssignExpr(yystack_[1].location, yystack_[2].value.as < std::string > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1770 "generated/DevilParser.cpp"
    break;

  case 131: // unary_expr: primary
#line 639 "DevilParser.y"
              { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()); }
#line 1776 "generated/DevilParser.cpp"
    break;

  case 132: // unary_expr: "-" unary_expr
#line 640 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Minus, std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1782 "generated/DevilParser.cpp"
    break;

  case 133: // unary_expr: "+" unary_expr
#line 641 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Plus,  std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1788 "generated/DevilParser.cpp"
    break;

  case 134: // unary_expr: "!" unary_expr
#line 642 "DevilParser.y"
                                 { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeUnary(yylhs.location, TokenType::Not,   std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ())); }
#line 1794 "generated/DevilParser.cpp"
    break;

  case 135: // primary: "integer constant"
#line 646 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeIntLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1800 "generated/DevilParser.cpp"
    break;

  case 136: // primary: "bit constant"
#line 647 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeHexLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1806 "generated/DevilParser.cpp"
    break;

  case 137: // primary: "float constant"
#line 648 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeFloatLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1812 "generated/DevilParser.cpp"
    break;

  case 138: // primary: "double constant"
#line 649 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeDoubleLiteral(yylhs.location, yystack_[0].value.as < std::string > ()); }
#line 1818 "generated/DevilParser.cpp"
    break;

  case 139: // primary: "string constant"
#line 650 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 1824 "generated/DevilParser.cpp"
    break;

  case 140: // primary: "heredoc string"
#line 651 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeStringLiteral(std::move(yystack_[0].value.as < std::string > ())); }
#line 1830 "generated/DevilParser.cpp"
    break;

  case 141: // primary: "character constant"
#line 652 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCharLiteral(yystack_[0].value.as < int > ()); }
#line 1836 "generated/DevilParser.cpp"
    break;

  case 142: // primary: "true"
#line 653 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(true); }
#line 1842 "generated/DevilParser.cpp"
    break;

  case 143: // primary: "false"
#line 654 "DevilParser.y"
                   { yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeBoolLiteral(false); }
#line 1848 "generated/DevilParser.cpp"
    break;

  case 144: // primary: dotted_name
#line 656 "DevilParser.y"
      {
          /* 1 段=标识符；2 段=枚举成员 E.V；3+ 段=错误 */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakePathExpr(yylhs.location, yystack_[0].value.as < std::string > ());
      }
#line 1857 "generated/DevilParser.cpp"
    break;

  case 145: // primary: dotted_name "(" args ")"
#line 661 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCallExpr(yylhs.location, yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 1865 "generated/DevilParser.cpp"
    break;

  case 146: // primary: dotted_name "::" ident_like "(" args ")"
#line 665 "DevilParser.y"
      {
          /* 限定调用 pkg::func(...) */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedCallExpr(yylhs.location, yystack_[5].value.as < std::string > (), yystack_[3].value.as < std::string > (), std::move(yystack_[1].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()));
      }
#line 1874 "generated/DevilParser.cpp"
    break;

  case 147: // primary: dotted_name "::" ident_like "." ident_like
#line 670 "DevilParser.y"
      {
          /* 限定枚举成员 pkg::Enum.member */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedEnumRefExpr(yylhs.location, yystack_[4].value.as < std::string > (), yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 1883 "generated/DevilParser.cpp"
    break;

  case 148: // primary: dotted_name "::" ident_like
#line 675 "DevilParser.y"
      {
          /* 限定标识符 pkg::name（全局量在后续阶段支持） */
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeQualifiedIdentExpr(yylhs.location, yystack_[2].value.as < std::string > (), yystack_[0].value.as < std::string > ());
      }
#line 1892 "generated/DevilParser.cpp"
    break;

  case 149: // primary: "(" expr ")"
#line 680 "DevilParser.y"
      {
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ());
      }
#line 1900 "generated/DevilParser.cpp"
    break;

  case 150: // primary: "(" type ")" unary_expr
#line 684 "DevilParser.y"
      {
          drv->WarnCast(yystack_[3].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[2].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1909 "generated/DevilParser.cpp"
    break;

  case 151: // primary: "cast" "(" type "," expr ")"
#line 689 "DevilParser.y"
      {
          drv->WarnCast(yystack_[5].location);
          yylhs.value.as < std::unique_ptr<hgl::devil::Expr> > () = drv->MakeCastExpr(yylhs.location, yystack_[3].value.as < hgl::devil::TypeSpec > (), std::move(yystack_[1].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
      }
#line 1918 "generated/DevilParser.cpp"
    break;

  case 152: // args: %empty
#line 696 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::vector<std::unique_ptr<hgl::devil::Expr>>(); }
#line 1924 "generated/DevilParser.cpp"
    break;

  case 153: // args: arg_list
#line 697 "DevilParser.y"
                { yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[0].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ()); }
#line 1930 "generated/DevilParser.cpp"
    break;

  case 154: // arg_list: expr
#line 702 "DevilParser.y"
      {
          std::vector<std::unique_ptr<hgl::devil::Expr>> v;
          v.push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(v);
      }
#line 1940 "generated/DevilParser.cpp"
    break;

  case 155: // arg_list: arg_list "," expr
#line 708 "DevilParser.y"
      {
          yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ().push_back(std::move(yystack_[0].value.as < std::unique_ptr<hgl::devil::Expr> > ()));
          yylhs.value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > () = std::move(yystack_[2].value.as < std::vector<std::unique_ptr<hgl::devil::Expr>> > ());
      }
#line 1949 "generated/DevilParser.cpp"
    break;


#line 1953 "generated/DevilParser.cpp"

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


  const signed char DevilParser::yypact_ninf_ = -99;

  const signed char DevilParser::yytable_ninf_ = -102;

  const short
  DevilParser::yypact_[] =
  {
     -65,    14,    29,   -99,   -99,   -99,     3,   -99,   -99,   -54,
      14,   -99,    14,   -99,     1,   -99,     6,   -99,   -99,    27,
     -99,    27,   -99,    14,   -99,   -99,   -99,   -99,   -99,   -99,
     -99,   -99,   -99,   -99,   111,   -99,   -99,   -99,   -99,   -99,
      43,   -99,    21,    48,     7,   -58,    47,   195,   -99,   -99,
     -99,   195,    93,    51,    58,    72,    71,   -99,   -99,   195,
      14,    78,    73,   117,    77,    82,   -99,   112,   -99,   -99,
     -99,   -99,    89,    14,   137,   167,   -99,   -99,   -99,   -99,
     -99,    30,    -2,   -99,     2,     5,   -99,   -99,   -99,   -99,
     -99,   -99,   -99,   478,   478,   478,   -99,   419,    85,    88,
      90,   335,    92,    98,   431,    14,   104,   106,   -99,   -99,
      -3,   -99,   -99,   -99,   -99,   -99,   -99,   -99,   -99,   -99,
     -99,   -99,   -99,   -99,   -99,   -99,   -99,   145,   725,   -99,
     -99,   -99,   -99,    14,   522,    89,   -99,   -99,   -99,   132,
     107,   339,   195,   522,   522,   -99,   -99,    87,   -99,   419,
     522,   -99,   748,   114,   -99,   -99,    14,   522,   136,   522,
     522,   522,   522,   522,   522,   522,   522,   522,   522,   522,
     522,   522,   522,   522,   522,   522,   522,   522,   -99,   138,
     793,   -99,   478,   -99,   116,   580,   609,   251,   113,   119,
     158,   793,   638,   -99,   -99,   -12,   793,   115,   121,   522,
     123,    70,    70,   -99,   -99,   -99,   193,   193,    76,    76,
      76,    76,    44,    44,    44,   496,   834,   436,   815,   550,
      14,   -99,   522,   335,   335,   -99,   -99,   522,   522,   136,
     124,    14,   522,   -99,   522,   793,   -99,   -99,   667,   118,
     -99,   696,   126,   793,   -99,   -99,   -99,   122,   793,   -99,
     335,   141,   522,   -41,   -99,   -99,   -99,   139,   793,   -99,
     522,   143,   -99,   -99,   335,   771,   -99,   -99,   -99,   335,
     -99,   -99
  };

  const unsigned char
  DevilParser::yydefact_[] =
  {
       0,     0,     0,     4,   108,   109,     0,    17,     1,     7,
       0,     3,     0,     5,     9,    18,     0,    11,     8,     0,
       6,     0,   101,     0,    92,    93,    94,    95,    96,    97,
      98,    99,   100,   103,     0,    10,    15,    13,    14,   102,
       0,    12,     0,     0,     0,     0,     0,   104,    23,    24,
      21,   104,     0,     0,   105,     0,     0,   106,    19,     0,
      25,     0,     0,     0,     0,    26,    27,    30,    16,    40,
      20,   107,    90,    29,     0,     0,    91,    22,    28,    32,
      34,     0,    36,    31,   108,   109,   135,   136,   137,   138,
     139,   140,   141,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   142,   143,
     144,    57,    46,    41,    45,    44,    50,    51,    52,    53,
      54,    55,    56,    58,    59,    60,    61,     0,     0,   110,
     131,    33,    35,     0,     0,    90,   133,   132,   134,   108,
       0,     0,     0,     0,     0,    42,    48,     0,    47,    71,
       0,    85,     0,     0,    88,    89,     0,   152,    63,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    65,     0,
     130,    49,     0,   149,     0,     0,     0,     0,     0,     0,
       0,    73,     0,    86,    87,   148,   154,     0,   153,     0,
       0,   125,   126,   127,   128,   129,   116,   117,   118,   119,
     120,   121,   122,   123,   124,   115,   113,   114,   112,   111,
       0,   150,     0,     0,     0,    39,    43,     0,    74,    63,
       0,     0,   152,   145,     0,    64,    62,    37,     0,    66,
      68,     0,     0,    75,    72,    79,   147,     0,   155,   151,
       0,     0,    76,     0,   146,    67,    69,     0,    77,    78,
       0,     0,    80,    81,     0,     0,    42,    70,    42,    84,
      83,    82
  };

  const short
  DevilParser::yypgoto_[] =
  {
     -99,   -99,   -99,   -99,   -99,   -99,   -99,   -99,   -99,   163,
     -99,    13,   -99,   -99,    11,   -99,   -99,   -99,   -99,   127,
     -99,   110,   -99,   -99,    42,   -99,   -98,   -99,   128,   -99,
     -28,   -99,   -99,   -99,   -99,   -99,   -99,   -99,   -99,   -99,
     -99,   -99,   -99,   -80,   -99,   -99,   -99,   -99,    69,   -14,
     188,   172,   -99,   -10,   -95,   -83,   -99,    -8,   -99
  };

  const short
  DevilParser::yydefgoto_[] =
  {
       0,     2,     3,     9,    13,    14,    18,    19,    21,    35,
      36,   110,    37,    62,   111,    55,    50,    64,    65,    66,
      83,    70,   146,    75,   269,   113,   226,   114,   148,   116,
     200,   117,   118,   119,   120,   121,   189,   242,   257,   122,
     253,   262,   263,   270,   123,   124,   125,   126,    77,   127,
      40,    53,    54,     7,   128,   129,   130,   197,   198
  };

  const short
  DevilParser::yytable_[] =
  {
      15,    -2,   141,   147,   259,    39,   231,    39,  -101,   152,
     136,   137,   138,    42,     6,    10,    10,     4,     5,   134,
      39,    10,    48,    49,    10,    16,     1,   260,   261,     8,
      38,    22,    38,    52,   232,   131,   132,    52,    12,   180,
     156,   133,   135,   157,    11,    63,    44,    20,   185,   186,
      67,    46,  -101,    47,   191,   192,   159,   160,   161,   162,
     163,    45,   196,    67,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,   215,   216,
     217,   218,   219,   140,   161,   162,   163,    82,   159,   160,
     161,   162,   163,    51,    17,   153,    57,    23,    58,   221,
      59,   170,   171,   172,   235,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    22,    60,    69,    61,    68,
      71,    34,    72,   179,    73,   239,   240,   238,   184,    74,
      76,   142,   241,   243,   143,   190,   144,   196,   149,   248,
       4,     5,    79,    80,   150,   154,   195,   155,   158,   134,
      81,   188,   255,   199,   182,   194,   220,   258,   222,   227,
     228,   229,   233,   234,   236,   265,   267,   252,   245,   254,
      84,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,   250,   256,   266,    41,   112,   264,   187,   271,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    22,
      78,   244,    95,   115,   181,   159,   160,   161,   162,   163,
     237,    69,    96,    97,   166,   167,   168,   169,   170,   171,
     172,   246,    43,    56,   247,     0,     0,     0,    98,    99,
       0,   100,   101,   102,   103,     0,     0,    23,   104,   105,
     106,   107,   108,   109,     0,    24,    25,    26,    27,    28,
      29,    30,    31,    32,   139,    85,    86,    87,    88,    89,
      90,    91,    92,    93,    94,     0,     0,     0,     0,     0,
       0,     0,     0,    24,    25,    26,    27,    28,    29,    30,
      31,    32,     0,     0,     0,     0,    95,     0,     0,     0,
       0,     0,     0,     0,     0,   145,   225,    97,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    98,    99,     0,   100,   101,   102,   103,     0,
       0,    23,   104,   105,   106,   107,   108,   109,     0,    24,
      25,    26,    27,    28,    29,    30,    31,    32,   139,    85,
      86,    87,    88,    89,    90,    91,    92,    93,    94,     0,
       0,   159,   160,   161,   162,   163,     0,     0,   164,   165,
     166,   167,   168,   169,   170,   171,   172,   173,   174,   175,
      95,   176,   177,     0,     0,     0,     0,     0,     0,   145,
       0,    97,     0,     0,     0,     0,   183,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    98,    99,     0,   100,
     101,   102,   103,     0,     0,    23,   104,   105,   106,   107,
     108,   109,     0,    24,    25,    26,    27,    28,    29,    30,
      31,    32,   139,    85,    86,    87,    88,    89,    90,    91,
      92,    93,    94,     0,   139,     5,    86,    87,    88,    89,
      90,    91,    92,    93,    94,     0,     0,     0,   159,   160,
     161,   162,   163,     0,    95,   164,   165,   166,   167,   168,
     169,   170,   171,   172,   173,    97,    95,     0,     0,     0,
       0,     0,   151,     0,     0,     0,     0,    97,     0,     0,
      98,     4,     5,    86,    87,    88,    89,    90,    91,    92,
      93,    94,    98,     0,   108,   109,     0,    24,    25,    26,
      27,    28,    29,    30,    31,    32,   108,   109,   159,   160,
     161,   162,   163,    95,     0,   164,   165,   166,   167,   168,
     169,   170,   171,   172,    97,   139,     5,    86,    87,    88,
      89,    90,    91,    92,    93,    94,     0,     0,     0,    98,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   108,   109,     0,     0,    95,     0,     0,
       0,     0,   159,   160,   161,   162,   163,     0,    97,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,     0,   176,    98,     0,     0,     0,     0,     0,     0,
       0,     0,   159,   160,   161,   162,   163,   108,   109,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,     0,   176,   177,     0,     0,     0,     0,     0,     0,
       0,   159,   160,   161,   162,   163,     0,   223,   164,   165,
     166,   167,   168,   169,   170,   171,   172,   173,   174,   175,
       0,   176,   177,     0,     0,     0,     0,     0,     0,     0,
     159,   160,   161,   162,   163,     0,   224,   164,   165,   166,
     167,   168,   169,   170,   171,   172,   173,   174,   175,     0,
     176,   177,     0,     0,     0,     0,     0,     0,     0,   159,
     160,   161,   162,   163,     0,   230,   164,   165,   166,   167,
     168,   169,   170,   171,   172,   173,   174,   175,     0,   176,
     177,     0,     0,     0,     0,     0,     0,     0,   159,   160,
     161,   162,   163,     0,   249,   164,   165,   166,   167,   168,
     169,   170,   171,   172,   173,   174,   175,     0,   176,   177,
       0,     0,     0,     0,     0,     0,     0,   159,   160,   161,
     162,   163,     0,   251,   164,   165,   166,   167,   168,   169,
     170,   171,   172,   173,   174,   175,     0,   176,   177,     0,
     159,   160,   161,   162,   163,     0,   178,   164,   165,   166,
     167,   168,   169,   170,   171,   172,   173,   174,   175,     0,
     176,   177,     0,   159,   160,   161,   162,   163,     0,   193,
     164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
     174,   175,     0,   176,   177,   159,   160,   161,   162,   163,
       0,   268,   164,   165,   166,   167,   168,   169,   170,   171,
     172,   173,   174,   175,     0,   176,   177,   159,   160,   161,
     162,   163,     0,     0,   164,   165,   166,   167,   168,   169,
     170,   171,   172,   173,   174,   175,   159,   160,   161,   162,
     163,     0,     0,   164,   165,   166,   167,   168,   169,   170,
     171,   172,   173,     0,   175
  };

  const short
  DevilParser::yycheck_[] =
  {
      10,     0,    97,   101,    45,    19,    18,    21,     3,   104,
      93,    94,    95,    23,     1,    18,    18,     3,     4,    17,
      34,    18,    80,    81,    18,    12,    91,    68,    69,     0,
      19,     4,    21,    47,    46,     5,     6,    51,    92,   134,
      43,    43,    40,    46,    41,    59,     3,    41,   143,   144,
      60,     3,    47,    46,   149,   150,    12,    13,    14,    15,
      16,    40,   157,    73,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,   176,   177,    97,    14,    15,    16,    74,    12,    13,
      14,    15,    16,    46,    93,   105,     3,    70,    47,   182,
      42,    25,    26,    27,   199,    78,    79,    80,    81,    82,
      83,    84,    85,    86,    87,     4,    44,    44,    47,    41,
       3,    94,    45,   133,    42,   223,   224,   222,   142,    17,
      41,    46,   227,   228,    46,   149,    46,   232,    46,   234,
       3,     4,     5,     6,    46,    41,   156,    41,     3,    17,
      13,    64,   250,    17,    47,    41,    18,   252,    42,    46,
      41,     3,    47,    42,    41,   260,   264,    41,    44,    47,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    63,    41,    40,    21,    75,    47,   145,   268,    78,
      79,    80,    81,    82,    83,    84,    85,    86,    87,     4,
      73,   229,    35,    75,   135,    12,    13,    14,    15,    16,
     220,    44,    45,    46,    21,    22,    23,    24,    25,    26,
      27,   231,    34,    51,   232,    -1,    -1,    -1,    61,    62,
      -1,    64,    65,    66,    67,    -1,    -1,    70,    71,    72,
      73,    74,    75,    76,    -1,    78,    79,    80,    81,    82,
      83,    84,    85,    86,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    -1,    -1,    -1,    -1,    35,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    44,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    61,    62,    -1,    64,    65,    66,    67,    -1,
      -1,    70,    71,    72,    73,    74,    75,    76,    -1,    78,
      79,    80,    81,    82,    83,    84,    85,    86,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    -1,
      -1,    12,    13,    14,    15,    16,    -1,    -1,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      35,    32,    33,    -1,    -1,    -1,    -1,    -1,    -1,    44,
      -1,    46,    -1,    -1,    -1,    -1,    47,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    61,    62,    -1,    64,
      65,    66,    67,    -1,    -1,    70,    71,    72,    73,    74,
      75,    76,    -1,    78,    79,    80,    81,    82,    83,    84,
      85,    86,     3,     4,     5,     6,     7,     8,     9,    10,
      11,    12,    13,    -1,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    -1,    -1,    -1,    12,    13,
      14,    15,    16,    -1,    35,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    46,    35,    -1,    -1,    -1,
      -1,    -1,    41,    -1,    -1,    -1,    -1,    46,    -1,    -1,
      61,     3,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    61,    -1,    75,    76,    -1,    78,    79,    80,
      81,    82,    83,    84,    85,    86,    75,    76,    12,    13,
      14,    15,    16,    35,    -1,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    46,     3,     4,     5,     6,     7,
       8,     9,    10,    11,    12,    13,    -1,    -1,    -1,    61,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    75,    76,    -1,    -1,    35,    -1,    -1,
      -1,    -1,    12,    13,    14,    15,    16,    -1,    46,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    -1,    32,    61,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    12,    13,    14,    15,    16,    75,    76,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    -1,    32,    33,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    12,    13,    14,    15,    16,    -1,    47,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      -1,    32,    33,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      12,    13,    14,    15,    16,    -1,    47,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    -1,
      32,    33,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    12,
      13,    14,    15,    16,    -1,    47,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    -1,    32,
      33,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    12,    13,
      14,    15,    16,    -1,    47,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    -1,    32,    33,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    12,    13,    14,
      15,    16,    -1,    47,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    -1,    32,    33,    -1,
      12,    13,    14,    15,    16,    -1,    41,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    -1,
      32,    33,    -1,    12,    13,    14,    15,    16,    -1,    41,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    -1,    32,    33,    12,    13,    14,    15,    16,
      -1,    40,    19,    20,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    -1,    32,    33,    12,    13,    14,
      15,    16,    -1,    -1,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    12,    13,    14,    15,
      16,    -1,    -1,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    -1,    30
  };

  const unsigned char
  DevilParser::yystos_[] =
  {
       0,    91,   107,   108,     3,     4,   117,   159,     0,   109,
      18,    41,    92,   110,   111,   159,   117,    93,   112,   113,
      41,   114,     4,    70,    78,    79,    80,    81,    82,    83,
      84,    85,    86,    87,    94,   115,   116,   118,   120,   155,
     156,   115,   159,   156,     3,    40,     3,    46,    80,    81,
     122,    46,   155,   157,   158,   121,   157,     3,    47,    42,
      44,    47,   119,   155,   123,   124,   125,   159,    41,    44,
     127,     3,    45,    42,    17,   129,    41,   154,   125,     5,
       6,    13,   117,   126,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    35,    45,    46,    61,    62,
      64,    65,    66,    67,    71,    72,    73,    74,    75,    76,
     117,   120,   127,   131,   133,   134,   135,   137,   138,   139,
     140,   141,   145,   150,   151,   152,   153,   155,   160,   161,
     162,     5,     6,    43,    17,    40,   161,   161,   161,     3,
     155,   160,    46,    46,    46,    44,   128,   132,   134,    46,
      46,    41,   160,   159,    41,    41,    43,    46,     3,    12,
      13,    14,    15,    16,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    32,    33,    41,   159,
     160,   154,    47,    47,   155,   160,   160,   130,    64,   142,
     155,   160,   160,    41,    41,   159,   160,   163,   164,    17,
     136,   160,   160,   160,   160,   160,   160,   160,   160,   160,
     160,   160,   160,   160,   160,   160,   160,   160,   160,   160,
      18,   161,    42,    47,    47,    45,   132,    46,    41,     3,
      47,    18,    46,    47,    42,   160,    41,   159,   160,   132,
     132,   160,   143,   160,   136,    44,   159,   163,   160,    47,
      63,    47,    41,   146,    47,   132,    41,   144,   160,    45,
      68,    69,   147,   148,    47,   160,    40,   132,    40,   130,
     149,   149
  };

  const unsigned char
  DevilParser::yyr1_[] =
  {
       0,   106,   107,   108,   109,   109,   110,   111,   111,   113,
     112,   114,   112,   115,   115,   115,   116,   117,   117,   119,
     118,   121,   120,   122,   122,   123,   123,   124,   124,   124,
     125,   125,   126,   126,   126,   126,   126,   126,   127,   128,
     129,   129,   130,   130,   131,   131,   131,   132,   132,   133,
     134,   134,   134,   134,   134,   134,   134,   134,   134,   134,
     134,   134,   135,   136,   136,   137,   138,   138,   139,   140,
     141,   142,   142,   142,   143,   143,   144,   144,   145,   146,
     146,   146,   147,   148,   149,   150,   150,   151,   152,   153,
     154,   154,   155,   155,   155,   155,   155,   155,   155,   155,
     155,   155,   156,   156,   157,   157,   158,   158,   159,   159,
     160,   160,   160,   160,   160,   160,   160,   160,   160,   160,
     160,   160,   160,   160,   160,   160,   160,   160,   160,   160,
     160,   161,   161,   161,   161,   162,   162,   162,   162,   162,
     162,   162,   162,   162,   162,   162,   162,   162,   162,   162,
     162,   162,   163,   163,   164,   164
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
       1,     1,     1,     1,     0,     1,     2,     4,     1,     1,
       1,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     1,     2,     2,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     4,     6,     5,     3,     3,
       4,     6,     0,     1,     1,     3
  };


#if YYDEBUG || 1
  // YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
  // First, the terminals, then, starting at \a YYNTOKENS, nonterminals.
  const char*
  const DevilParser::yytname_[] =
  {
  "\"end of file\"", "error", "\"invalid token\"", "\"identifier\"",
  "\"enum type name\"", "\"integer constant\"", "\"bit constant\"",
  "\"float constant\"", "\"double constant\"", "\"string constant\"",
  "\"heredoc string\"", "\"character constant\"", "\"+\"", "\"-\"",
  "\"*\"", "\"/\"", "\"%\"", "\"=\"", "\".\"", "\"==\"", "\"!=\"", "\"<\"",
  "\">\"", "\"<=\"", "\">=\"", "\"<<\"", "\">>\"", "\">>>\"", "\"&\"",
  "\"|\"", "\"^\"", "\"~\"", "\"&&\"", "\"||\"", "\"^^\"", "\"!\"",
  "\"++\"", "\"--\"", "\"?\"", "\"@\"", "\":\"", "\";\"", "\",\"",
  "\"::\"", "\"{\"", "\"}\"", "\"(\"", "\")\"", "\"[\"", "\"]\"", "\"+=\"",
  "\"-=\"", "\"*=\"", "\"/=\"", "\"%=\"", "\"|=\"", "\"&=\"", "\"^=\"",
  "\"<<=\"", "\">>=\"", "\">>>=\"", "\"cast\"", "\"if\"", "\"else\"",
  "\"while\"", "\"do\"", "\"for\"", "\"switch\"", "\"case\"",
  "\"default\"", "\"enum\"", "\"return\"", "\"goto\"", "\"break\"",
  "\"continue\"", "\"true\"", "\"false\"", "\"func\"", "\"bool\"",
  "\"string\"", "\"int\"", "\"uint\"", "\"int8\"", "\"uint8\"",
  "\"int16\"", "\"uint16\"", "\"float\"", "\"void\"", "\"double\"",
  "\"int64\"", "\"uint64\"", "\"package\"", "\"import\"", "\"public\"",
  "\"native\"", "\"const\"", "\"class\"", "\"interface\"", "\"private\"",
  "\"in\"", "\"inout\"", "\"out\"", "\"null\"", "NEG", "CASTP", "NOELSE",
  "$accept", "program", "package_decl", "import_list", "import_decl",
  "top_items", "top_item", "$@1", "$@2", "top_decl", "native_decl",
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
       0,   180,   180,   184,   192,   193,   197,   205,   206,   210,
     210,   211,   211,   215,   216,   217,   223,   233,   234,   243,
     242,   258,   257,   271,   272,   276,   277,   281,   282,   283,
     287,   293,   301,   306,   311,   316,   321,   335,   347,   354,
     361,   362,   370,   371,   379,   380,   381,   385,   386,   390,
     397,   398,   399,   400,   401,   402,   403,   404,   405,   406,
     407,   408,   412,   419,   420,   424,   432,   436,   445,   452,
     459,   467,   468,   469,   473,   474,   478,   479,   483,   490,
     491,   496,   509,   519,   526,   530,   534,   541,   548,   552,
     556,   557,   563,   564,   565,   566,   567,   568,   569,   570,
     571,   572,   576,   577,   583,   584,   588,   595,   604,   605,
     611,   612,   613,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   629,   630,
     631,   639,   640,   641,   642,   646,   647,   648,   649,   650,
     651,   652,   653,   654,   655,   660,   664,   669,   674,   679,
     683,   688,   696,   697,   701,   707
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
#line 2749 "generated/DevilParser.cpp"

#line 714 "DevilParser.y"

