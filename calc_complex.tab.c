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

#include "calc_complex.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_REAL = 3,                       /* REAL  */
  YYSYMBOL_COMPLEJO_STR = 4,               /* COMPLEJO_STR  */
  YYSYMBOL_IMAGINARY = 5,                  /* IMAGINARY  */
  YYSYMBOL_IDENTIFIER = 6,                 /* IDENTIFIER  */
  YYSYMBOL_WHERE = 7,                      /* WHERE  */
  YYSYMBOL_THEN = 8,                       /* THEN  */
  YYSYMBOL_FMT_B = 9,                      /* FMT_B  */
  YYSYMBOL_FMT_C = 10,                     /* FMT_C  */
  YYSYMBOL_FMT_P = 11,                     /* FMT_P  */
  YYSYMBOL_FMT_E = 12,                     /* FMT_E  */
  YYSYMBOL_13_ = 13,                       /* '+'  */
  YYSYMBOL_14_ = 14,                       /* '-'  */
  YYSYMBOL_15_ = 15,                       /* '*'  */
  YYSYMBOL_16_ = 16,                       /* '/'  */
  YYSYMBOL_UMENOS = 17,                    /* UMENOS  */
  YYSYMBOL_18_n_ = 18,                     /* '\n'  */
  YYSYMBOL_19_ = 19,                       /* '='  */
  YYSYMBOL_20_ = 20,                       /* '('  */
  YYSYMBOL_21_ = 21,                       /* ')'  */
  YYSYMBOL_YYACCEPT = 22,                  /* $accept  */
  YYSYMBOL_lineas = 23,                    /* lineas  */
  YYSYMBOL_expresion_completa = 24,        /* expresion_completa  */
  YYSYMBOL_formato_opcional = 25,          /* formato_opcional  */
  YYSYMBOL_lista_asignaciones = 26,        /* lista_asignaciones  */
  YYSYMBOL_asignacion = 27,                /* asignacion  */
  YYSYMBOL_linea_con_formato = 28,         /* linea_con_formato  */
  YYSYMBOL_expr = 29,                      /* expr  */
  YYSYMBOL_numero_complejo = 30            /* numero_complejo  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;



/* Unqualified %code blocks.  */
#line 62 "calc_complex.y"

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <math.h>
    extern FILE *yyin;
    
    #define PI 3.14159265358979323846
    
    void yyerror(const char *s);
    int yylex(void);
    int yydebug = 0;
    
    /* Tabla de símbolos global */
    Simbolo tabla_simbolos[MAX_SYMBOLS];
    int num_simbolos = 0;
    
    /* === NUEVAS: Funciones para el AST === */
    Nodo* crear_nodo_numero(Complex c, const char *expr_str);
    Nodo* crear_nodo_variable(const char *nombre);
    Nodo* crear_nodo_binario(TipoNodo tipo, Nodo *izq, Nodo *der, const char *op);
    Nodo* crear_nodo_unario(Nodo *expr);
    Complex evaluar_nodo(Nodo *nodo);
    void liberar_nodo(Nodo *nodo);
    
    /* Funciones de conversión */
    Complex cartesiano_a_complejo(double x, double y);
    Complex polar_a_complejo(double r, double theta);
    Complex exponencial_a_complejo(double r, double theta);
    
    /* Funciones de impresión */
    void print_complex(Complex c, Formato formato, const char *expr_str);
    void print_binaria(Complex c);
    void print_cartesiana(Complex c);
    void print_polar(Complex c);
    void print_exponencial(Complex c);
    
    /* Funciones auxiliares */
    double complejo_modulo(Complex c);
    double complejo_argumento(Complex c);
    double grados_a_radianes(double grados);
    double radianes_a_grados(double radianes);
    char* construir_expresion(const char *izq, const char *op, const char *der);
    
    /* Funciones de tabla de símbolos */
    void agregar_simbolo(const char *nombre, Complex valor);
    Complex* buscar_simbolo(const char *nombre);
    void limpiar_tabla_simbolos();
    
    Formato formato_salida_defecto = FMT_BINARIA;
    FILE *archivo_entrada = NULL;
    FILE *archivo_salida = NULL;

