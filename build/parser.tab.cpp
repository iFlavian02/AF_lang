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
#line 12 "src/parser.y"

#include "AST.hpp"
#include "Compiler.hpp"
#include "ErrorHandler.hpp"
#include "Types.hpp"

#include <string>
#include <vector>

int yylex();
extern int yylineno;

#line 84 "build/parser.tab.cpp"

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

#include "parser.tab.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_RECORD = 3,                     /* "'record'"  */
  YYSYMBOL_VAR = 4,                        /* "'var'"  */
  YYSYMBOL_FUNC = 5,                       /* "'func'"  */
  YYSYMBOL_RUN = 6,                        /* "'run'"  */
  YYSYMBOL_TABLE = 7,                      /* "'table'"  */
  YYSYMBOL_INT_TYPE = 8,                   /* "'int'"  */
  YYSYMBOL_FLOAT_TYPE = 9,                 /* "'float'"  */
  YYSYMBOL_STRING_TYPE = 10,               /* "'string'"  */
  YYSYMBOL_BOOL_TYPE = 11,                 /* "'bool'"  */
  YYSYMBOL_VOID_TYPE = 12,                 /* "'void'"  */
  YYSYMBOL_IF = 13,                        /* "'if'"  */
  YYSYMBOL_ELSE = 14,                      /* "'else'"  */
  YYSYMBOL_FOREACH = 15,                   /* "'foreach'"  */
  YYSYMBOL_IN = 16,                        /* "'in'"  */
  YYSYMBOL_RETURN = 17,                    /* "'return'"  */
  YYSYMBOL_PRINT = 18,                     /* "'Print'"  */
  YYSYMBOL_SHOW = 19,                      /* "'Show'"  */
  YYSYMBOL_INSERT = 20,                    /* "'insert'"  */
  YYSYMBOL_INTO = 21,                      /* "'into'"  */
  YYSYMBOL_UPDATE = 22,                    /* "'update'"  */
  YYSYMBOL_SET = 23,                       /* "'set'"  */
  YYSYMBOL_DELETE = 24,                    /* "'delete'"  */
  YYSYMBOL_SELECT = 25,                    /* "'select'"  */
  YYSYMBOL_FROM = 26,                      /* "'from'"  */
  YYSYMBOL_WHERE = 27,                     /* "'where'"  */
  YYSYMBOL_TRUE_LIT = 28,                  /* "'true'"  */
  YYSYMBOL_FALSE_LIT = 29,                 /* "'false'"  */
  YYSYMBOL_INT_LIT = 30,                   /* "integer literal"  */
  YYSYMBOL_FLOAT_LIT = 31,                 /* "float literal"  */
  YYSYMBOL_STRING_LIT = 32,                /* "string literal"  */
  YYSYMBOL_ID = 33,                        /* "identifier"  */
  YYSYMBOL_ASSIGN = 34,                    /* "'='"  */
  YYSYMBOL_ARROW = 35,                     /* "'->'"  */
  YYSYMBOL_EQ = 36,                        /* "'=='"  */
  YYSYMBOL_NEQ = 37,                       /* "'!='"  */
  YYSYMBOL_LE = 38,                        /* "'<='"  */
  YYSYMBOL_GE = 39,                        /* "'>='"  */
  YYSYMBOL_LT = 40,                        /* "'<'"  */
  YYSYMBOL_GT = 41,                        /* "'>'"  */
  YYSYMBOL_AND = 42,                       /* "'&&'"  */
  YYSYMBOL_OR = 43,                        /* "'||'"  */
  YYSYMBOL_NOT = 44,                       /* "'!'"  */
  YYSYMBOL_PLUS = 45,                      /* "'+'"  */
  YYSYMBOL_MINUS = 46,                     /* "'-'"  */
  YYSYMBOL_MUL = 47,                       /* "'*'"  */
  YYSYMBOL_DIV = 48,                       /* "'/'"  */
  YYSYMBOL_MOD = 49,                       /* "'%'"  */
  YYSYMBOL_LBRACE = 50,                    /* "'{'"  */
  YYSYMBOL_RBRACE = 51,                    /* "'}'"  */
  YYSYMBOL_LPAREN = 52,                    /* "'('"  */
  YYSYMBOL_RPAREN = 53,                    /* "')'"  */
  YYSYMBOL_SEMICOLON = 54,                 /* "';'"  */
  YYSYMBOL_COLON = 55,                     /* "':'"  */
  YYSYMBOL_COMMA = 56,                     /* "','"  */
  YYSYMBOL_DOT = 57,                       /* "'.'"  */
  YYSYMBOL_UMINUS = 58,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 59,                  /* $accept  */
  YYSYMBOL_program = 60,                   /* program  */
  YYSYMBOL_global_decl_list = 61,          /* global_decl_list  */
  YYSYMBOL_global_decl = 62,               /* global_decl  */
  YYSYMBOL_record_def = 63,                /* record_def  */
  YYSYMBOL_64_1 = 64,                      /* $@1  */
  YYSYMBOL_field_decl_list = 65,           /* field_decl_list  */
  YYSYMBOL_field_decl = 66,                /* field_decl  */
  YYSYMBOL_type = 67,                      /* type  */
  YYSYMBOL_return_type = 68,               /* return_type  */
  YYSYMBOL_var_decl = 69,                  /* var_decl  */
  YYSYMBOL_func_def = 70,                  /* func_def  */
  YYSYMBOL_71_2 = 71,                      /* $@2  */
  YYSYMBOL_72_3 = 72,                      /* $@3  */
  YYSYMBOL_param_list_opt = 73,            /* param_list_opt  */
  YYSYMBOL_param_list = 74,                /* param_list  */
  YYSYMBOL_param = 75,                     /* param  */
  YYSYMBOL_run_block = 76,                 /* run_block  */
  YYSYMBOL_77_4 = 77,                      /* $@4  */
  YYSYMBOL_decl_list = 78,                 /* decl_list  */
  YYSYMBOL_stmt_list = 79,                 /* stmt_list  */
  YYSYMBOL_stmt = 80,                      /* stmt  */
  YYSYMBOL_81_5 = 81,                      /* $@5  */
  YYSYMBOL_82_6 = 82,                      /* $@6  */
  YYSYMBOL_if_stmt = 83,                   /* if_stmt  */
  YYSYMBOL_foreach_stmt = 84,              /* foreach_stmt  */
  YYSYMBOL_85_7 = 85,                      /* $@7  */
  YYSYMBOL_lvalue = 86,                    /* lvalue  */
  YYSYMBOL_func_call = 87,                 /* func_call  */
  YYSYMBOL_arg_list_opt = 88,              /* arg_list_opt  */
  YYSYMBOL_arg_list = 89,                  /* arg_list  */
  YYSYMBOL_update_list = 90,               /* update_list  */
  YYSYMBOL_update_item = 91,               /* update_item  */
  YYSYMBOL_select_query = 92,              /* select_query  */
  YYSYMBOL_93_8 = 93,                      /* $@8  */
  YYSYMBOL_id_list = 94,                   /* id_list  */
  YYSYMBOL_where_clause_opt = 95,          /* where_clause_opt  */
  YYSYMBOL_field_init_list = 96,           /* field_init_list  */
  YYSYMBOL_field_init = 97,                /* field_init  */
  YYSYMBOL_expr = 98                       /* expr  */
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
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   423

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  59
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  40
/* YYNRULES -- Number of rules.  */
#define YYNRULES  99
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  214

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   313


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
      55,    56,    57,    58
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    69,    69,    73,    74,    78,    79,    80,    84,    84,
      88,    89,    93,    97,    98,    99,   100,   101,   102,   106,
     107,   111,   112,   113,   117,   117,   117,   121,   122,   126,
     127,   131,   135,   135,   139,   140,   144,   145,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   159,
     160,   160,   161,   165,   166,   170,   170,   174,   175,   179,
     183,   184,   188,   189,   193,   194,   198,   202,   202,   206,
     207,   211,   212,   216,   217,   221,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  static const char *const yy_sname[] =
  {
  "end of file", "error", "invalid token", "'record'", "'var'", "'func'",
  "'run'", "'table'", "'int'", "'float'", "'string'", "'bool'", "'void'",
  "'if'", "'else'", "'foreach'", "'in'", "'return'", "'Print'", "'Show'",
  "'insert'", "'into'", "'update'", "'set'", "'delete'", "'select'",
  "'from'", "'where'", "'true'", "'false'", "integer literal",
  "float literal", "string literal", "identifier", "'='", "'->'", "'=='",
  "'!='", "'<='", "'>='", "'<'", "'>'", "'&&'", "'||'", "'!'", "'+'",
  "'-'", "'*'", "'/'", "'%'", "'{'", "'}'", "'('", "')'", "';'", "':'",
  "','", "'.'", "UMINUS", "$accept", "program", "global_decl_list",
  "global_decl", "record_def", "$@1", "field_decl_list", "field_decl",
  "type", "return_type", "var_decl", "func_def", "$@2", "$@3",
  "param_list_opt", "param_list", "param", "run_block", "$@4", "decl_list",
  "stmt_list", "stmt", "$@5", "$@6", "if_stmt", "foreach_stmt", "$@7",
  "lvalue", "func_call", "arg_list_opt", "arg_list", "update_list",
  "update_item", "select_query", "$@8", "id_list", "where_clause_opt",
  "field_init_list", "field_init", "expr", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-175)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -175,    38,    97,  -175,    26,    33,    37,    27,  -175,  -175,
    -175,  -175,  -175,    29,    32,    31,  -175,  -175,     2,  -175,
    -175,    51,    54,  -175,  -175,  -175,  -175,  -175,   -17,    63,
     100,    61,    21,  -175,    85,   147,  -175,    66,    69,    70,
    -175,  -175,     1,     2,  -175,  -175,    94,   113,  -175,  -175,
    -175,  -175,  -175,     5,   181,   181,   181,    81,  -175,    87,
     198,     2,   107,    63,    96,   101,   154,   102,   105,   134,
     126,   135,   108,  -175,  -175,  -175,  -175,    28,   110,   111,
     119,  -175,   129,   133,   181,  -175,  -175,   274,   141,  -175,
     181,   181,   181,   181,   181,   181,   181,   181,   181,   181,
     181,   181,   181,  -175,  -175,    20,  -175,   181,   148,  -175,
     217,   181,   181,   155,  -175,   157,   147,  -175,  -175,  -175,
    -175,   137,     7,  -175,   114,   151,   346,  -175,  -175,   183,
     183,   156,   156,   156,   156,   374,   360,   103,   103,  -175,
    -175,  -175,  -175,  -175,   139,   292,   199,  -175,   310,   328,
     181,   193,  -175,   163,   236,   166,   181,  -175,   133,  -175,
     181,  -175,   176,   209,   194,   195,   255,   218,   223,  -175,
    -175,   228,   346,  -175,   346,  -175,  -175,   214,  -175,  -175,
    -175,   234,   -20,  -175,   181,   215,  -175,    11,   100,    56,
    -175,   181,   218,   216,   346,  -175,   223,   247,    73,   272,
     237,   346,  -175,  -175,  -175,  -175,  -175,   238,  -175,  -175,
      95,   112,  -175,  -175
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     0,     1,     0,     0,     0,     0,     4,     5,
       6,     7,     2,     0,     0,     0,    32,     8,     0,    24,
      34,     0,     0,    13,    14,    15,    16,    17,     0,    27,
      36,     0,     0,    10,     0,     0,    21,     0,     0,    28,
      29,    35,     0,     0,     9,    11,     0,     0,    95,    96,
      92,    93,    94,    57,     0,     0,     0,    97,    98,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    57,    33,    37,    38,    39,     0,     0,     0,
       0,    18,     0,     0,    60,    89,    90,     0,     0,    23,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    22,    31,     0,    30,     0,     0,    43,
       0,     0,     0,     0,    48,     0,     0,    42,    52,    12,
      67,     0,     0,    73,     0,    61,    62,    91,    58,    78,
      79,    81,    83,    80,    82,    77,    76,    84,    85,    86,
      87,    88,    20,    19,     0,     0,     0,    44,     0,     0,
       0,     0,    50,     0,     0,     0,     0,    99,     0,    59,
       0,    25,     0,     0,     0,     0,     0,     0,    71,    41,
      40,     0,    75,    74,    63,    34,    36,     0,    45,    46,
      47,     0,    71,    64,     0,     0,    69,     0,    36,     0,
      55,     0,     0,     0,    72,    51,    71,     0,     0,    53,
       0,    66,    65,    49,    68,    70,    26,     0,    36,    36,
       0,     0,    56,    54
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -175,  -175,  -175,  -175,  -175,  -175,  -175,   257,   -37,  -175,
     297,  -175,  -175,  -175,  -175,  -175,   242,  -175,  -175,   131,
     -65,  -175,  -175,  -175,  -175,  -175,  -175,   -42,   -40,  -175,
    -175,  -175,   115,   -34,  -175,  -175,  -174,  -175,   150,   -51
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     8,     9,    21,    32,    33,    28,   144,
      41,    11,    29,   175,    38,    39,    40,    12,    20,    30,
      42,    74,   151,   168,    75,    76,   200,    57,    58,   124,
     125,   182,   183,    79,   155,   187,   185,   122,   123,    60
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      77,    59,    78,    85,    86,    87,    80,   184,   193,    22,
      23,    24,    25,    26,    64,   110,    65,    35,    66,    67,
      68,    69,   204,    70,   104,    71,    47,    22,    23,    24,
      25,    26,   142,   126,    72,    27,   192,    36,     3,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,    73,    27,    31,    83,   145,    84,   157,    13,
     148,   149,   116,   158,   196,   154,    14,   197,   143,    64,
      15,    65,    44,    66,    67,    68,    69,    16,    70,    17,
      71,    47,   153,    19,    31,    88,    64,    18,    65,    72,
      66,    67,    68,    69,    34,    70,    37,    71,    47,   166,
       4,     5,     6,     7,     5,   172,    72,   199,    64,   174,
      65,   189,    66,    67,    68,    69,    43,    70,    46,    71,
      47,    61,    62,   198,   206,    64,    63,    65,    72,    66,
      67,    68,    69,   194,    70,    81,    71,    47,    88,    82,
     201,    89,   105,   210,   211,    72,   212,    77,   107,    78,
     100,   101,   102,   108,   111,   113,    77,   112,    78,   114,
      84,   115,   120,   213,   117,   118,   121,   159,    77,    77,
      78,    78,    47,   119,   128,    48,    49,    50,    51,    52,
      53,   146,    48,    49,    50,    51,    52,    53,   150,   161,
     152,    54,   156,    55,    -1,    -1,    -1,    -1,    54,    56,
      55,    98,    99,   100,   101,   102,    56,   160,   109,    48,
      49,    50,    51,    52,    53,   163,   167,   169,   171,    -1,
      -1,    92,    93,    94,    95,    54,   176,    55,    98,    99,
     100,   101,   102,    56,    90,    91,    92,    93,    94,    95,
      96,    97,   177,    98,    99,   100,   101,   102,   178,   179,
     184,   181,   103,    90,    91,    92,    93,    94,    95,    96,
      97,   186,    98,    99,   100,   101,   102,   190,   191,   195,
     203,   147,    90,    91,    92,    93,    94,    95,    96,    97,
     205,    98,    99,   100,   101,   102,   207,   208,   209,    45,
     170,    90,    91,    92,    93,    94,    95,    96,    97,    10,
      98,    99,   100,   101,   102,   106,   188,   202,   173,   180,
      90,    91,    92,    93,    94,    95,    96,    97,     0,    98,
      99,   100,   101,   102,     0,     0,     0,   127,    90,    91,
      92,    93,    94,    95,    96,    97,     0,    98,    99,   100,
     101,   102,     0,     0,     0,   162,    90,    91,    92,    93,
      94,    95,    96,    97,     0,    98,    99,   100,   101,   102,
       0,     0,     0,   164,    90,    91,    92,    93,    94,    95,
      96,    97,     0,    98,    99,   100,   101,   102,     0,     0,
       0,   165,    90,    91,    92,    93,    94,    95,    96,    97,
       0,    98,    99,   100,   101,   102,    90,    91,    92,    93,
      94,    95,    96,     0,     0,    98,    99,   100,   101,   102,
      90,    91,    92,    93,    94,    95,     0,     0,     0,    98,
      99,   100,   101,   102
};

