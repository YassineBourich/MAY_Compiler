/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser/may_parser.y"

#include <stdio.h>
#include "ast.h"

int yylex(void);
void yyerror(const char *message);

int frontend_error_count = 0;
int lexer_last_bad_char = 0;
AstNode *root = NULL;

#define POS(loc) ((SourcePos){ (loc).first_line, (loc).first_column })

#line 85 "parser/may_parser.tab.c"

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

#include "may_parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ID = 3,                         /* ID  */
  YYSYMBOL_INT = 4,                        /* INT  */
  YYSYMBOL_FLOAT = 5,                      /* FLOAT  */
  YYSYMBOL_STRING = 6,                     /* STRING  */
  YYSYMBOL_CHAR = 7,                       /* CHAR  */
  YYSYMBOL_RAW_STRING = 8,                 /* RAW_STRING  */
  YYSYMBOL_BREAK = 9,                      /* BREAK  */
  YYSYMBOL_CASE = 10,                      /* CASE  */
  YYSYMBOL_CONST = 11,                     /* CONST  */
  YYSYMBOL_CONTINUE = 12,                  /* CONTINUE  */
  YYSYMBOL_DEFAULT = 13,                   /* DEFAULT  */
  YYSYMBOL_DO = 14,                        /* DO  */
  YYSYMBOL_ELSE = 15,                      /* ELSE  */
  YYSYMBOL_FOR = 16,                       /* FOR  */
  YYSYMBOL_IF = 17,                        /* IF  */
  YYSYMBOL_PROGRAM = 18,                   /* PROGRAM  */
  YYSYMBOL_RETURN = 19,                    /* RETURN  */
  YYSYMBOL_STRUCT = 20,                    /* STRUCT  */
  YYSYMBOL_SWITCH = 21,                    /* SWITCH  */
  YYSYMBOL_VAR = 22,                       /* VAR  */
  YYSYMBOL_WHILE = 23,                     /* WHILE  */
  YYSYMBOL_AND_ASSIGN = 24,                /* AND_ASSIGN  */
  YYSYMBOL_OR_ASSIGN = 25,                 /* OR_ASSIGN  */
  YYSYMBOL_XOR_ASSIGN = 26,                /* XOR_ASSIGN  */
  YYSYMBOL_AND = 27,                       /* AND  */
  YYSYMBOL_OR = 28,                        /* OR  */
  YYSYMBOL_XOR = 29,                       /* XOR  */
  YYSYMBOL_NOT = 30,                       /* NOT  */
  YYSYMBOL_BIT_CLEAR = 31,                 /* BIT_CLEAR  */
  YYSYMBOL_SLL = 32,                       /* SLL  */
  YYSYMBOL_SRL = 33,                       /* SRL  */
  YYSYMBOL_SRA = 34,                       /* SRA  */
  YYSYMBOL_SLL_ASSIGN = 35,                /* SLL_ASSIGN  */
  YYSYMBOL_SRL_ASSIGN = 36,                /* SRL_ASSIGN  */
  YYSYMBOL_SRA_ASSIGN = 37,                /* SRA_ASSIGN  */
  YYSYMBOL_CLEAR_ASSIGN = 38,              /* CLEAR_ASSIGN  */
  YYSYMBOL_BITWISE_AND = 39,               /* BITWISE_AND  */
  YYSYMBOL_BITWISE_OR = 40,                /* BITWISE_OR  */
  YYSYMBOL_BITWISE_XOR = 41,               /* BITWISE_XOR  */
  YYSYMBOL_BITWISE_NOT = 42,               /* BITWISE_NOT  */
  YYSYMBOL_EQ = 43,                        /* EQ  */
  YYSYMBOL_NE = 44,                        /* NE  */
  YYSYMBOL_LE = 45,                        /* LE  */
  YYSYMBOL_GE = 46,                        /* GE  */
  YYSYMBOL_ASSIGN = 47,                    /* ASSIGN  */
  YYSYMBOL_LT = 48,                        /* LT  */
  YYSYMBOL_GT = 49,                        /* GT  */
  YYSYMBOL_INCREMENT = 50,                 /* INCREMENT  */
  YYSYMBOL_DECREMENT = 51,                 /* DECREMENT  */
  YYSYMBOL_PLUS_ASSIGN = 52,               /* PLUS_ASSIGN  */
  YYSYMBOL_MINUS_ASSIGN = 53,              /* MINUS_ASSIGN  */
  YYSYMBOL_STAR_ASSIGN = 54,               /* STAR_ASSIGN  */
  YYSYMBOL_SLASH_ASSIGN = 55,              /* SLASH_ASSIGN  */
  YYSYMBOL_MOD_ASSIGN = 56,                /* MOD_ASSIGN  */
  YYSYMBOL_PLUS = 57,                      /* PLUS  */
  YYSYMBOL_MINUS = 58,                     /* MINUS  */
  YYSYMBOL_STAR = 59,                      /* STAR  */
  YYSYMBOL_SLASH = 60,                     /* SLASH  */
  YYSYMBOL_MOD = 61,                       /* MOD  */
  YYSYMBOL_LPAREN = 62,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 63,                    /* RPAREN  */
  YYSYMBOL_LBRACKET = 64,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 65,                  /* RBRACKET  */
  YYSYMBOL_LBRACE = 66,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 67,                    /* RBRACE  */
  YYSYMBOL_COMMA = 68,                     /* COMMA  */
  YYSYMBOL_ELLIPSIS = 69,                  /* ELLIPSIS  */
  YYSYMBOL_DOT = 70,                       /* DOT  */
  YYSYMBOL_COLON = 71,                     /* COLON  */
  YYSYMBOL_SEMI = 72,                      /* SEMI  */
  YYSYMBOL_BAD_CHAR = 73,                  /* BAD_CHAR  */
  YYSYMBOL_YYACCEPT = 74,                  /* $accept  */
  YYSYMBOL_program = 75,                   /* program  */
  YYSYMBOL_stmt_list = 76,                 /* stmt_list  */
  YYSYMBOL_stmt = 77,                      /* stmt  */
  YYSYMBOL_decl_stmt = 78,                 /* decl_stmt  */
  YYSYMBOL_init_stmt = 79,                 /* init_stmt  */
  YYSYMBOL_initialization = 80,            /* initialization  */
  YYSYMBOL_var_init = 81,                  /* var_init  */
  YYSYMBOL_const_init = 82,                /* const_init  */
  YYSYMBOL_assign_stmt = 83,               /* assign_stmt  */
  YYSYMBOL_assign_instruction = 84,        /* assign_instruction  */
  YYSYMBOL_struct_decl = 85,               /* struct_decl  */
  YYSYMBOL_fields_decl_list = 86,          /* fields_decl_list  */
  YYSYMBOL_func_decl = 87,                 /* func_decl  */
  YYSYMBOL_params_list = 88,               /* params_list  */
  YYSYMBOL_param_list_items = 89,          /* param_list_items  */
  YYSYMBOL_variadic_params = 90,           /* variadic_params  */
  YYSYMBOL_func_call_stmt = 91,            /* func_call_stmt  */
  YYSYMBOL_func_call = 92,                 /* func_call  */
  YYSYMBOL_args_list = 93,                 /* args_list  */
  YYSYMBOL_arg_list_items = 94,            /* arg_list_items  */
  YYSYMBOL_if_stmt = 95,                   /* if_stmt  */
  YYSYMBOL_raw_if_stmt = 96,               /* raw_if_stmt  */
  YYSYMBOL_else_if_stmt_list = 97,         /* else_if_stmt_list  */
  YYSYMBOL_else_stmt = 98,                 /* else_stmt  */
  YYSYMBOL_switch_stmt = 99,               /* switch_stmt  */
  YYSYMBOL_switch_cases = 100,             /* switch_cases  */
  YYSYMBOL_switch_cases_list = 101,        /* switch_cases_list  */
  YYSYMBOL_default_case = 102,             /* default_case  */
  YYSYMBOL_iter_stmt = 103,                /* iter_stmt  */
  YYSYMBOL_for_loop = 104,                 /* for_loop  */
  YYSYMBOL_for_loop_arguments = 105,       /* for_loop_arguments  */
  YYSYMBOL_iterator_init = 106,            /* iterator_init  */
  YYSYMBOL_stopping_cond = 107,            /* stopping_cond  */
  YYSYMBOL_iterator_update = 108,          /* iterator_update  */
  YYSYMBOL_while_loop = 109,               /* while_loop  */
  YYSYMBOL_do_while_loop = 110,            /* do_while_loop  */
  YYSYMBOL_return_stmt = 111,              /* return_stmt  */
  YYSYMBOL_expr_stmt = 112,                /* expr_stmt  */
  YYSYMBOL_block_stmt = 113,               /* block_stmt  */
  YYSYMBOL_expr = 114,                     /* expr  */
  YYSYMBOL_term_5 = 115,                   /* term_5  */
  YYSYMBOL_term_4 = 116,                   /* term_4  */
  YYSYMBOL_term_3 = 117,                   /* term_3  */
  YYSYMBOL_term_2 = 118,                   /* term_2  */
  YYSYMBOL_term_1 = 119,                   /* term_1  */
  YYSYMBOL_term_0 = 120,                   /* term_0  */
  YYSYMBOL_attribute_access = 121,         /* attribute_access  */
  YYSYMBOL_struct_init = 122,              /* struct_init  */
  YYSYMBOL_array_init = 123,               /* array_init  */
  YYSYMBOL_values_list = 124,              /* values_list  */
  YYSYMBOL_condition = 125                 /* condition  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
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


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   318

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  74
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  52
/* YYNRULES -- Number of rules.  */
#define YYNRULES  136
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  255

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   328


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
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
      65,    66,    67,    68,    69,    70,    71,    72,    73
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    46,    46,    50,    51,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      74,    79,    83,    84,    88,    89,    93,    94,    99,   103,
     105,   106,   107,   108,   109,   111,   112,   113,   115,   116,
     117,   118,   120,   121,   126,   131,   132,   137,   142,   143,
     144,   148,   149,   153,   158,   162,   166,   167,   171,   172,
     177,   182,   187,   188,   193,   194,   199,   204,   208,   209,
     214,   215,   220,   221,   222,   226,   231,   236,   237,   241,
     242,   246,   247,   251,   256,   262,   267,   272,   277,   278,
     282,   283,   287,   288,   292,   293,   294,   295,   296,   297,
     298,   302,   303,   304,   305,   306,   310,   311,   312,   313,
     314,   315,   316,   317,   318,   322,   323,   324,   325,   326,
     327,   329,   330,   331,   333,   335,   336,   337,   338,   339,
     343,   347,   351,   355,   356,   357,   361
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "ID", "INT", "FLOAT",
  "STRING", "CHAR", "RAW_STRING", "BREAK", "CASE", "CONST", "CONTINUE",
  "DEFAULT", "DO", "ELSE", "FOR", "IF", "PROGRAM", "RETURN", "STRUCT",
  "SWITCH", "VAR", "WHILE", "AND_ASSIGN", "OR_ASSIGN", "XOR_ASSIGN", "AND",
  "OR", "XOR", "NOT", "BIT_CLEAR", "SLL", "SRL", "SRA", "SLL_ASSIGN",
  "SRL_ASSIGN", "SRA_ASSIGN", "CLEAR_ASSIGN", "BITWISE_AND", "BITWISE_OR",
  "BITWISE_XOR", "BITWISE_NOT", "EQ", "NE", "LE", "GE", "ASSIGN", "LT",
  "GT", "INCREMENT", "DECREMENT", "PLUS_ASSIGN", "MINUS_ASSIGN",
  "STAR_ASSIGN", "SLASH_ASSIGN", "MOD_ASSIGN", "PLUS", "MINUS", "STAR",
  "SLASH", "MOD", "LPAREN", "RPAREN", "LBRACKET", "RBRACKET", "LBRACE",
  "RBRACE", "COMMA", "ELLIPSIS", "DOT", "COLON", "SEMI", "BAD_CHAR",
  "$accept", "program", "stmt_list", "stmt", "decl_stmt", "init_stmt",
  "initialization", "var_init", "const_init", "assign_stmt",
  "assign_instruction", "struct_decl", "fields_decl_list", "func_decl",
  "params_list", "param_list_items", "variadic_params", "func_call_stmt",
  "func_call", "args_list", "arg_list_items", "if_stmt", "raw_if_stmt",
  "else_if_stmt_list", "else_stmt", "switch_stmt", "switch_cases",
  "switch_cases_list", "default_case", "iter_stmt", "for_loop",
  "for_loop_arguments", "iterator_init", "stopping_cond",
  "iterator_update", "while_loop", "do_while_loop", "return_stmt",
  "expr_stmt", "block_stmt", "expr", "term_5", "term_4", "term_3",
  "term_2", "term_1", "term_0", "attribute_access", "struct_init",
  "array_init", "values_list", "condition", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-91)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      22,    10,    74,     6,   -91,   -91,   246,   114,   -91,   -91,
     -91,   -91,   -91,    12,    42,    24,    28,    35,    38,   115,
     106,    49,   125,    73,   115,   115,   115,   115,   115,   -91,
     -91,   -91,   -91,   -91,    64,   -91,   -91,   -91,    65,   -91,
     -91,   -91,    69,   -91,   -91,   -91,   -91,   -91,   -91,   -91,
     -91,   -91,   -91,    -5,   113,   116,    81,    41,   174,   -26,
     -91,   -91,   -91,    21,   115,   115,   115,   115,   115,   115,
     115,   115,   -91,   -91,   115,   115,   115,   115,   115,   115,
     115,   -91,   143,   144,   -91,   130,    70,   115,   -25,   -91,
      -2,    88,   153,   111,   115,   -26,   -26,   -26,     3,   131,
     -53,    13,   -91,   -91,   -91,   145,   115,   -91,   115,   115,
     115,   115,   115,   115,   115,   115,   115,   115,   115,   115,
     115,   115,   115,   115,   115,   115,   115,   115,   115,   159,
     115,   160,   -91,   131,   131,   131,   131,   131,   131,   131,
     131,   131,   131,   131,   131,   131,   108,   104,   131,    47,
     127,   128,   120,   175,   -91,   123,   121,   131,   124,   -91,
     -91,   132,   115,   133,   -91,   -91,   115,   -91,    -3,   -91,
     113,   116,    81,    41,    41,    41,    41,    41,    41,   174,
     174,   174,   174,   -26,   -26,   -26,   -26,   -26,   -26,   -26,
     -26,     0,   -91,   131,   194,   136,   141,   -91,   -91,   115,
     -91,   115,   115,   115,   163,    28,   115,    28,     5,   148,
     131,    28,   131,   -91,   -91,   -91,   142,    28,   219,   131,
     131,   131,   164,   -91,   151,   -91,   -91,   223,   156,   -91,
     -91,   -91,   -91,   -91,   227,   166,   228,   167,   -91,   169,
      29,   -91,   -91,   165,   -91,   -91,   -91,   115,   161,   -91,
     -17,   -91,   -91,   246,   246
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     1,     3,     2,   115,   116,   117,
     118,   120,   119,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   133,     3,
      19,     4,     5,     6,     0,    22,    23,     7,     0,     8,
       9,    10,   126,    11,    62,    12,    13,    72,    73,    74,
      14,    15,    16,     0,    88,    90,    92,    94,   101,   106,
     127,   128,   129,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    42,    43,     0,     0,     0,     0,     0,    56,
     133,    17,     0,     0,    18,     0,    77,     0,   115,   126,
       0,     0,     0,     0,     0,   122,   123,   121,     0,   134,
       0,     0,    21,    28,    54,    64,     0,    86,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    48,    20,    35,    36,    37,    38,    39,    40,    41,
      29,    30,    31,    32,    33,    34,     0,    57,    58,     0,
       0,     0,     0,     0,    78,     0,     0,   136,     0,    85,
      45,     0,     0,     0,   124,   132,     0,    87,     0,    60,
      89,    91,    93,    95,    96,    97,    98,    99,   100,   104,
     105,   102,   103,   110,   112,   113,   114,   111,   107,   108,
     109,     0,   130,    24,     0,     0,    49,    50,    55,     0,
     131,     0,     0,     0,     0,     0,    79,     0,     0,     0,
      25,     0,   135,    63,    65,   125,    51,     0,     0,    59,
      26,    27,     0,    75,     0,    80,    61,     0,     0,    46,
      68,    83,    53,    47,     0,     0,    81,     0,    44,     0,
      70,    52,    84,     0,    82,    76,    66,     0,     0,    67,
       0,     3,     3,    71,    69
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -91,   -91,   -27,   -91,    32,   -91,   -91,   155,   -91,   -91,
       1,   -91,   -91,   -91,   -91,   -91,   -91,   -91,    -6,   -91,
     -91,   -91,    75,   -91,   -91,   -91,   -91,   -91,   -91,   -91,
     -91,   -91,   -91,   -91,   -91,   -91,   -91,   -91,   -91,   -13,
     -18,   138,   134,   137,   -24,    15,   -19,   -91,   -91,   -91,
     176,   -90
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     2,     6,    31,    32,    33,    34,    35,    36,    37,
      38,    39,   208,    40,   195,   196,   197,    41,    89,   146,
     147,    43,    44,   105,   169,    45,   239,   240,   249,    46,
      47,   155,   156,   224,   245,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
     100,   158
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      42,    90,   101,    85,   163,    95,    96,    97,   227,    98,
      99,   106,   165,     3,    18,   166,     7,     8,     9,    10,
      11,    12,    13,   106,    14,    15,   106,    16,   106,    17,
      18,   106,    19,    20,    21,    22,    23,    79,   128,   247,
       1,    80,   248,    24,   129,    82,   133,   134,   135,   136,
     137,   138,   139,   140,   252,    25,   141,   142,   143,   144,
     145,   148,    99,    29,    83,   215,   164,   107,   130,   157,
     159,    26,   228,   153,     4,    27,   157,    28,     5,    29,
     167,   116,   117,   131,    81,    30,   173,   174,   175,   176,
     177,   178,    22,   132,    29,    42,    84,    86,   118,   119,
      87,   183,   184,   185,   186,   187,   188,   189,   190,    91,
     191,    92,   193,   222,   200,   166,   225,    63,    88,     8,
       9,    10,    11,    12,   110,   111,   112,   113,    93,   114,
     115,   179,   180,   181,   182,    94,   102,   103,    64,    65,
      66,   104,   108,   109,   210,    24,   150,   151,   212,    67,
      68,    69,    70,   152,   160,   214,   161,    25,   162,   106,
     168,    71,   192,   194,    72,    73,    74,    75,    76,    77,
      78,   198,   199,    26,   201,   202,    79,    27,   204,    28,
      80,   219,   203,   220,   221,   157,   205,   207,   157,    64,
      65,    66,   223,   206,   226,   209,   211,   216,   231,   217,
      67,    68,    69,    70,   233,   120,   121,   122,   123,   218,
     130,   232,    71,   124,   230,    72,    73,    74,    75,    76,
      77,    78,   234,   236,   253,   254,   237,   235,   238,   250,
     241,   243,   251,   125,   126,   127,   246,   244,   242,   132,
     229,   154,   171,   213,   170,     0,   172,    42,    42,     7,
       8,     9,    10,    11,    12,    13,   149,    14,    15,     0,
      16,     0,    17,    18,     0,    19,    20,    21,    22,    23,
       0,     0,     0,     0,     0,     0,    24,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    25,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    26,     0,     0,     0,    27,     0,
      28,     0,    29,     0,     0,     0,     0,     0,    30
};