#line 188 "calc_complex.tab.c"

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
typedef yytype_int8 yy_state_t;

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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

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
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   77

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  22
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  9
/* YYNRULES -- Number of rules.  */
#define YYNRULES  32
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  44

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   268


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
      18,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      20,    21,    15,    13,     2,    14,     2,    16,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    19,     2,     2,     2,     2,     2,     2,     2,     2,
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
       5,     6,     7,     8,     9,    10,    11,    12,    17
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   145,   145,   157,   170,   171,   172,   177,   182,   199,
     200,   201,   202,   203,   207,   210,   221,   238,   243,   248,
     253,   258,   266,   269,   272,   275,   278,   285,   288,   292,
     298,   307,   331
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "REAL", "COMPLEJO_STR",
  "IMAGINARY", "IDENTIFIER", "WHERE", "THEN", "FMT_B", "FMT_C", "FMT_P",
  "FMT_E", "'+'", "'-'", "'*'", "'/'", "UMENOS", "'\\n'", "'='", "'('",
  "')'", "$accept", "lineas", "expresion_completa", "formato_opcional",
  "lista_asignaciones", "asignacion", "linea_con_formato", "expr",
  "numero_complejo", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-18)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-6)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
       5,   -17,    26,   -18,   -18,   -18,   -18,   -18,   -18,    31,
     -18,    31,   -11,   -18,    43,   -18,   -18,    47,   -18,     6,
     -18,   -18,   -18,   -18,    31,    31,    31,    31,   -18,    -6,
      60,   -18,   -12,   -12,   -18,   -18,    31,   -18,   -18,   -18,
     -18,   -18,   -18,    61
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     6,     1,    30,    32,    31,    28,     0,
       4,     0,     3,     7,    17,    29,    27,     0,     2,     0,
      18,    19,    20,    21,     0,     0,     0,     0,    26,     0,
       9,    14,    22,    23,    24,    25,     0,    10,    11,    12,
      13,     8,    15,    16
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -18,   -18,   -18,   -18,   -18,   -16,   -18,    -9,   -18
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     2,    12,    41,    30,    31,    13,    14,    15
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      16,     3,    17,    26,    27,    -5,     1,    18,    -5,    -5,
      -5,    -5,    29,    36,    42,    32,    33,    34,    35,    -5,
       0,     0,     0,    -5,     0,    -5,     4,    43,     0,     5,
       6,     7,     8,     0,     5,     6,     7,     8,     0,     0,
       9,     0,     0,     0,    10,     9,    11,     0,     0,     0,
      19,    11,    20,    21,    22,    23,    24,    25,    26,    27,
      24,    25,    26,    27,     0,     0,    29,     0,    28,    37,
      38,    39,    40,     0,    24,    25,    26,    27
};

