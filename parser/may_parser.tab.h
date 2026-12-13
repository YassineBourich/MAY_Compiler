/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_MAY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_MAY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ID = 258,                      /* ID  */
    INT = 259,                     /* INT  */
    FLOAT = 260,                   /* FLOAT  */
    STRING = 261,                  /* STRING  */
    CHAR = 262,                    /* CHAR  */
    RAW_STRING = 263,              /* RAW_STRING  */
    BREAK = 264,                   /* BREAK  */
    CASE = 265,                    /* CASE  */
    CONST = 266,                   /* CONST  */
    CONTINUE = 267,                /* CONTINUE  */
    DEFAULT = 268,                 /* DEFAULT  */
    DO = 269,                      /* DO  */
    ELSE = 270,                    /* ELSE  */
    FOR = 271,                     /* FOR  */
    IF = 272,                      /* IF  */
    PROGRAM = 273,                 /* PROGRAM  */
    RETURN = 274,                  /* RETURN  */
    STRUCT = 275,                  /* STRUCT  */
    SWITCH = 276,                  /* SWITCH  */
    VAR = 277,                     /* VAR  */
    WHILE = 278,                   /* WHILE  */
    AND_ASSIGN = 279,              /* AND_ASSIGN  */
    OR_ASSIGN = 280,               /* OR_ASSIGN  */
    XOR_ASSIGN = 281,              /* XOR_ASSIGN  */
    AND = 282,                     /* AND  */
    OR = 283,                      /* OR  */
    XOR = 284,                     /* XOR  */
    NOT = 285,                     /* NOT  */
    BIT_CLEAR = 286,               /* BIT_CLEAR  */
    SLL = 287,                     /* SLL  */
    SRL = 288,                     /* SRL  */
    SRA = 289,                     /* SRA  */
    SLL_ASSIGN = 290,              /* SLL_ASSIGN  */
    SRL_ASSIGN = 291,              /* SRL_ASSIGN  */
    SRA_ASSIGN = 292,              /* SRA_ASSIGN  */
    CLEAR_ASSIGN = 293,            /* CLEAR_ASSIGN  */
    BITWISE_AND = 294,             /* BITWISE_AND  */
    BITWISE_OR = 295,              /* BITWISE_OR  */
    BITWISE_XOR = 296,             /* BITWISE_XOR  */
    BITWISE_NOT = 297,             /* BITWISE_NOT  */
    EQ = 298,                      /* EQ  */
    NE = 299,                      /* NE  */
    LE = 300,                      /* LE  */
    GE = 301,                      /* GE  */
    ASSIGN = 302,                  /* ASSIGN  */
    LT = 303,                      /* LT  */
    GT = 304,                      /* GT  */
    INCREMENT = 305,               /* INCREMENT  */
    DECREMENT = 306,               /* DECREMENT  */
    PLUS_ASSIGN = 307,             /* PLUS_ASSIGN  */
    MINUS_ASSIGN = 308,            /* MINUS_ASSIGN  */
    STAR_ASSIGN = 309,             /* STAR_ASSIGN  */
    SLASH_ASSIGN = 310,            /* SLASH_ASSIGN  */
    MOD_ASSIGN = 311,              /* MOD_ASSIGN  */
    PLUS = 312,                    /* PLUS  */
    MINUS = 313,                   /* MINUS  */
    STAR = 314,                    /* STAR  */
    SLASH = 315,                   /* SLASH  */
    MOD = 316,                     /* MOD  */
    LPAREN = 317,                  /* LPAREN  */
    RPAREN = 318,                  /* RPAREN  */
    LBRACKET = 319,                /* LBRACKET  */
    RBRACKET = 320,                /* RBRACKET  */
    LBRACE = 321,                  /* LBRACE  */
    RBRACE = 322,                  /* RBRACE  */
    COMMA = 323,                   /* COMMA  */
    ELLIPSIS = 324,                /* ELLIPSIS  */
    DOT = 325,                     /* DOT  */
    COLON = 326,                   /* COLON  */
    SEMI = 327,                    /* SEMI  */
    BAD_CHAR = 328                 /* BAD_CHAR  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 18 "parser/may_parser.y"
 AstNode *node; 

#line 140 "parser/may_parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (void);


#endif /* !YY_YY_PARSER_MAY_PARSER_TAB_H_INCLUDED  */