static const yytype_int16 yycheck[] =
{
       6,    19,    29,    16,    94,    24,    25,    26,     3,    27,
      28,    28,    65,     3,    17,    68,     3,     4,     5,     6,
       7,     8,     9,    28,    11,    12,    28,    14,    28,    16,
      17,    28,    19,    20,    21,    22,    23,    62,    64,    10,
      18,    66,    13,    30,    70,     3,    64,    65,    66,    67,
      68,    69,    70,    71,    71,    42,    74,    75,    76,    77,
      78,    79,    80,    66,    22,    65,    63,    72,    47,    87,
      72,    58,    67,     3,     0,    62,    94,    64,    72,    66,
      67,    40,    41,    62,    72,    72,   110,   111,   112,   113,
     114,   115,    22,    72,    66,   101,    72,    62,    57,    58,
      62,   120,   121,   122,   123,   124,   125,   126,   127,     3,
     128,    62,   130,   203,    67,    68,   206,     3,     3,     4,
       5,     6,     7,     8,    43,    44,    45,    46,     3,    48,
      49,   116,   117,   118,   119,    62,    72,    72,    24,    25,
      26,    72,    29,    27,   162,    30,     3,     3,   166,    35,
      36,    37,    38,    23,    66,   168,     3,    42,    47,    28,
      15,    47,     3,     3,    50,    51,    52,    53,    54,    55,
      56,    63,    68,    58,    47,    47,    62,    62,     3,    64,
      66,   199,    62,   201,   202,   203,    63,    63,   206,    24,
      25,    26,   205,    72,   207,    63,    63,     3,   211,    63,
      35,    36,    37,    38,   217,    31,    32,    33,    34,    68,
      47,    69,    47,    39,    66,    50,    51,    52,    53,    54,
      55,    56,     3,    72,   251,   252,     3,    63,    72,   247,
       3,     3,    71,    59,    60,    61,    67,   236,    72,    72,
     208,    86,   108,   168,   106,    -1,   109,   253,   254,     3,
       4,     5,     6,     7,     8,     9,    80,    11,    12,    -1,
      14,    -1,    16,    17,    -1,    19,    20,    21,    22,    23,
      -1,    -1,    -1,    -1,    -1,    -1,    30,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    42,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    58,    -1,    -1,    -1,    62,    -1,
      64,    -1,    66,    -1,    -1,    -1,    -1,    -1,    72
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    18,    75,     3,     0,    72,    76,     3,     4,     5,
       6,     7,     8,     9,    11,    12,    14,    16,    17,    19,
      20,    21,    22,    23,    30,    42,    58,    62,    64,    66,
      72,    77,    78,    79,    80,    81,    82,    83,    84,    85,
      87,    91,    92,    95,    96,    99,   103,   104,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   118,   119,   120,
     121,   122,   123,     3,    24,    25,    26,    35,    36,    37,
      38,    47,    50,    51,    52,    53,    54,    55,    56,    62,
      66,    72,     3,    22,    72,   113,    62,    62,     3,    92,
     114,     3,    62,     3,    62,   120,   120,   120,   114,   114,
     124,    76,    72,    72,    72,    97,    28,    72,    29,    27,
      43,    44,    45,    46,    48,    49,    40,    41,    57,    58,
      31,    32,    33,    34,    39,    59,    60,    61,    64,    70,
      47,    62,    72,   114,   114,   114,   114,   114,   114,   114,
     114,   114,   114,   114,   114,   114,    93,    94,   114,   124,
       3,     3,    23,     3,    81,   105,   106,   114,   125,    72,
      66,     3,    47,   125,    63,    65,    68,    67,    15,    98,
     115,   116,   117,   118,   118,   118,   118,   118,   118,   119,
     119,   119,   119,   120,   120,   120,   120,   120,   120,   120,
     120,   114,     3,   114,     3,    88,    89,    90,    63,    68,
      67,    47,    47,    62,     3,    63,    72,    63,    86,    63,
     114,    63,   114,    96,   113,    65,     3,    63,    68,   114,
     114,   114,   125,   113,   107,   125,   113,     3,    67,    78,
      66,   113,    69,   113,     3,    63,    72,     3,    72,   100,
     101,     3,    72,     3,    84,   108,    67,    10,    13,   102,
     114,    71,    71,    76,    76
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    74,    75,    76,    76,    77,    77,    77,    77,    77,
      77,    77,    77,    77,    77,    77,    77,    77,    77,    77,
      78,    79,    80,    80,    81,    81,    82,    82,    83,    84,
      84,    84,    84,    84,    84,    84,    84,    84,    84,    84,
      84,    84,    84,    84,    85,    86,    86,    87,    88,    88,
      88,    89,    89,    90,    91,    92,    93,    93,    94,    94,
      95,    96,    97,    97,    98,    98,    99,   100,   101,   101,
     102,   102,   103,   103,   103,   104,   105,   106,   106,   107,
     107,   108,   108,   109,   110,   111,   112,   113,   114,   114,
     115,   115,   116,   116,   117,   117,   117,   117,   117,   117,
     117,   118,   118,   118,   118,   118,   119,   119,   119,   119,
     119,   119,   119,   119,   119,   120,   120,   120,   120,   120,
     120,   120,   120,   120,   120,   120,   120,   120,   120,   120,
     121,   122,   123,   124,   124,   124,   125
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     4,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     2,     2,     1,
       3,     2,     1,     1,     4,     4,     5,     5,     2,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     2,     2,     6,     0,     2,     6,     0,     1,
       1,     2,     4,     3,     2,     4,     0,     1,     1,     3,
       3,     5,     0,     3,     0,     2,     7,     2,     0,     5,
       0,     3,     1,     1,     1,     5,     5,     0,     1,     0,
       1,     0,     1,     5,     7,     3,     2,     3,     1,     3,
       1,     3,     1,     3,     1,     3,     3,     3,     3,     3,
       3,     1,     3,     3,     3,     3,     1,     3,     3,     3,
       3,     3,     3,     3,     3,     1,     1,     1,     1,     1,
       1,     2,     2,     2,     3,     4,     1,     1,     1,     1,
       3,     4,     3,     0,     1,     3,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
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
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: PROGRAM ID SEMI stmt_list  */
#line 46 "parser/may_parser.y"
                                      { root = ast_node(AST_PROGRAM, (yyvsp[0].node), NULL, POS((yylsp[-3]))); }
#line 1784 "parser/may_parser.tab.c"
    break;

  case 3: /* stmt_list: %empty  */
#line 50 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 1790 "parser/may_parser.tab.c"
    break;

  case 4: /* stmt_list: stmt_list stmt  */
#line 51 "parser/may_parser.y"
                                      { (yyval.node) = ast_append((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1796 "parser/may_parser.tab.c"
    break;

  case 5: /* stmt: decl_stmt  */
#line 55 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1802 "parser/may_parser.tab.c"
    break;

  case 6: /* stmt: init_stmt  */
#line 56 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1808 "parser/may_parser.tab.c"
    break;

  case 7: /* stmt: assign_stmt  */
#line 57 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1814 "parser/may_parser.tab.c"
    break;

  case 8: /* stmt: struct_decl  */
#line 58 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1820 "parser/may_parser.tab.c"
    break;

  case 9: /* stmt: func_decl  */
#line 59 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1826 "parser/may_parser.tab.c"
    break;

  case 10: /* stmt: func_call_stmt  */
#line 60 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1832 "parser/may_parser.tab.c"
    break;

  case 11: /* stmt: if_stmt  */
#line 61 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1838 "parser/may_parser.tab.c"
    break;

  case 12: /* stmt: switch_stmt  */
#line 62 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1844 "parser/may_parser.tab.c"
    break;

  case 13: /* stmt: iter_stmt  */
#line 63 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1850 "parser/may_parser.tab.c"
    break;

  case 14: /* stmt: return_stmt  */
#line 64 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1856 "parser/may_parser.tab.c"
    break;

  case 15: /* stmt: expr_stmt  */
#line 65 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1862 "parser/may_parser.tab.c"
    break;

  case 16: /* stmt: block_stmt  */
#line 66 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1868 "parser/may_parser.tab.c"
    break;

  case 17: /* stmt: BREAK SEMI  */
#line 67 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_BREAK, NULL, NULL, POS((yylsp[-1]))); }
#line 1874 "parser/may_parser.tab.c"
    break;

  case 18: /* stmt: CONTINUE SEMI  */
#line 68 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_CONTINUE, NULL, NULL, POS((yylsp[-1]))); }
#line 1880 "parser/may_parser.tab.c"
    break;

  case 19: /* stmt: SEMI  */
#line 69 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 1886 "parser/may_parser.tab.c"
    break;

  case 20: /* decl_stmt: ID ID SEMI  */
#line 74 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_DECLARATION, (yyvsp[-2].node), (yyvsp[-1].node), POS((yylsp[-2]))); }
#line 1892 "parser/may_parser.tab.c"
    break;

  case 21: /* init_stmt: initialization SEMI  */
#line 79 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[-1].node); }
#line 1898 "parser/may_parser.tab.c"
    break;

  case 22: /* initialization: var_init  */
#line 83 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1904 "parser/may_parser.tab.c"
    break;

  case 23: /* initialization: const_init  */
#line 84 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 1910 "parser/may_parser.tab.c"
    break;

  case 24: /* var_init: ID ID ASSIGN expr  */
#line 88 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_VAR_INIT_TYPED, ast_node(AST_DECLARATION, (yyvsp[-3].node), (yyvsp[-2].node), POS((yylsp[-3]))), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1916 "parser/may_parser.tab.c"
    break;

  case 25: /* var_init: VAR ID ASSIGN expr  */
#line 89 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_VAR_INIT_IMPLICIT, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1922 "parser/may_parser.tab.c"
    break;

  case 26: /* const_init: CONST ID ID ASSIGN expr  */
#line 93 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_CONST_INIT_TYPED, ast_node(AST_DECLARATION, (yyvsp[-3].node), (yyvsp[-2].node), POS((yylsp[-3]))), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1928 "parser/may_parser.tab.c"
    break;

  case 27: /* const_init: CONST VAR ID ASSIGN expr  */
#line 94 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_CONST_INIT_IMPLICIT, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1934 "parser/may_parser.tab.c"
    break;

  case 28: /* assign_stmt: assign_instruction SEMI  */
#line 99 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[-1].node); }
#line 1940 "parser/may_parser.tab.c"
    break;

  case 29: /* assign_instruction: ID ASSIGN expr  */
#line 103 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1946 "parser/may_parser.tab.c"
    break;

  case 30: /* assign_instruction: ID PLUS_ASSIGN expr  */
#line 105 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_PLUS_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1952 "parser/may_parser.tab.c"
    break;

  case 31: /* assign_instruction: ID MINUS_ASSIGN expr  */
#line 106 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_MINUS_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1958 "parser/may_parser.tab.c"
    break;

  case 32: /* assign_instruction: ID STAR_ASSIGN expr  */
#line 107 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_STAR_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1964 "parser/may_parser.tab.c"
    break;

  case 33: /* assign_instruction: ID SLASH_ASSIGN expr  */
#line 108 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SLASH_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1970 "parser/may_parser.tab.c"
    break;

  case 34: /* assign_instruction: ID MOD_ASSIGN expr  */
#line 109 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_MOD_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1976 "parser/may_parser.tab.c"
    break;

  case 35: /* assign_instruction: ID AND_ASSIGN expr  */
#line 111 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_AND_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1982 "parser/may_parser.tab.c"
    break;

  case 36: /* assign_instruction: ID OR_ASSIGN expr  */
#line 112 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_OR_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1988 "parser/may_parser.tab.c"
    break;

  case 37: /* assign_instruction: ID XOR_ASSIGN expr  */
#line 113 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_XOR_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 1994 "parser/may_parser.tab.c"
    break;

  case 38: /* assign_instruction: ID SLL_ASSIGN expr  */
#line 115 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SLL_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2000 "parser/may_parser.tab.c"
    break;

  case 39: /* assign_instruction: ID SRL_ASSIGN expr  */
#line 116 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SRL_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2006 "parser/may_parser.tab.c"
    break;

  case 40: /* assign_instruction: ID SRA_ASSIGN expr  */
#line 117 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SRA_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2012 "parser/may_parser.tab.c"
    break;

  case 41: /* assign_instruction: ID CLEAR_ASSIGN expr  */
#line 118 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_CLEAR_ASSIGN, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2018 "parser/may_parser.tab.c"
    break;

  case 42: /* assign_instruction: ID INCREMENT  */
#line 120 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_INCREMENT, (yyvsp[-1].node), NULL, POS((yylsp[0]))); }
#line 2024 "parser/may_parser.tab.c"
    break;

  case 43: /* assign_instruction: ID DECREMENT  */
#line 121 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_DECREMENT, (yyvsp[-1].node), NULL, POS((yylsp[0]))); }
#line 2030 "parser/may_parser.tab.c"
    break;

  case 44: /* struct_decl: STRUCT ID LBRACE fields_decl_list RBRACE SEMI  */
#line 127 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_STRUCT_DECLARATION, (yyvsp[-4].node), (yyvsp[-2].node), POS((yylsp[-5]))); }
#line 2036 "parser/may_parser.tab.c"
    break;

  case 45: /* fields_decl_list: %empty  */
#line 131 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2042 "parser/may_parser.tab.c"
    break;

  case 46: /* fields_decl_list: fields_decl_list decl_stmt  */
#line 132 "parser/may_parser.y"
                                      { (yyval.node) = ast_append((yyvsp[-1].node), (yyvsp[0].node)); }
#line 2048 "parser/may_parser.tab.c"
    break;

  case 47: /* func_decl: ID ID LPAREN params_list RPAREN block_stmt  */
#line 138 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_FUNC_DECL, ast_node(AST_FUNC_HEADER, (yyvsp[-5].node), ast_node(AST_FUNC_NAME_PARAMS, (yyvsp[-4].node), (yyvsp[-2].node), POS((yylsp[-4]))), POS((yylsp[-5]))), (yyvsp[0].node), POS((yylsp[-5]))); }
#line 2054 "parser/may_parser.tab.c"
    break;

  case 48: /* params_list: %empty  */
#line 142 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2060 "parser/may_parser.tab.c"
    break;

  case 49: /* params_list: param_list_items  */
#line 143 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2066 "parser/may_parser.tab.c"
    break;

  case 50: /* params_list: variadic_params  */
#line 144 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2072 "parser/may_parser.tab.c"
    break;

  case 51: /* param_list_items: ID ID  */
#line 148 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_PARAM, (yyvsp[-1].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2078 "parser/may_parser.tab.c"
    break;

  case 52: /* param_list_items: param_list_items COMMA ID ID  */
#line 149 "parser/may_parser.y"
                                      { (yyval.node) = ast_append((yyvsp[-3].node), ast_node(AST_PARAM, (yyvsp[-1].node), (yyvsp[0].node), POS((yylsp[-1])))); }
#line 2084 "parser/may_parser.tab.c"
    break;

  case 53: /* variadic_params: ID ID ELLIPSIS  */
#line 153 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_VARIADIC_PARAM, (yyvsp[-2].node), (yyvsp[-1].node), POS((yylsp[-2]))); }
#line 2090 "parser/may_parser.tab.c"
    break;

  case 54: /* func_call_stmt: func_call SEMI  */
#line 158 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[-1].node); }
#line 2096 "parser/may_parser.tab.c"
    break;

  case 55: /* func_call: ID LPAREN args_list RPAREN  */
#line 162 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_FUNC_CALL, (yyvsp[-3].node), (yyvsp[-1].node), POS((yylsp[-3]))); }
#line 2102 "parser/may_parser.tab.c"
    break;

  case 56: /* args_list: %empty  */
#line 166 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2108 "parser/may_parser.tab.c"
    break;

  case 57: /* args_list: arg_list_items  */
#line 167 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2114 "parser/may_parser.tab.c"
    break;

  case 58: /* arg_list_items: expr  */
#line 171 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_ARGUMENT, (yyvsp[0].node), NULL, POS((yylsp[0]))); }
#line 2120 "parser/may_parser.tab.c"
    break;

  case 59: /* arg_list_items: arg_list_items COMMA expr  */
#line 172 "parser/may_parser.y"
                                      { (yyval.node) = ast_append((yyvsp[-2].node), ast_node(AST_ARGUMENT, (yyvsp[0].node), NULL, POS((yylsp[0])))); }
#line 2126 "parser/may_parser.tab.c"
    break;

  case 60: /* if_stmt: raw_if_stmt else_if_stmt_list else_stmt  */
#line 178 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_IF_STATEMENT, (yyvsp[-2].node), ast_append_last((yyvsp[-1].node), (yyvsp[0].node)), POS((yylsp[-2]))); }
#line 2132 "parser/may_parser.tab.c"
    break;

  case 61: /* raw_if_stmt: IF LPAREN condition RPAREN block_stmt  */
#line 183 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_RAW_IF, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-4]))); }
#line 2138 "parser/may_parser.tab.c"
    break;

  case 62: /* else_if_stmt_list: %empty  */
#line 187 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2144 "parser/may_parser.tab.c"
    break;

  case 63: /* else_if_stmt_list: else_if_stmt_list ELSE raw_if_stmt  */
#line 189 "parser/may_parser.y"
                                      { (yyval.node) = ast_append((yyvsp[-2].node), (yyvsp[0].node)); }
#line 2150 "parser/may_parser.tab.c"
    break;

  case 64: /* else_stmt: %empty  */
#line 193 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2156 "parser/may_parser.tab.c"
    break;

  case 65: /* else_stmt: ELSE block_stmt  */
#line 194 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_ELSE_BLOCK, (yyvsp[0].node), NULL, POS((yylsp[-1]))); }
#line 2162 "parser/may_parser.tab.c"
    break;

  case 66: /* switch_stmt: SWITCH LPAREN ID RPAREN LBRACE switch_cases RBRACE  */
#line 200 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SWITCH, (yyvsp[-4].node), (yyvsp[-1].node), POS((yylsp[-6]))); }
#line 2168 "parser/may_parser.tab.c"
    break;

  case 67: /* switch_cases: switch_cases_list default_case  */
#line 204 "parser/may_parser.y"
                                      { (yyval.node) = ast_append_last((yyvsp[-1].node), (yyvsp[0].node)); }
#line 2174 "parser/may_parser.tab.c"
    break;

  case 68: /* switch_cases_list: %empty  */
#line 208 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2180 "parser/may_parser.tab.c"
    break;

  case 69: /* switch_cases_list: switch_cases_list CASE expr COLON stmt_list  */
#line 210 "parser/may_parser.y"
                                      { (yyval.node) = ast_append((yyvsp[-4].node), ast_node(AST_SWITCH_CASE, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-3])))); }
#line 2186 "parser/may_parser.tab.c"
    break;

  case 70: /* default_case: %empty  */
#line 214 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2192 "parser/may_parser.tab.c"
    break;

  case 71: /* default_case: DEFAULT COLON stmt_list  */
#line 215 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SWITCH_DEFAULT, (yyvsp[0].node), NULL, POS((yylsp[-2]))); }
#line 2198 "parser/may_parser.tab.c"
    break;

  case 72: /* iter_stmt: for_loop  */
#line 220 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2204 "parser/may_parser.tab.c"
    break;

  case 73: /* iter_stmt: while_loop  */
#line 221 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2210 "parser/may_parser.tab.c"
    break;

  case 74: /* iter_stmt: do_while_loop  */
#line 222 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2216 "parser/may_parser.tab.c"
    break;

  case 75: /* for_loop: FOR LPAREN for_loop_arguments RPAREN block_stmt  */
#line 227 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_FOR, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-4]))); }
#line 2222 "parser/may_parser.tab.c"
    break;

  case 76: /* for_loop_arguments: iterator_init SEMI stopping_cond SEMI iterator_update  */
#line 232 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_FOR_ARGS, ast_node(AST_FOR_TRIPLET, (yyvsp[-4].node), (yyvsp[-2].node), POS((yylsp[-4]))), (yyvsp[0].node), POS((yylsp[-4]))); }
#line 2228 "parser/may_parser.tab.c"
    break;

  case 77: /* iterator_init: %empty  */
#line 236 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2234 "parser/may_parser.tab.c"
    break;

  case 78: /* iterator_init: var_init  */
#line 237 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2240 "parser/may_parser.tab.c"
    break;

  case 79: /* stopping_cond: %empty  */
#line 241 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2246 "parser/may_parser.tab.c"
    break;

  case 80: /* stopping_cond: condition  */
#line 242 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2252 "parser/may_parser.tab.c"
    break;

  case 81: /* iterator_update: %empty  */
#line 246 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2258 "parser/may_parser.tab.c"
    break;

  case 82: /* iterator_update: assign_instruction  */
#line 247 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2264 "parser/may_parser.tab.c"
    break;

  case 83: /* while_loop: WHILE LPAREN condition RPAREN block_stmt  */
#line 252 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_WHILE, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-4]))); }
#line 2270 "parser/may_parser.tab.c"
    break;

  case 84: /* do_while_loop: DO block_stmt WHILE LPAREN condition RPAREN SEMI  */
#line 257 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_DO_WHILE, (yyvsp[-5].node), (yyvsp[-2].node), POS((yylsp[-6]))); }
#line 2276 "parser/may_parser.tab.c"
    break;

  case 85: /* return_stmt: RETURN expr SEMI  */
#line 262 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_RETURN, (yyvsp[-1].node), NULL, POS((yylsp[-2]))); }
#line 2282 "parser/may_parser.tab.c"
    break;

  case 86: /* expr_stmt: expr SEMI  */
#line 267 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_EXPRESSION, (yyvsp[-1].node), NULL, POS((yylsp[-1]))); }
#line 2288 "parser/may_parser.tab.c"
    break;

  case 87: /* block_stmt: LBRACE stmt_list RBRACE  */
#line 272 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_BLOCK, (yyvsp[-1].node), NULL, POS((yylsp[-2]))); }
#line 2294 "parser/may_parser.tab.c"
    break;

  case 88: /* expr: term_5  */
#line 277 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2300 "parser/may_parser.tab.c"
    break;

  case 89: /* expr: expr OR term_5  */
#line 278 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_OR, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2306 "parser/may_parser.tab.c"
    break;

  case 90: /* term_5: term_4  */
#line 282 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2312 "parser/may_parser.tab.c"
    break;

  case 91: /* term_5: term_5 XOR term_4  */
#line 283 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_XOR, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2318 "parser/may_parser.tab.c"
    break;

  case 92: /* term_4: term_3  */
#line 287 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2324 "parser/may_parser.tab.c"
    break;

  case 93: /* term_4: term_4 AND term_3  */
#line 288 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_AND, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2330 "parser/may_parser.tab.c"
    break;

  case 94: /* term_3: term_2  */
#line 292 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2336 "parser/may_parser.tab.c"
    break;

  case 95: /* term_3: term_3 EQ term_2  */
#line 293 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_EQ, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2342 "parser/may_parser.tab.c"
    break;

  case 96: /* term_3: term_3 NE term_2  */
#line 294 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_NE, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2348 "parser/may_parser.tab.c"
    break;

  case 97: /* term_3: term_3 LE term_2  */
#line 295 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_LE, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2354 "parser/may_parser.tab.c"
    break;

  case 98: /* term_3: term_3 GE term_2  */
#line 296 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_GE, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2360 "parser/may_parser.tab.c"
    break;

  case 99: /* term_3: term_3 LT term_2  */
#line 297 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_LT, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2366 "parser/may_parser.tab.c"
    break;

  case 100: /* term_3: term_3 GT term_2  */
#line 298 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_GT, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2372 "parser/may_parser.tab.c"
    break;

  case 101: /* term_2: term_1  */
#line 302 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2378 "parser/may_parser.tab.c"
    break;

  case 102: /* term_2: term_2 PLUS term_1  */
#line 303 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_ADDITION, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2384 "parser/may_parser.tab.c"
    break;

  case 103: /* term_2: term_2 MINUS term_1  */
#line 304 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SUBTRACTION, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2390 "parser/may_parser.tab.c"
    break;

  case 104: /* term_2: term_2 BITWISE_OR term_1  */
#line 305 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_BITWISE_OR, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2396 "parser/may_parser.tab.c"
    break;

  case 105: /* term_2: term_2 BITWISE_XOR term_1  */
#line 306 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_BITWISE_XOR, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2402 "parser/may_parser.tab.c"
    break;

  case 106: /* term_1: term_0  */
#line 310 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2408 "parser/may_parser.tab.c"
    break;

  case 107: /* term_1: term_1 STAR term_0  */
#line 311 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_MUL, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2414 "parser/may_parser.tab.c"
    break;

  case 108: /* term_1: term_1 SLASH term_0  */
#line 312 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_DIV, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2420 "parser/may_parser.tab.c"
    break;

  case 109: /* term_1: term_1 MOD term_0  */
#line 313 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_MOD, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2426 "parser/may_parser.tab.c"
    break;

  case 110: /* term_1: term_1 BIT_CLEAR term_0  */
#line 314 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_BIT_CLEAR, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2432 "parser/may_parser.tab.c"
    break;

  case 111: /* term_1: term_1 BITWISE_AND term_0  */
#line 315 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_BITWISE_AND, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2438 "parser/may_parser.tab.c"
    break;

  case 112: /* term_1: term_1 SLL term_0  */
#line 316 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SHIFT_LIFT_LOGICAL, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2444 "parser/may_parser.tab.c"
    break;

  case 113: /* term_1: term_1 SRL term_0  */
#line 317 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SHIFT_RIGHT_LOGICAL, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2450 "parser/may_parser.tab.c"
    break;

  case 114: /* term_1: term_1 SRA term_0  */
#line 318 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_SHIFT_RIGHT_ARITHMETIC, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2456 "parser/may_parser.tab.c"
    break;

  case 115: /* term_0: ID  */
#line 322 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2462 "parser/may_parser.tab.c"
    break;

  case 116: /* term_0: INT  */
#line 323 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2468 "parser/may_parser.tab.c"
    break;

  case 117: /* term_0: FLOAT  */
#line 324 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2474 "parser/may_parser.tab.c"
    break;

  case 118: /* term_0: STRING  */
#line 325 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2480 "parser/may_parser.tab.c"
    break;

  case 119: /* term_0: RAW_STRING  */
#line 326 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2486 "parser/may_parser.tab.c"
    break;

  case 120: /* term_0: CHAR  */
#line 327 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2492 "parser/may_parser.tab.c"
    break;

  case 121: /* term_0: MINUS term_0  */
#line 329 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_ARITHMETIC_NEGATION, (yyvsp[0].node), NULL, POS((yylsp[-1]))); }
#line 2498 "parser/may_parser.tab.c"
    break;

  case 122: /* term_0: NOT term_0  */
#line 330 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_BOOLEAN_NEGATION, (yyvsp[0].node), NULL, POS((yylsp[-1]))); }
#line 2504 "parser/may_parser.tab.c"
    break;

  case 123: /* term_0: BITWISE_NOT term_0  */
#line 331 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_BITWISE_NEGATION, (yyvsp[0].node), NULL, POS((yylsp[-1]))); }
#line 2510 "parser/may_parser.tab.c"
    break;

  case 124: /* term_0: LPAREN expr RPAREN  */
#line 333 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[-1].node); }
#line 2516 "parser/may_parser.tab.c"
    break;

  case 125: /* term_0: term_0 LBRACKET expr RBRACKET  */
#line 335 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_ARRAY_ACCESS, (yyvsp[-3].node), (yyvsp[-1].node), POS((yylsp[-2]))); }
#line 2522 "parser/may_parser.tab.c"
    break;

  case 126: /* term_0: func_call  */
#line 336 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2528 "parser/may_parser.tab.c"
    break;

  case 127: /* term_0: attribute_access  */
#line 337 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2534 "parser/may_parser.tab.c"
    break;

  case 128: /* term_0: struct_init  */
#line 338 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2540 "parser/may_parser.tab.c"
    break;

  case 129: /* term_0: array_init  */
#line 339 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2546 "parser/may_parser.tab.c"
    break;

  case 130: /* attribute_access: term_0 DOT ID  */
#line 343 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_ATTRIBUTE_ACCESS, (yyvsp[-2].node), (yyvsp[0].node), POS((yylsp[-1]))); }
#line 2552 "parser/may_parser.tab.c"
    break;

  case 131: /* struct_init: ID LBRACE values_list RBRACE  */
#line 347 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_STRUCT_INITIALIZATION, (yyvsp[-3].node), (yyvsp[-1].node), POS((yylsp[-3]))); }
#line 2558 "parser/may_parser.tab.c"
    break;

  case 132: /* array_init: LBRACKET values_list RBRACKET  */
#line 351 "parser/may_parser.y"
                                      { (yyval.node) = ast_node(AST_ARRAY_INITIALIZATION, (yyvsp[-1].node), NULL, POS((yylsp[-2]))); }
#line 2564 "parser/may_parser.tab.c"
    break;

  case 133: /* values_list: %empty  */
#line 355 "parser/may_parser.y"
                                      { (yyval.node) = NULL; }
#line 2570 "parser/may_parser.tab.c"
    break;

  case 134: /* values_list: expr  */
#line 356 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2576 "parser/may_parser.tab.c"
    break;

  case 135: /* values_list: values_list COMMA expr  */
#line 357 "parser/may_parser.y"
                                      { (yyval.node) = ast_append((yyvsp[-2].node), (yyvsp[0].node)); }
#line 2582 "parser/may_parser.tab.c"
    break;

  case 136: /* condition: expr  */
#line 361 "parser/may_parser.y"
                                      { (yyval.node) = (yyvsp[0].node); }
#line 2588 "parser/may_parser.tab.c"
    break;


#line 2592 "parser/may_parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 364 "parser/may_parser.y"


void yyerror(const char *message) {
    /* Suppress cascading syntax error when the lexer just emitted BAD_CHAR. */
    if (lexer_last_bad_char) {
        lexer_last_bad_char = 0;
        return;
    }
    ++frontend_error_count;
    fprintf(stderr, "Syntax error @ %d:%d: %s\n",
            yylloc.first_line, yylloc.first_column, message);
}