static const yytype_int8 yycheck[] =
{
       9,    18,    11,    15,    16,     0,     1,    18,     3,     4,
       5,     6,     6,    19,    30,    24,    25,    26,    27,    14,
      -1,    -1,    -1,    18,    -1,    20,     0,    36,    -1,     3,
       4,     5,     6,    -1,     3,     4,     5,     6,    -1,    -1,
      14,    -1,    -1,    -1,    18,    14,    20,    -1,    -1,    -1,
       7,    20,     9,    10,    11,    12,    13,    14,    15,    16,
      13,    14,    15,    16,    -1,    -1,     6,    -1,    21,     9,
      10,    11,    12,    -1,    13,    14,    15,    16
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,    23,    18,     0,     3,     4,     5,     6,    14,
      18,    20,    24,    28,    29,    30,    29,    29,    18,     7,
       9,    10,    11,    12,    13,    14,    15,    16,    21,     6,
      26,    27,    29,    29,    29,    29,    19,     9,    10,    11,
      12,    25,    27,    29
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    22,    23,    23,    23,    23,    23,    24,    24,    25,
      25,    25,    25,    25,    26,    26,    27,    28,    28,    28,
      28,    28,    29,    29,    29,    29,    29,    29,    29,    29,
      30,    30,    30
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     3,     2,     2,     0,     2,     1,     4,     0,
       1,     1,     1,     1,     1,     2,     3,     1,     2,     2,
       2,     2,     3,     3,     3,     3,     3,     2,     1,     1,
       1,     1,     1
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
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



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
  case 2: /* lineas: lineas expresion_completa '\n'  */
#line 145 "calc_complex.y"
                                         { 
          Complex resultado = evaluar_nodo((yyvsp[-1].expr_fmt).arbol);
          print_complex(resultado, (yyvsp[-1].expr_fmt).formato, (yyvsp[-1].expr_fmt).expresion_str); 
          FILE *out = archivo_salida ? archivo_salida : stdout;
          fprintf(out, "\n");
          if (archivo_salida) {
              fflush(archivo_salida);
          }
          free((yyvsp[-1].expr_fmt).expresion_str);
          liberar_nodo((yyvsp[-1].expr_fmt).arbol);
          limpiar_tabla_simbolos();
      }
#line 1179 "calc_complex.tab.c"
    break;

  case 3: /* lineas: lineas expresion_completa  */
#line 157 "calc_complex.y"
                                         { 
          /* Permitir última línea sin salto de línea */
          Complex resultado = evaluar_nodo((yyvsp[0].expr_fmt).arbol);
          print_complex(resultado, (yyvsp[0].expr_fmt).formato, (yyvsp[0].expr_fmt).expresion_str); 
          FILE *out = archivo_salida ? archivo_salida : stdout;
          fprintf(out, "\n");
          if (archivo_salida) {
              fflush(archivo_salida);
          }
          free((yyvsp[0].expr_fmt).expresion_str);
          liberar_nodo((yyvsp[0].expr_fmt).arbol);
          limpiar_tabla_simbolos();
      }
#line 1197 "calc_complex.tab.c"
    break;

  case 6: /* lineas: error '\n'  */
#line 172 "calc_complex.y"
                           { yyerror("Error de sintaxis"); yyerrok; limpiar_tabla_simbolos(); }
#line 1203 "calc_complex.tab.c"
    break;

  case 7: /* expresion_completa: linea_con_formato  */
#line 177 "calc_complex.y"
                                                  {
          (yyval.expr_fmt).arbol = (yyvsp[0].expr_fmt).arbol;
          (yyval.expr_fmt).expresion_str = (yyvsp[0].expr_fmt).expresion_str;
          (yyval.expr_fmt).formato = (yyvsp[0].expr_fmt).formato;
      }
#line 1213 "calc_complex.tab.c"
    break;

  case 8: /* expresion_completa: expr WHERE lista_asignaciones formato_opcional  */
#line 182 "calc_complex.y"
                                                      {
          /* La expresión ya está en el AST, las variables están en la tabla */
          (yyval.expr_fmt).arbol = (yyvsp[-3].nodo);
          
          /* Construir string completo con where */
          size_t len = strlen((yyvsp[-3].nodo)->expresion_str) + strlen(" where ") + strlen((yyvsp[-1].str)) + 1;
          char *full_expr = malloc(len);
          sprintf(full_expr, "%s where %s", (yyvsp[-3].nodo)->expresion_str, (yyvsp[-1].str));
          
          (yyval.expr_fmt).expresion_str = full_expr;
          (yyval.expr_fmt).formato = (yyvsp[0].real);
          
          free((yyvsp[-1].str));
      }
#line 1232 "calc_complex.tab.c"
    break;

  case 9: /* formato_opcional: %empty  */
#line 199 "calc_complex.y"
                            { (yyval.real) = formato_salida_defecto; }
#line 1238 "calc_complex.tab.c"
    break;

  case 10: /* formato_opcional: FMT_B  */
#line 200 "calc_complex.y"
                           { (yyval.real) = FMT_BINARIA; }
#line 1244 "calc_complex.tab.c"
    break;

  case 11: /* formato_opcional: FMT_C  */
#line 201 "calc_complex.y"
                           { (yyval.real) = FMT_CARTESIANA; }
#line 1250 "calc_complex.tab.c"
    break;

  case 12: /* formato_opcional: FMT_P  */
#line 202 "calc_complex.y"
                           { (yyval.real) = FMT_POLAR; }
#line 1256 "calc_complex.tab.c"
    break;

  case 13: /* formato_opcional: FMT_E  */
#line 203 "calc_complex.y"
                           { (yyval.real) = FMT_EXPONENCIAL; }
#line 1262 "calc_complex.tab.c"
    break;

  case 14: /* lista_asignaciones: asignacion  */
#line 207 "calc_complex.y"
                                        {
          (yyval.str) = (yyvsp[0].str);
      }
#line 1270 "calc_complex.tab.c"
    break;

  case 15: /* lista_asignaciones: lista_asignaciones asignacion  */
#line 210 "calc_complex.y"
                                    {
          size_t len = strlen((yyvsp[-1].str)) + strlen(" ") + strlen((yyvsp[0].str)) + 1;
          char *result = malloc(len);
          sprintf(result, "%s %s", (yyvsp[-1].str), (yyvsp[0].str));
          (yyval.str) = result;
          free((yyvsp[-1].str));
          free((yyvsp[0].str));
      }
#line 1283 "calc_complex.tab.c"
    break;

  case 16: /* asignacion: IDENTIFIER '=' expr  */
#line 221 "calc_complex.y"
                                         {
          /* Evaluar la expresión AHORA (puede usar variables ya definidas) */
          Complex valor = evaluar_nodo((yyvsp[0].nodo));
          agregar_simbolo((yyvsp[-2].str), valor);
          
          /* Construir string de asignación */
          size_t len = strlen((yyvsp[-2].str)) + strlen("=") + strlen((yyvsp[0].nodo)->expresion_str) + 1;
          char *result = malloc(len);
          sprintf(result, "%s=%s", (yyvsp[-2].str), (yyvsp[0].nodo)->expresion_str);
          
          (yyval.str) = result;
          free((yyvsp[-2].str));
          liberar_nodo((yyvsp[0].nodo));
      }
#line 1302 "calc_complex.tab.c"
    break;

  case 17: /* linea_con_formato: expr  */
#line 238 "calc_complex.y"
                          { 
          (yyval.expr_fmt).arbol = (yyvsp[0].nodo);
          (yyval.expr_fmt).expresion_str = (yyvsp[0].nodo)->expresion_str ? strdup((yyvsp[0].nodo)->expresion_str) : strdup("");
          (yyval.expr_fmt).formato = formato_salida_defecto;
      }
#line 1312 "calc_complex.tab.c"
    break;

  case 18: /* linea_con_formato: expr FMT_B  */
#line 243 "calc_complex.y"
                          { 
          (yyval.expr_fmt).arbol = (yyvsp[-1].nodo);
          (yyval.expr_fmt).expresion_str = (yyvsp[-1].nodo)->expresion_str ? strdup((yyvsp[-1].nodo)->expresion_str) : strdup("");
          (yyval.expr_fmt).formato = FMT_BINARIA;
      }
#line 1322 "calc_complex.tab.c"
    break;

  case 19: /* linea_con_formato: expr FMT_C  */
#line 248 "calc_complex.y"
                          { 
          (yyval.expr_fmt).arbol = (yyvsp[-1].nodo);
          (yyval.expr_fmt).expresion_str = (yyvsp[-1].nodo)->expresion_str ? strdup((yyvsp[-1].nodo)->expresion_str) : strdup("");
          (yyval.expr_fmt).formato = FMT_CARTESIANA;
      }
#line 1332 "calc_complex.tab.c"
    break;

  case 20: /* linea_con_formato: expr FMT_P  */
#line 253 "calc_complex.y"
                          { 
          (yyval.expr_fmt).arbol = (yyvsp[-1].nodo);
          (yyval.expr_fmt).expresion_str = (yyvsp[-1].nodo)->expresion_str ? strdup((yyvsp[-1].nodo)->expresion_str) : strdup("");
          (yyval.expr_fmt).formato = FMT_POLAR;
      }
#line 1342 "calc_complex.tab.c"
    break;

  case 21: /* linea_con_formato: expr FMT_E  */
#line 258 "calc_complex.y"
                          { 
          (yyval.expr_fmt).arbol = (yyvsp[-1].nodo);
          (yyval.expr_fmt).expresion_str = (yyvsp[-1].nodo)->expresion_str ? strdup((yyvsp[-1].nodo)->expresion_str) : strdup("");
          (yyval.expr_fmt).formato = FMT_EXPONENCIAL;
      }
#line 1352 "calc_complex.tab.c"
    break;

  case 22: /* expr: expr '+' expr  */
#line 266 "calc_complex.y"
                           { 
          (yyval.nodo) = crear_nodo_binario(NODE_SUMA, (yyvsp[-2].nodo), (yyvsp[0].nodo), "+");
      }
#line 1360 "calc_complex.tab.c"
    break;

  case 23: /* expr: expr '-' expr  */
#line 269 "calc_complex.y"
                           { 
          (yyval.nodo) = crear_nodo_binario(NODE_RESTA, (yyvsp[-2].nodo), (yyvsp[0].nodo), "-");
      }
#line 1368 "calc_complex.tab.c"
    break;

  case 24: /* expr: expr '*' expr  */
#line 272 "calc_complex.y"
                           { 
          (yyval.nodo) = crear_nodo_binario(NODE_MULT, (yyvsp[-2].nodo), (yyvsp[0].nodo), "*");
      }
#line 1376 "calc_complex.tab.c"
    break;

  case 25: /* expr: expr '/' expr  */
#line 275 "calc_complex.y"
                           { 
          (yyval.nodo) = crear_nodo_binario(NODE_DIV, (yyvsp[-2].nodo), (yyvsp[0].nodo), "/");
      }
#line 1384 "calc_complex.tab.c"
    break;

  case 26: /* expr: '(' expr ')'  */
#line 278 "calc_complex.y"
                           { 
          (yyval.nodo) = (yyvsp[-1].nodo);
          char *temp = malloc(strlen((yyvsp[-1].nodo)->expresion_str) + 3);
          sprintf(temp, "(%s)", (yyvsp[-1].nodo)->expresion_str);
          free((yyvsp[-1].nodo)->expresion_str);
          (yyvsp[-1].nodo)->expresion_str = temp;
      }
#line 1396 "calc_complex.tab.c"
    break;

  case 27: /* expr: '-' expr  */
#line 285 "calc_complex.y"
                            { 
          (yyval.nodo) = crear_nodo_unario((yyvsp[0].nodo));
      }
#line 1404 "calc_complex.tab.c"
    break;

  case 28: /* expr: IDENTIFIER  */
#line 288 "calc_complex.y"
                           {
          (yyval.nodo) = crear_nodo_variable((yyvsp[0].str));
          free((yyvsp[0].str));
      }
#line 1413 "calc_complex.tab.c"
    break;

  case 29: /* expr: numero_complejo  */
#line 292 "calc_complex.y"
                           { 
          (yyval.nodo) = (yyvsp[0].nodo);
      }
#line 1421 "calc_complex.tab.c"
    break;

  case 30: /* numero_complejo: REAL  */
#line 298 "calc_complex.y"
                           { 
          Complex c;
          c.real = (yyvsp[0].real); 
          c.imag = 0;
          char *expr_str = malloc(50);
          sprintf(expr_str, "%.6g", (yyvsp[0].real));
          (yyval.nodo) = crear_nodo_numero(c, expr_str);
          free(expr_str);
      }
#line 1435 "calc_complex.tab.c"
    break;

  case 31: /* numero_complejo: IMAGINARY  */
#line 307 "calc_complex.y"
                           {
          char *str = (yyvsp[0].str);
          Complex c;
          c.real = 0;
          
          if (strcmp(str, "i") == 0 || strcmp(str, "I") == 0) {
              c.imag = 1.0;
          } else if (strcmp(str, "-i") == 0 || strcmp(str, "-I") == 0) {
              c.imag = -1.0;
          } else if (strcmp(str, "+i") == 0 || strcmp(str, "+I") == 0) {
              c.imag = 1.0;
          } else {
              char *temp = strdup(str);
              int len = strlen(temp);
              if (temp[len-1] == 'i' || temp[len-1] == 'I') {
                  temp[len-1] = '\0';
              }
              c.imag = atof(temp);
              free(temp);
          }
          
          (yyval.nodo) = crear_nodo_numero(c, (yyvsp[0].str));
          free((yyvsp[0].str));
      }
#line 1464 "calc_complex.tab.c"
    break;

  case 32: /* numero_complejo: COMPLEJO_STR  */
#line 331 "calc_complex.y"
                           { 
          char *str = (yyvsp[0].str);
          Complex c = {0, 0};
          
          if (strchr(str, ',')) {
              double x, y;
              if (sscanf(str, "(%lf,%lf)", &x, &y) == 2) {
                  c = cartesiano_a_complejo(x, y);
              }
          } else if (strstr(str, "∠") || strstr(str, "<")) {
              double r, theta;
              if (sscanf(str, "%lf∠%lf", &r, &theta) == 2 || 
                  sscanf(str, "%lf<%lf", &r, &theta) == 2) {
                  c = polar_a_complejo(r, grados_a_radianes(theta));
              }
          } else if (strstr(str, "e^")) {
              double r, theta;
              if (sscanf(str, "%lf*e^(%lfi)", &r, &theta) == 2) {
                  c = exponencial_a_complejo(r, theta);
              }
          } else {
              int len = strlen(str);
              int sign_pos = -1;
              
              for (int i = len - 2; i > 0; i--) {
                  if ((str[i] == '+' || str[i] == '-') && 
                      (str[i-1] >= '0' && str[i-1] <= '9')) {
                      sign_pos = i;
                      break;
                  }
              }
              
              if (sign_pos > 0) {
                  char *temp = strdup(str);
                  temp[sign_pos] = '\0';
                  c.real = atof(temp);
                  c.imag = atof(temp + sign_pos + 1);
                  if (str[sign_pos] == '-') {
                      c.imag = -c.imag;
                  }
                  free(temp);
              } else if (strchr(str, 'i') || strchr(str, 'I')) {
                  c.real = 0;
                  c.imag = atof(str);
              } else {
                  c.real = atof(str);
                  c.imag = 0;
              }
          }
          
          (yyval.nodo) = crear_nodo_numero(c, (yyvsp[0].str));
          free((yyvsp[0].str));
      }
#line 1522 "calc_complex.tab.c"
    break;


#line 1526 "calc_complex.tab.c"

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
      yyerror (YY_("syntax error"));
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
                      yytoken, &yylval);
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
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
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
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 386 "calc_complex.y"