static const yytype_int16 yycheck[] =
{
      42,    35,    42,    54,    55,    56,    43,    27,   182,     7,
       8,     9,    10,    11,    13,    66,    15,    34,    17,    18,
      19,    20,   196,    22,    61,    24,    25,     7,     8,     9,
      10,    11,    12,    84,    33,    33,    56,    54,     0,    90,
      91,    92,    93,    94,    95,    96,    97,    98,    99,   100,
     101,   102,    51,    33,    33,    50,   107,    52,    51,    33,
     111,   112,    34,    56,    53,   116,    33,    56,   105,    13,
      33,    15,    51,    17,    18,    19,    20,    50,    22,    50,
      24,    25,   116,    52,    33,    57,    13,    55,    15,    33,
      17,    18,    19,    20,    40,    22,    33,    24,    25,   150,
       3,     4,     5,     6,     4,   156,    33,    51,    13,   160,
      15,   176,    17,    18,    19,    20,    55,    22,    33,    24,
      25,    55,    53,   188,    51,    13,    56,    15,    33,    17,
      18,    19,    20,   184,    22,    41,    24,    25,    57,    26,
     191,    54,    35,   208,   209,    33,    51,   189,    52,   189,
      47,    48,    49,    52,    52,    21,   198,    52,   198,    33,
      52,    26,    33,    51,    54,    54,    33,    53,   210,   211,
     210,   211,    25,    54,    33,    28,    29,    30,    31,    32,
      33,    33,    28,    29,    30,    31,    32,    33,    33,    50,
      33,    44,    55,    46,    38,    39,    40,    41,    44,    52,
      46,    45,    46,    47,    48,    49,    52,    56,    54,    28,
      29,    30,    31,    32,    33,    16,    23,    54,    52,    36,
      37,    38,    39,    40,    41,    44,    50,    46,    45,    46,
      47,    48,    49,    52,    36,    37,    38,    39,    40,    41,
      42,    43,    33,    45,    46,    47,    48,    49,    54,    54,
      27,    33,    54,    36,    37,    38,    39,    40,    41,    42,
      43,    33,    45,    46,    47,    48,    49,    53,    34,    54,
      54,    54,    36,    37,    38,    39,    40,    41,    42,    43,
      33,    45,    46,    47,    48,    49,    14,    50,    50,    32,
      54,    36,    37,    38,    39,    40,    41,    42,    43,     2,
      45,    46,    47,    48,    49,    63,   175,   192,   158,    54,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    45,
      46,    47,    48,    49,    -1,    -1,    -1,    53,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    45,    46,    47,
      48,    49,    -1,    -1,    -1,    53,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    45,    46,    47,    48,    49,
      -1,    -1,    -1,    53,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    45,    46,    47,    48,    49,    -1,    -1,
      -1,    53,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    45,    46,    47,    48,    49,    36,    37,    38,    39,
      40,    41,    42,    -1,    -1,    45,    46,    47,    48,    49,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    45,
      46,    47,    48,    49
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    60,    61,     0,     3,     4,     5,     6,    62,    63,
      69,    70,    76,    33,    33,    33,    50,    50,    55,    52,
      77,    64,     7,     8,     9,    10,    11,    33,    67,    71,
      78,    33,    65,    66,    40,    34,    54,    33,    73,    74,
      75,    69,    79,    55,    51,    66,    33,    25,    28,    29,
      30,    31,    32,    33,    44,    46,    52,    86,    87,    92,
      98,    55,    53,    56,    13,    15,    17,    18,    19,    20,
      22,    24,    33,    51,    80,    83,    84,    86,    87,    92,
      67,    41,    26,    50,    52,    98,    98,    98,    57,    54,
      36,    37,    38,    39,    40,    41,    42,    43,    45,    46,
      47,    48,    49,    54,    67,    35,    75,    52,    52,    54,
      98,    52,    52,    21,    33,    26,    34,    54,    54,    54,
      33,    33,    96,    97,    88,    89,    98,    53,    33,    98,
      98,    98,    98,    98,    98,    98,    98,    98,    98,    98,
      98,    98,    12,    67,    68,    98,    33,    54,    98,    98,
      33,    81,    33,    92,    98,    93,    55,    51,    56,    53,
      56,    50,    53,    16,    53,    53,    98,    23,    82,    54,
      54,    52,    98,    97,    98,    72,    50,    33,    54,    54,
      54,    33,    90,    91,    27,    95,    33,    94,    78,    79,
      53,    34,    56,    95,    98,    54,    53,    56,    79,    51,
      85,    98,    91,    54,    95,    33,    51,    14,    50,    50,
      79,    79,    51,    51
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    59,    60,    61,    61,    62,    62,    62,    64,    63,
      65,    65,    66,    67,    67,    67,    67,    67,    67,    68,
      68,    69,    69,    69,    71,    72,    70,    73,    73,    74,
      74,    75,    77,    76,    78,    78,    79,    79,    80,    80,
      80,    80,    80,    80,    80,    80,    80,    80,    81,    80,
      82,    80,    80,    83,    83,    85,    84,    86,    86,    87,
      88,    88,    89,    89,    90,    90,    91,    93,    92,    94,
      94,    95,    95,    96,    96,    97,    98,    98,    98,    98,
      98,    98,    98,    98,    98,    98,    98,    98,    98,    98,
      98,    98,    98,    98,    98,    98,    98,    98,    98,    98
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     0,     2,     1,     1,     1,     0,     6,
       1,     2,     4,     1,     1,     1,     1,     1,     4,     1,
       1,     5,     7,     7,     0,     0,    13,     0,     1,     1,
       3,     3,     0,     6,     0,     2,     0,     2,     1,     1,
       4,     4,     2,     2,     3,     5,     5,     5,     0,     7,
       0,     6,     2,     7,    11,     0,    10,     1,     3,     4,
       0,     1,     1,     3,     1,     3,     3,     0,     8,     1,
       3,     0,     2,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     2,
       2,     3,     1,     1,     1,     1,     1,     1,     1,     4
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
        yyerror (compiler, YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, compiler); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, Compiler& compiler)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (compiler);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, Compiler& compiler)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep, compiler);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule, Compiler& compiler)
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
                       &yyvsp[(yyi + 1) - (yynrhs)], compiler);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule, compiler); \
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
          = yysize + yystrlen (yysymbol_name (yyarg[yyi]));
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
          yyp = yystpcpy (yyp, yysymbol_name (yyarg[yyi++]));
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, Compiler& compiler)
{
  YY_USE (yyvaluep);
  YY_USE (compiler);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_TRUE_LIT: /* "'true'"  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).strVal); }
#line 1312 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_FALSE_LIT: /* "'false'"  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).strVal); }
#line 1318 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_INT_LIT: /* "integer literal"  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).strVal); }
#line 1324 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_FLOAT_LIT: /* "float literal"  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).strVal); }
#line 1330 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_STRING_LIT: /* "string literal"  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).strVal); }
#line 1336 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_ID: /* "identifier"  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).strVal); }
#line 1342 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_global_decl_list: /* global_decl_list  */
#line 39 "src/parser.y"
            { Compiler::freeNodes(((*yyvaluep).nodeListVal)); }
#line 1348 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_global_decl: /* global_decl  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1354 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_type: /* type  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).typeVal); }
#line 1360 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_return_type: /* return_type  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).typeVal); }
#line 1366 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_var_decl: /* var_decl  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1372 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_run_block: /* run_block  */
#line 39 "src/parser.y"
            { Compiler::freeNodes(((*yyvaluep).nodeListVal)); }
#line 1378 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_decl_list: /* decl_list  */
#line 39 "src/parser.y"
            { Compiler::freeNodes(((*yyvaluep).nodeListVal)); }
#line 1384 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_stmt_list: /* stmt_list  */
#line 39 "src/parser.y"
            { Compiler::freeNodes(((*yyvaluep).nodeListVal)); }
#line 1390 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_stmt: /* stmt  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1396 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_lvalue: /* lvalue  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1402 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_func_call: /* func_call  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1408 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_arg_list_opt: /* arg_list_opt  */
#line 39 "src/parser.y"
            { Compiler::freeNodes(((*yyvaluep).nodeListVal)); }
#line 1414 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_arg_list: /* arg_list  */
#line 39 "src/parser.y"
            { Compiler::freeNodes(((*yyvaluep).nodeListVal)); }
#line 1420 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_update_list: /* update_list  */
#line 39 "src/parser.y"
            { Compiler::freeNodes(((*yyvaluep).nodeListVal)); }
#line 1426 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_update_item: /* update_item  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1432 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_select_query: /* select_query  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1438 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_id_list: /* id_list  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).strListVal); }
#line 1444 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_where_clause_opt: /* where_clause_opt  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1450 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_field_init_list: /* field_init_list  */
#line 41 "src/parser.y"
            { Compiler::freeFieldInits(((*yyvaluep).fieldInitListVal)); }
#line 1456 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_field_init: /* field_init  */
#line 40 "src/parser.y"
            { Compiler::freeFieldInit(((*yyvaluep).fieldInitVal)); }
#line 1462 "build/parser.tab.cpp"
        break;

    case YYSYMBOL_expr: /* expr  */
#line 38 "src/parser.y"
            { delete ((*yyvaluep).nodeVal); }
#line 1468 "build/parser.tab.cpp"
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (Compiler& compiler)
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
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
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: global_decl_list run_block  */
#line 69 "src/parser.y"
                                 { compiler.finishProgram((yyvsp[-1].nodeListVal), (yyvsp[0].nodeListVal)); }
#line 1741 "build/parser.tab.cpp"
    break;

  case 3: /* global_decl_list: %empty  */
#line 73 "src/parser.y"
      { (yyval.nodeListVal) = Compiler::makeNodeList(); }
#line 1747 "build/parser.tab.cpp"
    break;

  case 4: /* global_decl_list: global_decl_list global_decl  */
#line 74 "src/parser.y"
                                   { (yyval.nodeListVal) = Compiler::appendNode((yyvsp[-1].nodeListVal), (yyvsp[0].nodeVal)); }
#line 1753 "build/parser.tab.cpp"
    break;

  case 5: /* global_decl: record_def  */
#line 78 "src/parser.y"
                 { (yyval.nodeVal) = nullptr; }
#line 1759 "build/parser.tab.cpp"
    break;

  case 6: /* global_decl: var_decl  */
#line 79 "src/parser.y"
               { (yyval.nodeVal) = (yyvsp[0].nodeVal); }
#line 1765 "build/parser.tab.cpp"
    break;

  case 7: /* global_decl: func_def  */
#line 80 "src/parser.y"
               { (yyval.nodeVal) = nullptr; }
#line 1771 "build/parser.tab.cpp"
    break;

  case 8: /* $@1: %empty  */
#line 84 "src/parser.y"
                       { compiler.enterRecordScope(*(yyvsp[-1].strVal), yylineno); }
#line 1777 "build/parser.tab.cpp"
    break;

  case 9: /* record_def: "'record'" "identifier" "'{'" $@1 field_decl_list "'}'"  */
#line 84 "src/parser.y"
                                                                                            { compiler.finishRecordScope((yyvsp[-4].strVal)); }
#line 1783 "build/parser.tab.cpp"
    break;

  case 12: /* field_decl: "identifier" "':'" type "';'"  */
#line 93 "src/parser.y"
                              { compiler.addRecordField((yyvsp[-3].strVal), (yyvsp[-1].typeVal), yylineno); }
#line 1789 "build/parser.tab.cpp"
    break;

  case 13: /* type: "'int'"  */
#line 97 "src/parser.y"
               { (yyval.typeVal) = Compiler::makeType(TypeInfo::makeInt()); }
#line 1795 "build/parser.tab.cpp"
    break;

  case 14: /* type: "'float'"  */
#line 98 "src/parser.y"
                 { (yyval.typeVal) = Compiler::makeType(TypeInfo::makeFloat()); }
#line 1801 "build/parser.tab.cpp"
    break;

  case 15: /* type: "'string'"  */
#line 99 "src/parser.y"
                  { (yyval.typeVal) = Compiler::makeType(TypeInfo::makeString()); }
#line 1807 "build/parser.tab.cpp"
    break;

  case 16: /* type: "'bool'"  */
#line 100 "src/parser.y"
                { (yyval.typeVal) = Compiler::makeType(TypeInfo::makeBool()); }
#line 1813 "build/parser.tab.cpp"
    break;

  case 17: /* type: "identifier"  */
#line 101 "src/parser.y"
         { (yyval.typeVal) = Compiler::makeRecordType((yyvsp[0].strVal)); }
#line 1819 "build/parser.tab.cpp"
    break;

  case 18: /* type: "'table'" "'<'" "identifier" "'>'"  */
#line 102 "src/parser.y"
                     { (yyval.typeVal) = Compiler::makeTableType((yyvsp[-1].strVal)); }
#line 1825 "build/parser.tab.cpp"
    break;

  case 19: /* return_type: type  */
#line 106 "src/parser.y"
           { (yyval.typeVal) = (yyvsp[0].typeVal); }
#line 1831 "build/parser.tab.cpp"
    break;

  case 20: /* return_type: "'void'"  */
#line 107 "src/parser.y"
                { (yyval.typeVal) = Compiler::makeType(TypeInfo::makeVoid()); }
#line 1837 "build/parser.tab.cpp"
    break;

  case 21: /* var_decl: "'var'" "identifier" "':'" type "';'"  */
#line 111 "src/parser.y"
                                  { (yyval.nodeVal) = compiler.declareVar((yyvsp[-3].strVal), (yyvsp[-1].typeVal), nullptr, yylineno); }
#line 1843 "build/parser.tab.cpp"
    break;

  case 22: /* var_decl: "'var'" "identifier" "':'" type "'='" expr "';'"  */
#line 112 "src/parser.y"
                                              { (yyval.nodeVal) = compiler.declareVar((yyvsp[-5].strVal), (yyvsp[-3].typeVal), (yyvsp[-1].nodeVal), yylineno); }
#line 1849 "build/parser.tab.cpp"
    break;

  case 23: /* var_decl: "'var'" "identifier" "':'" type "'='" select_query "';'"  */
#line 113 "src/parser.y"
                                                      { (yyval.nodeVal) = compiler.declareVar((yyvsp[-5].strVal), (yyvsp[-3].typeVal), (yyvsp[-1].nodeVal), yylineno); }
#line 1855 "build/parser.tab.cpp"
    break;

  case 24: /* $@2: %empty  */
#line 117 "src/parser.y"
                     { compiler.beginFunc(*(yyvsp[-1].strVal), yylineno); }
#line 1861 "build/parser.tab.cpp"
    break;

  case 25: /* $@3: %empty  */
#line 117 "src/parser.y"
                                                                                                           { compiler.finalizeFunc(*(yyvsp[-1].typeVal), yylineno); }
#line 1867 "build/parser.tab.cpp"
    break;

  case 26: /* func_def: "'func'" "identifier" "'('" $@2 param_list_opt "')'" "'->'" return_type "'{'" $@3 decl_list stmt_list "'}'"  */
#line 117 "src/parser.y"
                                                                                                                                                                                { compiler.finishFunc((yyvsp[-11].strVal), (yyvsp[-5].typeVal), (yyvsp[-2].nodeListVal), (yyvsp[-1].nodeListVal)); }
#line 1873 "build/parser.tab.cpp"
    break;

  case 31: /* param: "identifier" "':'" type  */
#line 131 "src/parser.y"
                    { compiler.addFuncParam((yyvsp[-2].strVal), (yyvsp[0].typeVal), yylineno); }
#line 1879 "build/parser.tab.cpp"
    break;

  case 32: /* $@4: %empty  */
#line 135 "src/parser.y"
                 { compiler.enterRunScope(); }
#line 1885 "build/parser.tab.cpp"
    break;

  case 33: /* run_block: "'run'" "'{'" $@4 decl_list stmt_list "'}'"  */
#line 135 "src/parser.y"
                                                                          { (yyval.nodeListVal) = compiler.finishRunBlock((yyvsp[-2].nodeListVal), (yyvsp[-1].nodeListVal)); }
#line 1891 "build/parser.tab.cpp"
    break;

  case 34: /* decl_list: %empty  */
#line 139 "src/parser.y"
      { (yyval.nodeListVal) = Compiler::makeNodeList(); }
#line 1897 "build/parser.tab.cpp"
    break;

  case 35: /* decl_list: decl_list var_decl  */
#line 140 "src/parser.y"
                         { (yyval.nodeListVal) = Compiler::appendNode((yyvsp[-1].nodeListVal), (yyvsp[0].nodeVal)); }
#line 1903 "build/parser.tab.cpp"
    break;

  case 36: /* stmt_list: %empty  */
#line 144 "src/parser.y"
      { (yyval.nodeListVal) = Compiler::makeNodeList(); }
#line 1909 "build/parser.tab.cpp"
    break;

  case 37: /* stmt_list: stmt_list stmt  */
#line 145 "src/parser.y"
                     { (yyval.nodeListVal) = Compiler::appendNode((yyvsp[-1].nodeListVal), (yyvsp[0].nodeVal)); }
#line 1915 "build/parser.tab.cpp"
    break;

  case 38: /* stmt: if_stmt  */
#line 149 "src/parser.y"
              { (yyval.nodeVal) = nullptr; }
#line 1921 "build/parser.tab.cpp"
    break;

  case 39: /* stmt: foreach_stmt  */
#line 150 "src/parser.y"
                   { (yyval.nodeVal) = nullptr; }
#line 1927 "build/parser.tab.cpp"
    break;

  case 40: /* stmt: lvalue "'='" expr "';'"  */
#line 151 "src/parser.y"
                                   { (yyval.nodeVal) = compiler.makeAssignNode((yyvsp[-3].nodeVal), (yyvsp[-1].nodeVal), yylineno); }
#line 1933 "build/parser.tab.cpp"
    break;

  case 41: /* stmt: lvalue "'='" select_query "';'"  */
#line 152 "src/parser.y"
                                           { (yyval.nodeVal) = compiler.makeAssignNode((yyvsp[-3].nodeVal), (yyvsp[-1].nodeVal), yylineno); }
#line 1939 "build/parser.tab.cpp"
    break;

  case 42: /* stmt: func_call "';'"  */
#line 153 "src/parser.y"
                          { (yyval.nodeVal) = Compiler::discardNode((yyvsp[-1].nodeVal)); }
#line 1945 "build/parser.tab.cpp"
    break;

  case 43: /* stmt: "'return'" "';'"  */
#line 154 "src/parser.y"
                       { (yyval.nodeVal) = compiler.checkReturnAndDiscard(nullptr, yylineno); }
#line 1951 "build/parser.tab.cpp"
    break;

  case 44: /* stmt: "'return'" expr "';'"  */
#line 155 "src/parser.y"
                            { (yyval.nodeVal) = compiler.checkReturnAndDiscard((yyvsp[-1].nodeVal), yylineno); }
#line 1957 "build/parser.tab.cpp"
    break;

  case 45: /* stmt: "'Print'" "'('" expr "')'" "';'"  */
#line 156 "src/parser.y"
                                         { (yyval.nodeVal) = compiler.makePrintNode((yyvsp[-2].nodeVal), yylineno); }
#line 1963 "build/parser.tab.cpp"
    break;

  case 46: /* stmt: "'Show'" "'('" expr "')'" "';'"  */
#line 157 "src/parser.y"
                                        { (yyval.nodeVal) = compiler.makeShowNode((yyvsp[-2].nodeVal), yylineno); }
#line 1969 "build/parser.tab.cpp"
    break;

  case 47: /* stmt: "'insert'" "'into'" "identifier" expr "';'"  */
#line 158 "src/parser.y"
                                    { (yyval.nodeVal) = compiler.makeInsertNode((yyvsp[-2].strVal), (yyvsp[-1].nodeVal), yylineno); }
#line 1975 "build/parser.tab.cpp"
    break;

  case 48: /* $@5: %empty  */
#line 159 "src/parser.y"
                { compiler.enterQueryScope("update", *(yyvsp[0].strVal), yylineno); }
#line 1981 "build/parser.tab.cpp"
    break;

  case 49: /* stmt: "'update'" "identifier" $@5 "'set'" update_list where_clause_opt "';'"  */
#line 159 "src/parser.y"
                                                                                                                  { (yyval.nodeVal) = compiler.finishUpdate((yyvsp[-5].strVal), (yyvsp[-2].nodeListVal), (yyvsp[-1].nodeVal), yylineno); }
#line 1987 "build/parser.tab.cpp"
    break;

  case 50: /* $@6: %empty  */
#line 160 "src/parser.y"
                     { compiler.enterQueryScope("delete", *(yyvsp[0].strVal), yylineno); }
#line 1993 "build/parser.tab.cpp"
    break;

  case 51: /* stmt: "'delete'" "'from'" "identifier" $@6 where_clause_opt "';'"  */
#line 160 "src/parser.y"
                                                                                                       { (yyval.nodeVal) = compiler.finishDelete((yyvsp[-3].strVal), (yyvsp[-1].nodeVal), yylineno); }
#line 1999 "build/parser.tab.cpp"
    break;

  case 52: /* stmt: select_query "';'"  */
#line 161 "src/parser.y"
                             { (yyval.nodeVal) = (yyvsp[-1].nodeVal); }
#line 2005 "build/parser.tab.cpp"
    break;

  case 53: /* if_stmt: "'if'" "'('" expr "')'" "'{'" stmt_list "'}'"  */
#line 165 "src/parser.y"
                                                    { compiler.finishIf((yyvsp[-4].nodeVal), (yyvsp[-1].nodeListVal), nullptr, yylineno); }
#line 2011 "build/parser.tab.cpp"
    break;

  case 54: /* if_stmt: "'if'" "'('" expr "')'" "'{'" stmt_list "'}'" "'else'" "'{'" stmt_list "'}'"  */
#line 166 "src/parser.y"
                                                                                 { compiler.finishIf((yyvsp[-8].nodeVal), (yyvsp[-5].nodeListVal), (yyvsp[-1].nodeListVal), yylineno); }
#line 2017 "build/parser.tab.cpp"
    break;

  case 55: /* $@7: %empty  */
#line 170 "src/parser.y"
                                     { compiler.checkForeach(*(yyvsp[-3].strVal), *(yyvsp[-1].strVal), yylineno); }
#line 2023 "build/parser.tab.cpp"
    break;

  case 56: /* foreach_stmt: "'foreach'" "'('" "identifier" "'in'" "identifier" "')'" $@7 "'{'" stmt_list "'}'"  */
#line 170 "src/parser.y"
                                                                                                            { compiler.finishForeach((yyvsp[-7].strVal), (yyvsp[-5].strVal), (yyvsp[-1].nodeListVal)); }
#line 2029 "build/parser.tab.cpp"
    break;

  case 57: /* lvalue: "identifier"  */
#line 174 "src/parser.y"
         { (yyval.nodeVal) = compiler.makeIdNode((yyvsp[0].strVal), yylineno); }
#line 2035 "build/parser.tab.cpp"
    break;

  case 58: /* lvalue: lvalue "'.'" "identifier"  */
#line 175 "src/parser.y"
                    { (yyval.nodeVal) = compiler.makeFieldAccessNode((yyvsp[-2].nodeVal), (yyvsp[0].strVal), yylineno); }
#line 2041 "build/parser.tab.cpp"
    break;

  case 59: /* func_call: "identifier" "'('" arg_list_opt "')'"  */
#line 179 "src/parser.y"
                                    { (yyval.nodeVal) = compiler.checkFuncCall((yyvsp[-3].strVal), (yyvsp[-1].nodeListVal), yylineno); }
#line 2047 "build/parser.tab.cpp"
    break;

  case 60: /* arg_list_opt: %empty  */
#line 183 "src/parser.y"
      { (yyval.nodeListVal) = Compiler::makeNodeList(); }
#line 2053 "build/parser.tab.cpp"
    break;

  case 61: /* arg_list_opt: arg_list  */
#line 184 "src/parser.y"
               { (yyval.nodeListVal) = (yyvsp[0].nodeListVal); }
#line 2059 "build/parser.tab.cpp"
    break;

  case 62: /* arg_list: expr  */
#line 188 "src/parser.y"
           { (yyval.nodeListVal) = Compiler::makeNodeList((yyvsp[0].nodeVal)); }
#line 2065 "build/parser.tab.cpp"
    break;

  case 63: /* arg_list: arg_list "','" expr  */
#line 189 "src/parser.y"
                          { (yyval.nodeListVal) = Compiler::appendNode((yyvsp[-2].nodeListVal), (yyvsp[0].nodeVal)); }
#line 2071 "build/parser.tab.cpp"
    break;

  case 64: /* update_list: update_item  */
#line 193 "src/parser.y"
                  { (yyval.nodeListVal) = Compiler::makeNodeList((yyvsp[0].nodeVal)); }
#line 2077 "build/parser.tab.cpp"
    break;

  case 65: /* update_list: update_list "','" update_item  */
#line 194 "src/parser.y"
                                    { (yyval.nodeListVal) = Compiler::appendNode((yyvsp[-2].nodeListVal), (yyvsp[0].nodeVal)); }
#line 2083 "build/parser.tab.cpp"
    break;

  case 66: /* update_item: "identifier" "'='" expr  */
#line 198 "src/parser.y"
                     { (yyval.nodeVal) = compiler.makeUpdateFieldNode((yyvsp[-2].strVal), (yyvsp[0].nodeVal), yylineno); }
#line 2089 "build/parser.tab.cpp"
    break;

  case 67: /* $@8: %empty  */
#line 202 "src/parser.y"
                     { compiler.enterQueryScope("select", *(yyvsp[0].strVal), yylineno); }
#line 2095 "build/parser.tab.cpp"
    break;

  case 68: /* select_query: "'select'" "'from'" "identifier" $@8 "'('" id_list "')'" where_clause_opt  */
#line 202 "src/parser.y"
                                                                                                                   { (yyval.nodeVal) = compiler.finishSelect((yyvsp[-5].strVal), (yyvsp[-2].strListVal), (yyvsp[0].nodeVal), yylineno); }
#line 2101 "build/parser.tab.cpp"
    break;

  case 69: /* id_list: "identifier"  */
#line 206 "src/parser.y"
         { (yyval.strListVal) = Compiler::makeStringList((yyvsp[0].strVal)); }
#line 2107 "build/parser.tab.cpp"
    break;

  case 70: /* id_list: id_list "','" "identifier"  */
#line 207 "src/parser.y"
                       { (yyval.strListVal) = Compiler::appendString((yyvsp[-2].strListVal), (yyvsp[0].strVal)); }
#line 2113 "build/parser.tab.cpp"
    break;

  case 71: /* where_clause_opt: %empty  */
#line 211 "src/parser.y"
      { (yyval.nodeVal) = nullptr; }
#line 2119 "build/parser.tab.cpp"
    break;

  case 72: /* where_clause_opt: "'where'" expr  */
#line 212 "src/parser.y"
                 { (yyval.nodeVal) = (yyvsp[0].nodeVal); }
#line 2125 "build/parser.tab.cpp"
    break;

  case 73: /* field_init_list: field_init  */
#line 216 "src/parser.y"
                 { (yyval.fieldInitListVal) = Compiler::makeFieldInitList((yyvsp[0].fieldInitVal)); }
#line 2131 "build/parser.tab.cpp"
    break;

  case 74: /* field_init_list: field_init_list "','" field_init  */
#line 217 "src/parser.y"
                                       { (yyval.fieldInitListVal) = Compiler::appendFieldInit((yyvsp[-2].fieldInitListVal), (yyvsp[0].fieldInitVal)); }
#line 2137 "build/parser.tab.cpp"
    break;

  case 75: /* field_init: "identifier" "':'" expr  */
#line 221 "src/parser.y"
                    { (yyval.fieldInitVal) = Compiler::makeFieldInit((yyvsp[-2].strVal), (yyvsp[0].nodeVal), yylineno); }
#line 2143 "build/parser.tab.cpp"
    break;

  case 76: /* expr: expr "'||'" expr  */
#line 225 "src/parser.y"
                   { (yyval.nodeVal) = compiler.makeBinaryOpNode("||", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2149 "build/parser.tab.cpp"
    break;

  case 77: /* expr: expr "'&&'" expr  */
#line 226 "src/parser.y"
                    { (yyval.nodeVal) = compiler.makeBinaryOpNode("&&", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2155 "build/parser.tab.cpp"
    break;

  case 78: /* expr: expr "'=='" expr  */
#line 227 "src/parser.y"
                   { (yyval.nodeVal) = compiler.makeBinaryOpNode("==", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2161 "build/parser.tab.cpp"
    break;

  case 79: /* expr: expr "'!='" expr  */
#line 228 "src/parser.y"
                    { (yyval.nodeVal) = compiler.makeBinaryOpNode("!=", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2167 "build/parser.tab.cpp"
    break;

  case 80: /* expr: expr "'<'" expr  */
#line 229 "src/parser.y"
                   { (yyval.nodeVal) = compiler.makeBinaryOpNode("<", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2173 "build/parser.tab.cpp"
    break;

  case 81: /* expr: expr "'<='" expr  */
#line 230 "src/parser.y"
                   { (yyval.nodeVal) = compiler.makeBinaryOpNode("<=", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2179 "build/parser.tab.cpp"
    break;

  case 82: /* expr: expr "'>'" expr  */
#line 231 "src/parser.y"
                   { (yyval.nodeVal) = compiler.makeBinaryOpNode(">", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2185 "build/parser.tab.cpp"
    break;

  case 83: /* expr: expr "'>='" expr  */
#line 232 "src/parser.y"
                   { (yyval.nodeVal) = compiler.makeBinaryOpNode(">=", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2191 "build/parser.tab.cpp"
    break;

  case 84: /* expr: expr "'+'" expr  */
#line 233 "src/parser.y"
                     { (yyval.nodeVal) = compiler.makeBinaryOpNode("+", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2197 "build/parser.tab.cpp"
    break;

  case 85: /* expr: expr "'-'" expr  */
#line 234 "src/parser.y"
                      { (yyval.nodeVal) = compiler.makeBinaryOpNode("-", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2203 "build/parser.tab.cpp"
    break;

  case 86: /* expr: expr "'*'" expr  */
#line 235 "src/parser.y"
                    { (yyval.nodeVal) = compiler.makeBinaryOpNode("*", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2209 "build/parser.tab.cpp"
    break;

  case 87: /* expr: expr "'/'" expr  */
#line 236 "src/parser.y"
                    { (yyval.nodeVal) = compiler.makeBinaryOpNode("/", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2215 "build/parser.tab.cpp"
    break;

  case 88: /* expr: expr "'%'" expr  */
#line 237 "src/parser.y"
                    { (yyval.nodeVal) = compiler.makeBinaryOpNode("%", (yyvsp[-2].nodeVal), (yyvsp[0].nodeVal), yylineno); }
#line 2221 "build/parser.tab.cpp"
    break;

  case 89: /* expr: "'!'" expr  */
#line 238 "src/parser.y"
               { (yyval.nodeVal) = compiler.makeUnaryOpNode("!", (yyvsp[0].nodeVal), yylineno); }
#line 2227 "build/parser.tab.cpp"
    break;

  case 90: /* expr: "'-'" expr  */
#line 239 "src/parser.y"
                              { (yyval.nodeVal) = compiler.makeUnaryOpNode("-", (yyvsp[0].nodeVal), yylineno); }
#line 2233 "build/parser.tab.cpp"
    break;

  case 91: /* expr: "'('" expr "')'"  */
#line 240 "src/parser.y"
                         { (yyval.nodeVal) = (yyvsp[-1].nodeVal); }
#line 2239 "build/parser.tab.cpp"
    break;

  case 92: /* expr: "integer literal"  */
#line 241 "src/parser.y"
              { (yyval.nodeVal) = compiler.makeConstNode(TypeInfo::makeInt(), (yyvsp[0].strVal), yylineno); }
#line 2245 "build/parser.tab.cpp"
    break;

  case 93: /* expr: "float literal"  */
#line 242 "src/parser.y"
                { (yyval.nodeVal) = compiler.makeConstNode(TypeInfo::makeFloat(), (yyvsp[0].strVal), yylineno); }
#line 2251 "build/parser.tab.cpp"
    break;

  case 94: /* expr: "string literal"  */
#line 243 "src/parser.y"
                 { (yyval.nodeVal) = compiler.makeConstNode(TypeInfo::makeString(), (yyvsp[0].strVal), yylineno); }
#line 2257 "build/parser.tab.cpp"
    break;

  case 95: /* expr: "'true'"  */
#line 244 "src/parser.y"
               { (yyval.nodeVal) = compiler.makeConstNode(TypeInfo::makeBool(), (yyvsp[0].strVal), yylineno); }
#line 2263 "build/parser.tab.cpp"
    break;

  case 96: /* expr: "'false'"  */
#line 245 "src/parser.y"
                { (yyval.nodeVal) = compiler.makeConstNode(TypeInfo::makeBool(), (yyvsp[0].strVal), yylineno); }
#line 2269 "build/parser.tab.cpp"
    break;

  case 97: /* expr: lvalue  */
#line 246 "src/parser.y"
             { (yyval.nodeVal) = (yyvsp[0].nodeVal); }
#line 2275 "build/parser.tab.cpp"
    break;

  case 98: /* expr: func_call  */
#line 247 "src/parser.y"
                { (yyval.nodeVal) = (yyvsp[0].nodeVal); }
#line 2281 "build/parser.tab.cpp"
    break;

  case 99: /* expr: "identifier" "'{'" field_init_list "'}'"  */
#line 248 "src/parser.y"
                                       { (yyval.nodeVal) = compiler.makeRecordLitNode((yyvsp[-3].strVal), (yyvsp[-1].fieldInitListVal), yylineno); }
#line 2287 "build/parser.tab.cpp"
    break;


#line 2291 "build/parser.tab.cpp"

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
          = {yyssp, yytoken};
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
        yyerror (compiler, yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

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
                      yytoken, &yylval, compiler);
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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, compiler);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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
  yyerror (compiler, YY_("memory exhausted"));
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
                  yytoken, &yylval, compiler);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, compiler);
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

#line 251 "src/parser.y"