void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

/* === NUEVAS FUNCIONES PARA EL AST === */

Nodo* crear_nodo_numero(Complex c, const char *expr_str) {
    Nodo *nodo = malloc(sizeof(Nodo));
    nodo->tipo = NODE_NUMERO;
    nodo->dato.numero = c;
    nodo->expresion_str = strdup(expr_str);
    return nodo;
}

Nodo* crear_nodo_variable(const char *nombre) {
    Nodo *nodo = malloc(sizeof(Nodo));
    nodo->tipo = NODE_VARIABLE;
    nodo->dato.variable = strdup(nombre);
    nodo->expresion_str = strdup(nombre);
    return nodo;
}

Nodo* crear_nodo_binario(TipoNodo tipo, Nodo *izq, Nodo *der, const char *op) {
    Nodo *nodo = malloc(sizeof(Nodo));
    nodo->tipo = tipo;
    nodo->dato.binario.izq = izq;
    nodo->dato.binario.der = der;
    nodo->expresion_str = construir_expresion(izq->expresion_str, op, der->expresion_str);
    return nodo;
}

Nodo* crear_nodo_unario(Nodo *expr) {
    Nodo *nodo = malloc(sizeof(Nodo));
    nodo->tipo = NODE_NEG;
    nodo->dato.unario = expr;
    char *temp = malloc(strlen(expr->expresion_str) + 3);
    sprintf(temp, "-%s", expr->expresion_str);
    nodo->expresion_str = temp;
    return nodo;
}

Complex evaluar_nodo(Nodo *nodo) {
    Complex resultado = {0, 0};
    
    if (!nodo) return resultado;
    
    switch (nodo->tipo) {
        case NODE_NUMERO:
            return nodo->dato.numero;
            
        case NODE_VARIABLE: {
            Complex *valor = buscar_simbolo(nodo->dato.variable);
            if (valor) {
                return *valor;
            } else {
                char error_msg[256];
                sprintf(error_msg, "Variable '%s' no definida", nodo->dato.variable);
                yyerror(error_msg);
                return resultado;
            }
        }
            
        case NODE_SUMA: {
            Complex izq = evaluar_nodo(nodo->dato.binario.izq);
            Complex der = evaluar_nodo(nodo->dato.binario.der);
            resultado.real = izq.real + der.real;
            resultado.imag = izq.imag + der.imag;
            return resultado;
        }
            
        case NODE_RESTA: {
            Complex izq = evaluar_nodo(nodo->dato.binario.izq);
            Complex der = evaluar_nodo(nodo->dato.binario.der);
            resultado.real = izq.real - der.real;
            resultado.imag = izq.imag - der.imag;
            return resultado;
        }
            
        case NODE_MULT: {
            Complex izq = evaluar_nodo(nodo->dato.binario.izq);
            Complex der = evaluar_nodo(nodo->dato.binario.der);
            resultado.real = izq.real * der.real - izq.imag * der.imag;
            resultado.imag = izq.real * der.imag + izq.imag * der.real;
            return resultado;
        }
            
        case NODE_DIV: {
            Complex izq = evaluar_nodo(nodo->dato.binario.izq);
            Complex der = evaluar_nodo(nodo->dato.binario.der);
            double divisor = der.real * der.real + der.imag * der.imag;
            if (divisor == 0) {
                yyerror("División por cero");
                return resultado;
            }
            resultado.real = (izq.real * der.real + izq.imag * der.imag) / divisor;
            resultado.imag = (izq.imag * der.real - izq.real * der.imag) / divisor;
            return resultado;
        }
            
        case NODE_NEG: {
            Complex val = evaluar_nodo(nodo->dato.unario);
            resultado.real = -val.real;
            resultado.imag = -val.imag;
            return resultado;
        }
    }
    
    return resultado;
}

void liberar_nodo(Nodo *nodo) {
    if (!nodo) return;
    
    switch (nodo->tipo) {
        case NODE_NUMERO:
            break;
        case NODE_VARIABLE:
            free(nodo->dato.variable);
            break;
        case NODE_SUMA:
        case NODE_RESTA:
        case NODE_MULT:
        case NODE_DIV:
            liberar_nodo(nodo->dato.binario.izq);
            liberar_nodo(nodo->dato.binario.der);
            break;
        case NODE_NEG:
            liberar_nodo(nodo->dato.unario);
            break;
    }
    
    if (nodo->expresion_str) {
        free(nodo->expresion_str);
    }
    free(nodo);
}

/* === FUNCIONES DE TABLA DE SÍMBOLOS === */

void agregar_simbolo(const char *nombre, Complex valor) {
    for (int i = 0; i < num_simbolos; i++) {
        if (strcmp(tabla_simbolos[i].nombre, nombre) == 0) {
            tabla_simbolos[i].valor = valor;
            return;
        }
    }
    
    if (num_simbolos < MAX_SYMBOLS) {
        tabla_simbolos[num_simbolos].nombre = strdup(nombre);
        tabla_simbolos[num_simbolos].valor = valor;
        num_simbolos++;
    } else {
        yyerror("Tabla de símbolos llena");
    }
}

Complex* buscar_simbolo(const char *nombre) {
    for (int i = 0; i < num_simbolos; i++) {
        if (strcmp(tabla_simbolos[i].nombre, nombre) == 0) {
            return &tabla_simbolos[i].valor;
        }
    }
    return NULL;
}

void limpiar_tabla_simbolos() {
    for (int i = 0; i < num_simbolos; i++) {
        free(tabla_simbolos[i].nombre);
    }
    num_simbolos = 0;
}

/* === FUNCIONES DE CONVERSIÓN === */

Complex cartesiano_a_complejo(double x, double y) {
    Complex c;
    c.real = x;
    c.imag = y;
    return c;
}

Complex polar_a_complejo(double r, double theta) {
    Complex c;
    c.real = r * cos(theta);
    c.imag = r * sin(theta);
    return c;
}

Complex exponencial_a_complejo(double r, double theta) {
    return polar_a_complejo(r, theta);
}

/* === FUNCIONES AUXILIARES === */

double complejo_modulo(Complex c) {
    return sqrt(c.real * c.real + c.imag * c.imag);
}

double complejo_argumento(Complex c) {
    return atan2(c.imag, c.real);
}

double grados_a_radianes(double grados) {
    return grados * PI / 180.0;
}

double radianes_a_grados(double radianes) {
    return radianes * 180.0 / PI;
}

char* construir_expresion(const char *izq, const char *op, const char *der) {
    size_t len = strlen(izq) + strlen(op) + strlen(der) + 5;
    char *result = malloc(len);
    sprintf(result, "%s %s %s", izq, op, der);
    return result;
}

/* === FUNCIONES DE IMPRESIÓN === */

void print_binaria(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    
    if (fabs(c.imag) < 1e-10) {
        fprintf(out, "%.6g", c.real);
    } else if (fabs(c.real) < 1e-10) {
        fprintf(out, "%.6gi", c.imag);
    } else if (c.imag > 0) {
        fprintf(out, "%.6g+%.6gi", c.real, c.imag);
    } else {
        fprintf(out, "%.6g%.6gi", c.real, c.imag);
    }
}

void print_cartesiana(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    fprintf(out, "(%.6g,%.6g)", c.real, c.imag);
}

void print_polar(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    double r = complejo_modulo(c);
    double theta = complejo_argumento(c);
    double theta_grados = radianes_a_grados(theta);
    fprintf(out, "%.6g∠%.6g°", r, theta_grados);
}

void print_exponencial(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    double r = complejo_modulo(c);
    double theta = complejo_argumento(c);
    fprintf(out, "%.6g*e^(%.6gi)", r, theta);
}

void print_complex(Complex c, Formato formato, const char *expr_str) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    
    fprintf(out, "%s = ", expr_str);
    
    switch (formato) {
        case FMT_BINARIA:
            print_binaria(c);
            break;
        case FMT_CARTESIANA:
            print_cartesiana(c);
            break;
        case FMT_POLAR:
            print_polar(c);
            break;
        case FMT_EXPONENCIAL:
            print_exponencial(c);
            break;
    }
}

/* === MAIN === */

void mostrar_uso(const char *programa) {
    fprintf(stderr, "Uso: %s [-b|-c|-p|-e] [-i archivo_entrada] [-o archivo_salida]\n", programa);
    fprintf(stderr, "\nFormatos de salida por defecto:\n");
    fprintf(stderr, "  -b  Binaria (a+bi) [por defecto]\n");
    fprintf(stderr, "  -c  Cartesiana (a,b)\n");
    fprintf(stderr, "  -p  Polar (r∠θ)\n");
    fprintf(stderr, "  -e  Exponencial (r*e^(θi))\n");
    fprintf(stderr, "\nOpciones de archivo:\n");
    fprintf(stderr, "  -i archivo  Lee entrada desde archivo\n");
    fprintf(stderr, "  -o archivo  Escribe salida a archivo\n");
    fprintf(stderr, "\nFormatos de entrada aceptados:\n");
    fprintf(stderr, "  Binaria: a+bi, a-bi, bi, i\n");
    fprintf(stderr, "  Cartesiana: (a,b)\n");
    fprintf(stderr, "  Polar: r∠θ (θ en grados)\n");
    fprintf(stderr, "  Exponencial: r*e^(θi) (θ en radianes)\n");
    fprintf(stderr, "\nFlags por línea:\n");
    fprintf(stderr, "  :b  Binaria  :c  Cartesiana  :p  Polar  :e  Exponencial\n");
    fprintf(stderr, "\nCláusula WHERE (NUEVA SINTAXIS):\n");
    fprintf(stderr, "  expresion where var1=valor1 var2=valor2\n");
    fprintf(stderr, "\nEjemplos:\n");
    fprintf(stderr, "  3+4i * 5-2i\n");
    fprintf(stderr, "  x+y where x=5+1i y=2i :p\n");
    fprintf(stderr, "  a-b+3i where a=10+i b=a+a :c\n");
}

int main(int argc, char **argv) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-b") == 0) {
            formato_salida_defecto = FMT_BINARIA;
        } else if (strcmp(argv[i], "-c") == 0) {
            formato_salida_defecto = FMT_CARTESIANA;
        } else if (strcmp(argv[i], "-p") == 0) {
            formato_salida_defecto = FMT_POLAR;
        } else if (strcmp(argv[i], "-e") == 0) {
            formato_salida_defecto = FMT_EXPONENCIAL;
        } else if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            i++;
            archivo_entrada = fopen(argv[i], "r");
            if (!archivo_entrada) {
                fprintf(stderr, "Error: no se puede abrir %s\n", argv[i]);
                return 1;
            }
            yyin = archivo_entrada;
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            i++;
            archivo_salida = fopen(argv[i], "w");
            if (!archivo_salida) {
                fprintf(stderr, "Error: no se puede crear %s\n", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            mostrar_uso(argv[0]);
            return 0;
        } else {
            fprintf(stderr, "Opción desconocida: %s\n", argv[i]);
            mostrar_uso(argv[0]);
            return 1;
        }
    }
    
    if (!archivo_entrada) {
        printf("Calculadora de números complejos (Ctrl+D para salir)\n");
        printf("Formato de salida: ");
        switch (formato_salida_defecto) {
            case FMT_BINARIA: printf("Binaria (a+bi)\n"); break;
            case FMT_CARTESIANA: printf("Cartesiana (a,b)\n"); break;
            case FMT_POLAR: printf("Polar (r∠θ)\n"); break;
            case FMT_EXPONENCIAL: printf("Exponencial (r*e^(θi))\n"); break;
        }
        printf("Sintaxis: expresion where var1=val1 var2=val2\n\n");
    }
    
    yyparse();
    
    if (archivo_entrada) fclose(archivo_entrada);
    if (archivo_salida) fclose(archivo_salida);
    
    return 0;
}
