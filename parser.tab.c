
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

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

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.4.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 1 "parser.y"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "symbol_table.h"

extern int yylex();
extern FILE *yyin;
extern int yylineno;

void yyerror(const char *msg);

/* =====================================================
               AST STRUCTURES
===================================================== */
typedef enum {
    NODE_INT, NODE_FLOAT, NODE_CHAR, NODE_STRING, NODE_BOOL,
    NODE_VAR, NODE_ASSIGN, NODE_PRINT, NODE_SCAN,
    NODE_IF, NODE_WHILE, NODE_FOR, NODE_SEQ, NODE_BINOP, NODE_NOT,
    NODE_ARRAY_DECL, NODE_ARRAY_ACCESS, NODE_ARRAY_ASSIGN,
    NODE_ARRAY2D_DECL, NODE_ARRAY2D_ACCESS, NODE_ARRAY2D_ASSIGN,
    NODE_ARRAY_INIT, NODE_ARRAY2D_INIT, NODE_POWER,
    NODE_FUNCTION, NODE_RETURN, NODE_FUNC_CALL
} NodeType;

typedef struct ASTNode {
    NodeType type;
    int ival;
    float fval;
    char cval;
    char *sval;
    int op;                     
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *extra;      
    struct ASTNode *body;       
} ASTNode;

/* AST Node Creation Helper Functions */
ASTNode* make_int_node(int val);
ASTNode* make_float_node(float val);
ASTNode* make_char_node(char val);
ASTNode* make_string_node(char *str);
ASTNode* make_var_node(char *name);
ASTNode* make_binop_node(int op, ASTNode *left, ASTNode *right);
ASTNode* make_assign_node(char *name, int assign_type, ASTNode *expr);
ASTNode* make_print_node(char *str, ASTNode *expr, char *var_name);
ASTNode* make_scan_node(char *var_name, ASTNode *index_expr, ASTNode *col_expr);
ASTNode* make_if_node(ASTNode *cond, ASTNode *then_block, ASTNode *else_block);
ASTNode* make_while_node(ASTNode *cond, ASTNode *body);
ASTNode* make_for_node(ASTNode *init, ASTNode *cond, ASTNode *step, ASTNode *body);
ASTNode* make_seq_node(ASTNode *left, ASTNode *right);
ASTNode* make_power_node(ASTNode *base, ASTNode *exp);

/* Function Helpers */
ASTNode* make_function_node(char *name, ASTNode *body);
ASTNode* make_return_node(ASTNode *expr);
ASTNode* make_func_call_node(char *name);

/* Array Helpers */
ASTNode* make_array_decl_node(char *name, int size);
ASTNode* make_array_access_node(char *name, ASTNode *index_expr);
ASTNode* make_array_assign_node(char *name, ASTNode *index_expr, int assign_type, ASTNode *val_expr);
ASTNode* make_array2d_decl_node(char *name, int rows, int cols);
ASTNode* make_array2d_access_node(char *name, ASTNode *row_expr, ASTNode *col_expr);
ASTNode* make_array2d_assign_node(char *name, ASTNode *row_expr, ASTNode *col_expr, int assign_type, ASTNode *val_expr);
ASTNode* make_array_init_node(char *name, int size, ASTNode *list);
ASTNode* make_array2d_init_node(char *name, int rows, int cols, ASTNode *list);

/* AST Execution Functions */
float eval_ast_float(ASTNode *node);
void execute_ast(ASTNode *node);

/* Global storage for function definitions */
#define MAX_FUNCTIONS 100
typedef struct {
    char *name;
    ASTNode *body;
} FunctionDef;

FunctionDef functionTable[MAX_FUNCTIONS];
int functionCount = 0;

void add_function(char *name, ASTNode *body) {
    if (functionCount < MAX_FUNCTIONS) {
        functionTable[functionCount].name = strdup(name);
        functionTable[functionCount].body = body;
        functionCount++;
    }
}

ASTNode* find_function(char *name) {
    for (int i = 0; i < functionCount; i++) {
        if (strcmp(functionTable[i].name, name) == 0) {
            return functionTable[i].body;
        }
    }
    return NULL;
}

/* Global flag and variable for handling return statements inside functions */
int return_triggered = 0;
float return_value = 0.0f;



/* Line 189 of yacc.c  */
#line 183 "parser.tab.c"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     INT = 258,
     FLOAT_TYPE = 259,
     CHAR_TYPE = 260,
     STRING_TYPE = 261,
     BOOL_TYPE = 262,
     PRINT = 263,
     SCAN = 264,
     IF = 265,
     ELSE = 266,
     WHILE = 267,
     FOR = 268,
     FUNCTION = 269,
     RETURN = 270,
     BREAK = 271,
     CONTINUE = 272,
     TRUE = 273,
     FALSE = 274,
     POWER = 275,
     INTEGER_LITERAL = 276,
     FLOAT_LITERAL = 277,
     CHAR_LITERAL = 278,
     STRING_LITERAL = 279,
     IDENTIFIER = 280,
     EQ = 281,
     NEQ = 282,
     GTE = 283,
     LTE = 284,
     AND = 285,
     OR = 286,
     NOT = 287,
     INC = 288,
     DEC = 289,
     ADD_ASSIGN = 290,
     SUB_ASSIGN = 291,
     MUL_ASSIGN = 292,
     DIV_ASSIGN = 293,
     MOD_ASSIGN = 294,
     UMINUS = 295,
     LOWER_THAN_ELSE = 296
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 115 "parser.y"

    int    ival;
    float    fval;
    char    cval;
    char   *sval;
    struct ASTNode *node;



/* Line 214 of yacc.c  */
#line 270 "parser.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 282 "parser.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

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
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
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
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   356

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  58
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  22
/* YYNRULES -- Number of rules.  */
#define YYNRULES  95
/* YYNRULES -- Number of states.  */
#define YYNSTATES  228

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   296

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,    46,     2,     2,
      51,    52,    44,    42,    57,    43,     2,    45,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    50,
      40,    47,    41,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    53,     2,    54,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    55,     2,    56,     2,     2,     2,     2,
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
      35,    36,    37,    38,    39,    48,    49
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     8,     9,    12,    15,    18,    21,
      23,    25,    27,    29,    32,    35,    37,    40,    47,    54,
      57,    61,    64,    70,    80,    89,   102,   107,   110,   116,
     126,   135,   148,   153,   156,   161,   166,   169,   174,   178,
     180,   184,   188,   190,   194,   198,   202,   206,   210,   214,
     221,   228,   235,   245,   255,   265,   267,   269,   271,   273,
     275,   277,   282,   290,   297,   301,   305,   308,   312,   316,
     320,   324,   328,   330,   334,   338,   342,   346,   350,   354,
     358,   362,   365,   370,   374,   376,   378,   380,   385,   393,
     404,   408,   414,   422,   430,   436
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      59,     0,    -1,    60,    -1,    60,    61,    -1,    -1,    65,
      50,    -1,    69,    50,    -1,    72,    50,    -1,    75,    50,
      -1,    77,    -1,    78,    -1,    79,    -1,    62,    -1,    63,
      50,    -1,    64,    50,    -1,    50,    -1,     1,    50,    -1,
      14,     3,    25,    51,    52,    76,    -1,    14,     4,    25,
      51,    52,    76,    -1,    15,    70,    -1,    25,    51,    52,
      -1,     3,    25,    -1,     3,    25,    53,    21,    54,    -1,
       3,    25,    53,    21,    54,    47,    55,    66,    56,    -1,
       3,    25,    53,    21,    54,    53,    21,    54,    -1,     3,
      25,    53,    21,    54,    53,    21,    54,    47,    55,    68,
      56,    -1,     3,    25,    47,    70,    -1,     4,    25,    -1,
       4,    25,    53,    21,    54,    -1,     4,    25,    53,    21,
      54,    47,    55,    66,    56,    -1,     4,    25,    53,    21,
      54,    53,    21,    54,    -1,     4,    25,    53,    21,    54,
      53,    21,    54,    47,    55,    68,    56,    -1,     4,    25,
      47,    70,    -1,     5,    25,    -1,     5,    25,    47,    23,
      -1,     6,    25,    47,    24,    -1,     7,    25,    -1,     7,
      25,    47,    71,    -1,    66,    57,    70,    -1,    70,    -1,
      55,    66,    56,    -1,    68,    57,    67,    -1,    67,    -1,
      25,    47,    71,    -1,    25,    35,    70,    -1,    25,    36,
      70,    -1,    25,    37,    70,    -1,    25,    38,    70,    -1,
      25,    39,    70,    -1,    25,    53,    70,    54,    47,    70,
      -1,    25,    53,    70,    54,    35,    70,    -1,    25,    53,
      70,    54,    36,    70,    -1,    25,    53,    70,    54,    53,
      70,    54,    47,    70,    -1,    25,    53,    70,    54,    53,
      70,    54,    35,    70,    -1,    25,    53,    70,    54,    53,
      70,    54,    36,    70,    -1,    21,    -1,    22,    -1,    23,
      -1,    18,    -1,    19,    -1,    25,    -1,    25,    53,    70,
      54,    -1,    25,    53,    70,    54,    53,    70,    54,    -1,
      20,    51,    70,    57,    70,    52,    -1,    25,    51,    52,
      -1,    51,    71,    52,    -1,    43,    70,    -1,    70,    42,
      70,    -1,    70,    43,    70,    -1,    70,    44,    70,    -1,
      70,    45,    70,    -1,    70,    46,    70,    -1,    70,    -1,
      71,    26,    71,    -1,    71,    27,    71,    -1,    71,    41,
      71,    -1,    71,    40,    71,    -1,    71,    28,    71,    -1,
      71,    29,    71,    -1,    71,    30,    71,    -1,    71,    31,
      71,    -1,    32,    71,    -1,     8,    51,    73,    52,    -1,
      73,    57,    74,    -1,    74,    -1,    24,    -1,    71,    -1,
       9,    51,    25,    52,    -1,     9,    51,    25,    53,    70,
      54,    52,    -1,     9,    51,    25,    53,    70,    54,    53,
      70,    54,    52,    -1,    55,    60,    56,    -1,    10,    51,
      71,    52,    76,    -1,    10,    51,    71,    52,    76,    11,
      76,    -1,    10,    51,    71,    52,    76,    11,    77,    -1,
      12,    51,    71,    52,    76,    -1,    13,    51,    69,    50,
      71,    50,    69,    52,    76,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   179,   179,   190,   193,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   216,   221,   229,
     234,   243,   248,   252,   256,   260,   264,   269,   274,   278,
     282,   286,   290,   295,   300,   305,   310,   315,   324,   326,
     331,   336,   338,   347,   349,   351,   353,   355,   357,   359,
     361,   363,   365,   367,   369,   378,   379,   380,   381,   382,
     383,   384,   385,   386,   387,   388,   389,   390,   391,   392,
     393,   394,   402,   403,   404,   405,   406,   407,   408,   409,
     410,   411,   419,   424,   426,   431,   433,   438,   440,   442,
     451,   455,   457,   459,   464,   469
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "INT", "FLOAT_TYPE", "CHAR_TYPE",
  "STRING_TYPE", "BOOL_TYPE", "PRINT", "SCAN", "IF", "ELSE", "WHILE",
  "FOR", "FUNCTION", "RETURN", "BREAK", "CONTINUE", "TRUE", "FALSE",
  "POWER", "INTEGER_LITERAL", "FLOAT_LITERAL", "CHAR_LITERAL",
  "STRING_LITERAL", "IDENTIFIER", "EQ", "NEQ", "GTE", "LTE", "AND", "OR",
  "NOT", "INC", "DEC", "ADD_ASSIGN", "SUB_ASSIGN", "MUL_ASSIGN",
  "DIV_ASSIGN", "MOD_ASSIGN", "'<'", "'>'", "'+'", "'-'", "'*'", "'/'",
  "'%'", "'='", "UMINUS", "LOWER_THAN_ELSE", "';'", "'('", "')'", "'['",
  "']'", "'{'", "'}'", "','", "$accept", "program", "statements",
  "statement", "function_declaration", "return_statement", "function_call",
  "declaration", "array_literal_list", "array_literal_row",
  "array_literal_matrix", "assignment", "expression", "condition",
  "print_statement", "print_args", "print_arg", "scan_statement", "block",
  "if_statement", "while_statement", "for_statement", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
      60,    62,    43,    45,    42,    47,    37,    61,   295,   296,
      59,    40,    41,    91,    93,   123,   125,    44
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    58,    59,    60,    60,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    62,    62,    63,
      64,    65,    65,    65,    65,    65,    65,    65,    65,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    66,    66,
      67,    68,    68,    69,    69,    69,    69,    69,    69,    69,
      69,    69,    69,    69,    69,    70,    70,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    70,    70,    70,
      70,    70,    71,    71,    71,    71,    71,    71,    71,    71,
      71,    71,    72,    73,    73,    74,    74,    75,    75,    75,
      76,    77,    77,    77,    78,    79
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     2,     0,     2,     2,     2,     2,     1,
       1,     1,     1,     2,     2,     1,     2,     6,     6,     2,
       3,     2,     5,     9,     8,    12,     4,     2,     5,     9,
       8,    12,     4,     2,     4,     4,     2,     4,     3,     1,
       3,     3,     1,     3,     3,     3,     3,     3,     3,     6,
       6,     6,     9,     9,     9,     1,     1,     1,     1,     1,
       1,     4,     7,     6,     3,     3,     2,     3,     3,     3,
       3,     3,     1,     3,     3,     3,     3,     3,     3,     3,
       3,     2,     4,     3,     1,     1,     1,     4,     7,    10,
       3,     5,     7,     7,     5,     9
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       4,     0,     0,     1,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    15,     3,
      12,     0,     0,     0,     0,     0,     0,     9,    10,    11,
      16,    21,    27,    33,     0,    36,     0,     0,     0,     0,
       0,     0,     0,    58,    59,     0,    55,    56,    57,    60,
       0,     0,    19,     0,     0,     0,     0,     0,     0,     0,
       0,    13,    14,     5,     6,     7,     8,     0,     0,     0,
       0,     0,     0,     0,    85,     0,    72,    86,     0,    84,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      66,     0,     0,     0,     0,     0,     0,    44,    45,    46,
      47,    48,    43,    20,     0,    26,     0,    32,     0,    34,
      35,    37,    81,     0,     0,     0,     0,     0,     0,     0,
       0,    82,     0,    87,     0,     0,     0,     0,     0,     0,
       0,    64,     0,    65,    67,    68,    69,    70,    71,     0,
      22,    28,    73,    74,    77,    78,    79,    80,    76,    75,
      83,     0,     4,    91,    94,     0,     0,     0,     0,    61,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    17,    18,     0,     0,    50,    51,    49,     0,
       0,     0,     0,     0,    88,     0,    90,    92,    93,     0,
      63,     0,     0,     0,    39,    24,     0,    30,     0,     0,
      62,     0,     0,     0,    23,     0,     0,    29,     0,     0,
      95,    53,    54,    52,    38,     0,     0,    89,     0,    42,
       0,     0,     0,    25,     0,    31,    40,    41
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     1,     2,    19,    20,    21,    22,    23,   193,   219,
     220,    24,    76,    77,    25,    78,    79,    26,   153,    27,
      28,    29
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -177
static const yytype_int16 yypact[] =
{
    -177,     5,   106,  -177,   -19,     1,    22,    40,    47,    66,
      79,    82,    88,    90,   112,    92,   157,    87,  -177,  -177,
    -177,     2,    67,    85,    93,   115,   122,  -177,  -177,  -177,
    -177,   -43,   -17,   141,   149,   151,   130,   174,   172,   172,
     176,   178,   180,  -177,  -177,   123,  -177,  -177,  -177,   -24,
     157,   172,    57,   157,   157,   157,   157,   157,   172,   154,
     157,  -177,  -177,  -177,  -177,  -177,  -177,   157,   186,   157,
     188,   217,   219,   172,  -177,   172,    57,    28,   -45,  -177,
      52,   190,   198,   224,   191,   193,   194,   157,   196,   157,
    -177,   206,   157,   157,   157,   157,   157,    57,    57,    57,
      57,    57,    28,  -177,   168,    57,   195,    57,   203,  -177,
    -177,    28,  -177,   172,   172,   172,   172,   172,   172,   172,
     172,  -177,   130,  -177,   157,   209,   209,   172,   215,   216,
     241,  -177,   263,  -177,    83,    83,  -177,  -177,  -177,    14,
      17,    45,    53,    53,  -177,  -177,   262,   252,  -177,  -177,
    -177,   268,  -177,   258,  -177,   225,   209,   209,   157,   220,
     157,   157,   157,   157,   221,   249,   239,   251,    84,    10,
      -7,   176,  -177,  -177,   304,   157,    57,    57,    57,   281,
     157,   242,   157,   243,  -177,   157,  -177,  -177,  -177,   222,
    -177,   286,    27,   101,    57,   248,   104,   253,   299,   209,
    -177,   157,   157,   157,  -177,   157,   244,  -177,   246,   264,
    -177,    57,    57,    57,    57,   260,   260,  -177,   157,  -177,
     111,   114,   127,  -177,   260,  -177,  -177,  -177
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -177,  -177,   152,  -177,  -177,  -177,  -177,  -177,  -176,    94,
     103,   -39,   -16,   -30,  -177,  -177,   199,  -177,  -124,   150,
    -177,  -177
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -3
static const yytype_int16 yytable[] =
{
      52,    84,   154,    12,    67,     3,   196,   121,    81,    82,
      68,     4,   122,     5,     6,     7,     8,     9,    10,    11,
      12,    91,    13,    14,    15,    16,    31,    88,   102,    89,
      69,    30,   172,   173,    90,    17,    70,    97,    98,    99,
     100,   101,   222,   111,   104,   112,   187,    32,   152,   160,
     161,   105,    61,   107,   113,   114,   115,   116,   117,   118,
      18,   162,   201,   202,   164,    33,   186,   163,   119,   120,
     165,   130,    34,   132,   203,   210,   134,   135,   136,   137,
     138,   115,   116,   142,   143,   144,   145,   146,   147,   148,
     149,    35,   166,   119,   120,    41,    42,   155,   167,    92,
      93,    94,    95,    96,   123,   124,    -2,     4,   151,     5,
       6,     7,     8,     9,    10,    11,    12,    62,    13,    14,
      15,    16,    53,    54,    55,    56,    57,    94,    95,    96,
      36,    17,   189,    37,    58,    63,   184,   185,    59,    38,
      60,    39,   174,    64,   176,   177,   178,   179,    43,    44,
      45,    46,    47,    48,    74,    49,    18,   204,   205,   191,
     207,   205,    75,    40,   194,    65,   194,   223,   224,   198,
     225,   224,    66,    50,    87,    43,    44,    45,    46,    47,
      48,    51,    49,   226,   205,   211,   212,   213,    71,   214,
      43,    44,    45,    46,    47,    48,    72,    49,    73,    80,
      50,    83,   194,    85,    75,    86,   103,   106,    51,   108,
      92,    93,    94,    95,    96,    50,   113,   114,   115,   116,
     117,   118,   139,    51,   113,   114,   115,   116,   117,   118,
     119,   120,   113,   114,   115,   116,   117,   118,   119,   120,
     109,   127,   125,   110,   128,   129,   119,   120,   131,   140,
     126,   113,   114,   115,   116,   117,   118,   141,   133,    53,
      54,    55,    56,    57,   152,   119,   120,   156,   157,   170,
     181,    58,   183,   175,   199,   171,   180,    60,   113,   114,
     115,   116,   117,    92,    93,    94,    95,    96,   113,   114,
     115,   116,   119,   120,   182,   206,   195,   197,   158,   215,
     208,   216,   119,   120,   169,    92,    93,    94,    95,    96,
      92,    93,    94,    95,    96,   218,   217,   159,   227,   221,
     188,   150,   168,    92,    93,    94,    95,    96,    92,    93,
      94,    95,    96,     0,     0,   192,     0,     0,     0,     0,
     200,    92,    93,    94,    95,    96,    92,    93,    94,    95,
      96,     0,     0,   209,     0,     0,   190
};

static const yytype_int16 yycheck[] =
{
      16,    40,   126,    10,    47,     0,   182,    52,    38,    39,
      53,     1,    57,     3,     4,     5,     6,     7,     8,     9,
      10,    51,    12,    13,    14,    15,    25,    51,    58,    53,
      47,    50,   156,   157,    50,    25,    53,    53,    54,    55,
      56,    57,   218,    73,    60,    75,   170,    25,    55,    35,
      36,    67,    50,    69,    26,    27,    28,    29,    30,    31,
      50,    47,    35,    36,    47,    25,    56,    53,    40,    41,
      53,    87,    25,    89,    47,   199,    92,    93,    94,    95,
      96,    28,    29,   113,   114,   115,   116,   117,   118,   119,
     120,    25,    47,    40,    41,     3,     4,   127,    53,    42,
      43,    44,    45,    46,    52,    53,     0,     1,   124,     3,
       4,     5,     6,     7,     8,     9,    10,    50,    12,    13,
      14,    15,    35,    36,    37,    38,    39,    44,    45,    46,
      51,    25,   171,    51,    47,    50,    52,    53,    51,    51,
      53,    51,   158,    50,   160,   161,   162,   163,    18,    19,
      20,    21,    22,    23,    24,    25,    50,    56,    57,   175,
      56,    57,    32,    51,   180,    50,   182,    56,    57,   185,
      56,    57,    50,    43,    51,    18,    19,    20,    21,    22,
      23,    51,    25,    56,    57,   201,   202,   203,    47,   205,
      18,    19,    20,    21,    22,    23,    47,    25,    47,    25,
      43,    25,   218,    25,    32,    25,    52,    21,    51,    21,
      42,    43,    44,    45,    46,    43,    26,    27,    28,    29,
      30,    31,    54,    51,    26,    27,    28,    29,    30,    31,
      40,    41,    26,    27,    28,    29,    30,    31,    40,    41,
      23,    50,    52,    24,    51,    51,    40,    41,    52,    54,
      52,    26,    27,    28,    29,    30,    31,    54,    52,    35,
      36,    37,    38,    39,    55,    40,    41,    52,    52,    11,
      21,    47,    21,    53,    52,    50,    55,    53,    26,    27,
      28,    29,    30,    42,    43,    44,    45,    46,    26,    27,
      28,    29,    40,    41,    55,    47,    54,    54,    57,    55,
      47,    55,    40,    41,   152,    42,    43,    44,    45,    46,
      42,    43,    44,    45,    46,    55,    52,    54,   224,   216,
     170,   122,    54,    42,    43,    44,    45,    46,    42,    43,
      44,    45,    46,    -1,    -1,    54,    -1,    -1,    -1,    -1,
      54,    42,    43,    44,    45,    46,    42,    43,    44,    45,
      46,    -1,    -1,    54,    -1,    -1,    52
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    59,    60,     0,     1,     3,     4,     5,     6,     7,
       8,     9,    10,    12,    13,    14,    15,    25,    50,    61,
      62,    63,    64,    65,    69,    72,    75,    77,    78,    79,
      50,    25,    25,    25,    25,    25,    51,    51,    51,    51,
      51,     3,     4,    18,    19,    20,    21,    22,    23,    25,
      43,    51,    70,    35,    36,    37,    38,    39,    47,    51,
      53,    50,    50,    50,    50,    50,    50,    47,    53,    47,
      53,    47,    47,    47,    24,    32,    70,    71,    73,    74,
      25,    71,    71,    25,    69,    25,    25,    51,    51,    53,
      70,    71,    42,    43,    44,    45,    46,    70,    70,    70,
      70,    70,    71,    52,    70,    70,    21,    70,    21,    23,
      24,    71,    71,    26,    27,    28,    29,    30,    31,    40,
      41,    52,    57,    52,    53,    52,    52,    50,    51,    51,
      70,    52,    70,    52,    70,    70,    70,    70,    70,    54,
      54,    54,    71,    71,    71,    71,    71,    71,    71,    71,
      74,    70,    55,    76,    76,    71,    52,    52,    57,    54,
      35,    36,    47,    53,    47,    53,    47,    53,    54,    60,
      11,    50,    76,    76,    70,    53,    70,    70,    70,    70,
      55,    21,    55,    21,    52,    53,    56,    76,    77,    69,
      52,    70,    54,    66,    70,    54,    66,    54,    70,    52,
      54,    35,    36,    47,    56,    57,    47,    56,    47,    54,
      76,    70,    70,    70,    70,    55,    55,    52,    55,    67,
      68,    68,    66,    56,    57,    56,    56,    67
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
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



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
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
	    /* Fall through.  */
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

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{


    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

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
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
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
      if (yyn == 0 || yyn == YYTABLE_NINF)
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

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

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
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:

/* Line 1455 of yacc.c  */
#line 180 "parser.y"
    {
            execute_ast((yyvsp[(1) - (1)].node));
        ;}
    break;

  case 3:

/* Line 1455 of yacc.c  */
#line 191 "parser.y"
    { (yyval.node) = make_seq_node((yyvsp[(1) - (2)].node), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 193 "parser.y"
    { (yyval.node) = NULL; ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 197 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ;}
    break;

  case 6:

/* Line 1455 of yacc.c  */
#line 198 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 199 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 200 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 201 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 202 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 203 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 204 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 205 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 206 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (2)].node); ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 207 "parser.y"
    { (yyval.node) = NULL; ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 208 "parser.y"
    { yyerrok; (yyval.node) = NULL; ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 217 "parser.y"
    {
            add_function((yyvsp[(3) - (6)].sval), (yyvsp[(6) - (6)].node));
            (yyval.node) = NULL;
        ;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 222 "parser.y"
    {
            add_function((yyvsp[(3) - (6)].sval), (yyvsp[(6) - (6)].node));
            (yyval.node) = NULL;
        ;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 230 "parser.y"
    { (yyval.node) = make_return_node((yyvsp[(2) - (2)].node)); ;}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 235 "parser.y"
    { (yyval.node) = make_func_call_node((yyvsp[(1) - (3)].sval)); ;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 244 "parser.y"
    { 
            insert_int((yyvsp[(2) - (2)].sval), 0); 
            (yyval.node) = NULL; 
        ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 249 "parser.y"
    { 
            (yyval.node) = make_array_decl_node((yyvsp[(2) - (5)].sval), (yyvsp[(4) - (5)].ival)); 
        ;}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 253 "parser.y"
    {
            (yyval.node) = make_array_init_node((yyvsp[(2) - (9)].sval), (yyvsp[(4) - (9)].ival), (yyvsp[(8) - (9)].node));
        ;}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 257 "parser.y"
    { 
            (yyval.node) = make_array2d_decl_node((yyvsp[(2) - (8)].sval), (yyvsp[(4) - (8)].ival), (yyvsp[(7) - (8)].ival)); 
        ;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 261 "parser.y"
    {
            (yyval.node) = make_array2d_init_node((yyvsp[(2) - (12)].sval), (yyvsp[(4) - (12)].ival), (yyvsp[(7) - (12)].ival), (yyvsp[(11) - (12)].node));
        ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 265 "parser.y"
    { 
            insert_int((yyvsp[(2) - (4)].sval), 0); 
            (yyval.node) = make_assign_node((yyvsp[(2) - (4)].sval), '=', (yyvsp[(4) - (4)].node)); 
        ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 270 "parser.y"
    { 
            insert_float((yyvsp[(2) - (2)].sval), 0.0f); 
            (yyval.node) = NULL; 
        ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 275 "parser.y"
    { 
            (yyval.node) = make_array_decl_node((yyvsp[(2) - (5)].sval), (yyvsp[(4) - (5)].ival)); 
        ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 279 "parser.y"
    {
            (yyval.node) = make_array_init_node((yyvsp[(2) - (9)].sval), (yyvsp[(4) - (9)].ival), (yyvsp[(8) - (9)].node));
        ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 283 "parser.y"
    { 
            (yyval.node) = make_array2d_decl_node((yyvsp[(2) - (8)].sval), (yyvsp[(4) - (8)].ival), (yyvsp[(7) - (8)].ival)); 
        ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 287 "parser.y"
    {
            (yyval.node) = make_array2d_init_node((yyvsp[(2) - (12)].sval), (yyvsp[(4) - (12)].ival), (yyvsp[(7) - (12)].ival), (yyvsp[(11) - (12)].node));
        ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 291 "parser.y"
    { 
            insert_float((yyvsp[(2) - (4)].sval), 0.0f); 
            (yyval.node) = make_assign_node((yyvsp[(2) - (4)].sval), '=', (yyvsp[(4) - (4)].node)); 
        ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 296 "parser.y"
    { 
            insert_char((yyvsp[(2) - (2)].sval), '\0'); 
            (yyval.node) = NULL; 
        ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 301 "parser.y"
    { 
            insert_char((yyvsp[(2) - (4)].sval), (yyvsp[(4) - (4)].cval)); 
            (yyval.node) = NULL; 
        ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 306 "parser.y"
    { 
            insert_string((yyvsp[(2) - (4)].sval), (yyvsp[(4) - (4)].sval)); 
            (yyval.node) = NULL; 
        ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 311 "parser.y"
    {
            insert_bool((yyvsp[(2) - (2)].sval), 0);
            (yyval.node) = NULL;
        ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 316 "parser.y"
    { 
            insert_bool((yyvsp[(2) - (4)].sval), 0); 
            (yyval.node) = make_assign_node((yyvsp[(2) - (4)].sval), '=', (yyvsp[(4) - (4)].node)); 
        ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 325 "parser.y"
    { (yyval.node) = make_seq_node((yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 327 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 332 "parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 337 "parser.y"
    { (yyval.node) = make_seq_node((yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 339 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 348 "parser.y"
    { (yyval.node) = make_assign_node((yyvsp[(1) - (3)].sval), '=', (yyvsp[(3) - (3)].node)); ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 350 "parser.y"
    { (yyval.node) = make_assign_node((yyvsp[(1) - (3)].sval), ADD_ASSIGN, (yyvsp[(3) - (3)].node)); ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 352 "parser.y"
    { (yyval.node) = make_assign_node((yyvsp[(1) - (3)].sval), SUB_ASSIGN, (yyvsp[(3) - (3)].node)); ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 354 "parser.y"
    { (yyval.node) = make_assign_node((yyvsp[(1) - (3)].sval), MUL_ASSIGN, (yyvsp[(3) - (3)].node)); ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 356 "parser.y"
    { (yyval.node) = make_assign_node((yyvsp[(1) - (3)].sval), DIV_ASSIGN, (yyvsp[(3) - (3)].node)); ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 358 "parser.y"
    { (yyval.node) = make_assign_node((yyvsp[(1) - (3)].sval), MOD_ASSIGN, (yyvsp[(3) - (3)].node)); ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 360 "parser.y"
    { (yyval.node) = make_array_assign_node((yyvsp[(1) - (6)].sval), (yyvsp[(3) - (6)].node), '=', (yyvsp[(6) - (6)].node)); ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 362 "parser.y"
    { (yyval.node) = make_array_assign_node((yyvsp[(1) - (6)].sval), (yyvsp[(3) - (6)].node), ADD_ASSIGN, (yyvsp[(6) - (6)].node)); ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 364 "parser.y"
    { (yyval.node) = make_array_assign_node((yyvsp[(1) - (6)].sval), (yyvsp[(3) - (6)].node), SUB_ASSIGN, (yyvsp[(6) - (6)].node)); ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 366 "parser.y"
    { (yyval.node) = make_array2d_assign_node((yyvsp[(1) - (9)].sval), (yyvsp[(3) - (9)].node), (yyvsp[(6) - (9)].node), '=', (yyvsp[(9) - (9)].node)); ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 368 "parser.y"
    { (yyval.node) = make_array2d_assign_node((yyvsp[(1) - (9)].sval), (yyvsp[(3) - (9)].node), (yyvsp[(6) - (9)].node), ADD_ASSIGN, (yyvsp[(9) - (9)].node)); ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 370 "parser.y"
    { (yyval.node) = make_array2d_assign_node((yyvsp[(1) - (9)].sval), (yyvsp[(3) - (9)].node), (yyvsp[(6) - (9)].node), SUB_ASSIGN, (yyvsp[(9) - (9)].node)); ;}
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 378 "parser.y"
    { (yyval.node) = make_int_node((yyvsp[(1) - (1)].ival)); ;}
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 379 "parser.y"
    { (yyval.node) = make_float_node((yyvsp[(1) - (1)].fval)); ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 380 "parser.y"
    { (yyval.node) = make_char_node((yyvsp[(1) - (1)].cval)); ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 381 "parser.y"
    { (yyval.node) = make_int_node(1); ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 382 "parser.y"
    { (yyval.node) = make_int_node(0); ;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 383 "parser.y"
    { (yyval.node) = make_var_node((yyvsp[(1) - (1)].sval)); ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 384 "parser.y"
    { (yyval.node) = make_array_access_node((yyvsp[(1) - (4)].sval), (yyvsp[(3) - (4)].node)); ;}
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 385 "parser.y"
    { (yyval.node) = make_array2d_access_node((yyvsp[(1) - (7)].sval), (yyvsp[(3) - (7)].node), (yyvsp[(6) - (7)].node)); ;}
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 386 "parser.y"
    { (yyval.node) = make_power_node((yyvsp[(3) - (6)].node), (yyvsp[(5) - (6)].node)); ;}
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 387 "parser.y"
    { (yyval.node) = make_func_call_node((yyvsp[(1) - (3)].sval)); ;}
    break;

  case 65:

/* Line 1455 of yacc.c  */
#line 388 "parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 389 "parser.y"
    { (yyval.node) = make_binop_node('-', make_int_node(0), (yyvsp[(2) - (2)].node)); ;}
    break;

  case 67:

/* Line 1455 of yacc.c  */
#line 390 "parser.y"
    { (yyval.node) = make_binop_node('+', (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 68:

/* Line 1455 of yacc.c  */
#line 391 "parser.y"
    { (yyval.node) = make_binop_node('-', (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 69:

/* Line 1455 of yacc.c  */
#line 392 "parser.y"
    { (yyval.node) = make_binop_node('*', (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 70:

/* Line 1455 of yacc.c  */
#line 393 "parser.y"
    { (yyval.node) = make_binop_node('/', (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 71:

/* Line 1455 of yacc.c  */
#line 394 "parser.y"
    { (yyval.node) = make_binop_node('%', (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 72:

/* Line 1455 of yacc.c  */
#line 402 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 73:

/* Line 1455 of yacc.c  */
#line 403 "parser.y"
    { (yyval.node) = make_binop_node(EQ, (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 74:

/* Line 1455 of yacc.c  */
#line 404 "parser.y"
    { (yyval.node) = make_binop_node(NEQ, (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 75:

/* Line 1455 of yacc.c  */
#line 405 "parser.y"
    { (yyval.node) = make_binop_node('>', (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 76:

/* Line 1455 of yacc.c  */
#line 406 "parser.y"
    { (yyval.node) = make_binop_node('<', (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 77:

/* Line 1455 of yacc.c  */
#line 407 "parser.y"
    { (yyval.node) = make_binop_node(GTE, (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 78:

/* Line 1455 of yacc.c  */
#line 408 "parser.y"
    { (yyval.node) = make_binop_node(LTE, (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 79:

/* Line 1455 of yacc.c  */
#line 409 "parser.y"
    { (yyval.node) = make_binop_node(AND, (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 80:

/* Line 1455 of yacc.c  */
#line 410 "parser.y"
    { (yyval.node) = make_binop_node(OR, (yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 81:

/* Line 1455 of yacc.c  */
#line 411 "parser.y"
    { (yyval.node) = make_binop_node(NOT, (yyvsp[(2) - (2)].node), NULL); ;}
    break;

  case 82:

/* Line 1455 of yacc.c  */
#line 420 "parser.y"
    { (yyval.node) = make_print_node(NULL, (yyvsp[(3) - (4)].node), NULL); ;}
    break;

  case 83:

/* Line 1455 of yacc.c  */
#line 425 "parser.y"
    { (yyval.node) = make_seq_node((yyvsp[(1) - (3)].node), (yyvsp[(3) - (3)].node)); ;}
    break;

  case 84:

/* Line 1455 of yacc.c  */
#line 427 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 85:

/* Line 1455 of yacc.c  */
#line 432 "parser.y"
    { (yyval.node) = make_string_node((yyvsp[(1) - (1)].sval)); ;}
    break;

  case 86:

/* Line 1455 of yacc.c  */
#line 434 "parser.y"
    { (yyval.node) = (yyvsp[(1) - (1)].node); ;}
    break;

  case 87:

/* Line 1455 of yacc.c  */
#line 439 "parser.y"
    { (yyval.node) = make_scan_node((yyvsp[(3) - (4)].sval), NULL, NULL); ;}
    break;

  case 88:

/* Line 1455 of yacc.c  */
#line 441 "parser.y"
    { (yyval.node) = make_scan_node((yyvsp[(3) - (7)].sval), (yyvsp[(5) - (7)].node), NULL); ;}
    break;

  case 89:

/* Line 1455 of yacc.c  */
#line 443 "parser.y"
    { (yyval.node) = make_scan_node((yyvsp[(3) - (10)].sval), (yyvsp[(5) - (10)].node), (yyvsp[(8) - (10)].node)); ;}
    break;

  case 90:

/* Line 1455 of yacc.c  */
#line 451 "parser.y"
    { (yyval.node) = (yyvsp[(2) - (3)].node); ;}
    break;

  case 91:

/* Line 1455 of yacc.c  */
#line 456 "parser.y"
    { (yyval.node) = make_if_node((yyvsp[(3) - (5)].node), (yyvsp[(5) - (5)].node), NULL); ;}
    break;

  case 92:

/* Line 1455 of yacc.c  */
#line 458 "parser.y"
    { (yyval.node) = make_if_node((yyvsp[(3) - (7)].node), (yyvsp[(5) - (7)].node), (yyvsp[(7) - (7)].node)); ;}
    break;

  case 93:

/* Line 1455 of yacc.c  */
#line 460 "parser.y"
    { (yyval.node) = make_if_node((yyvsp[(3) - (7)].node), (yyvsp[(5) - (7)].node), (yyvsp[(7) - (7)].node)); ;}
    break;

  case 94:

/* Line 1455 of yacc.c  */
#line 465 "parser.y"
    { (yyval.node) = make_while_node((yyvsp[(3) - (5)].node), (yyvsp[(5) - (5)].node)); ;}
    break;

  case 95:

/* Line 1455 of yacc.c  */
#line 470 "parser.y"
    { (yyval.node) = make_for_node((yyvsp[(3) - (9)].node), (yyvsp[(5) - (9)].node), (yyvsp[(7) - (9)].node), (yyvsp[(9) - (9)].node)); ;}
    break;



/* Line 1455 of yacc.c  */
#line 2409 "parser.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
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

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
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
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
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
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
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

#if !defined(yyoverflow) || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



/* Line 1675 of yacc.c  */
#line 473 "parser.y"


/* =====================================================
    AST HELPER IMPLEMENTATIONS
===================================================== */

ASTNode* make_int_node(int val) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_INT; n->ival = val;
    return n;
}

ASTNode* make_float_node(float val) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_FLOAT; n->fval = val;
    return n;
}

ASTNode* make_char_node(char val) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_CHAR; n->cval = val;
    return n;
}

ASTNode* make_string_node(char *str) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_STRING; n->sval = strdup(str);
    return n;
}

ASTNode* make_var_node(char *name) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_VAR; n->sval = strdup(name);
    return n;
}

ASTNode* make_binop_node(int op, ASTNode *left, ASTNode *right) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_BINOP; n->op = op; n->left = left; n->right = right;
    return n;
}

ASTNode* make_power_node(ASTNode *base, ASTNode *exp) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_POWER; n->left = base; n->right = exp;
    return n;
}

ASTNode* make_function_node(char *name, ASTNode *body) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_FUNCTION; n->sval = strdup(name); n->body = body;
    return n;
}

ASTNode* make_return_node(ASTNode *expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_RETURN; n->left = expr;
    return n;
}

ASTNode* make_func_call_node(char *name) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_FUNC_CALL; n->sval = strdup(name);
    return n;
}

ASTNode* make_assign_node(char *name, int assign_type, ASTNode *expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ASSIGN; n->sval = strdup(name); n->op = assign_type; n->left = expr;
    return n;
}

ASTNode* make_print_node(char *str, ASTNode *expr, char *var_name) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_PRINT; 
    if (str) n->sval = strdup(str);
    if (var_name) n->extra = make_var_node(var_name);
    n->left = expr;
    return n;
}

ASTNode* make_scan_node(char *var_name, ASTNode *index_expr, ASTNode *col_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_SCAN; 
    n->sval = strdup(var_name);
    n->left = index_expr;
    n->extra = col_expr;
    return n;
}

ASTNode* make_seq_node(ASTNode *left, ASTNode *right) {
    if (!left) return right;
    if (!right) return left;
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_SEQ; n->left = left; n->right = right;
    return n;
}

ASTNode* make_if_node(ASTNode *cond, ASTNode *then_block, ASTNode *else_block) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_IF; n->left = cond; n->body = then_block; n->right = else_block;
    return n;
}

ASTNode* make_while_node(ASTNode *cond, ASTNode *body) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_WHILE; n->left = cond; n->body = body;
    return n;
}

ASTNode* make_for_node(ASTNode *init, ASTNode *cond, ASTNode *step, ASTNode *body) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_FOR; n->left = init; n->right = cond; n->extra = step; n->body = body;
    return n;
}

ASTNode* make_array_decl_node(char *name, int size) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY_DECL; n->sval = strdup(name); n->ival = size;
    return n;
}

ASTNode* make_array_access_node(char *name, ASTNode *index_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY_ACCESS; n->sval = strdup(name); n->left = index_expr;
    return n;
}

ASTNode* make_array_assign_node(char *name, ASTNode *index_expr, int assign_type, ASTNode *val_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY_ASSIGN; n->sval = strdup(name); n->op = assign_type; n->left = index_expr; n->right = val_expr;
    return n;
}

ASTNode* make_array2d_decl_node(char *name, int rows, int cols) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY2D_DECL; n->sval = strdup(name); n->ival = rows; n->op = cols;
    return n;
}

ASTNode* make_array2d_access_node(char *name, ASTNode *row_expr, ASTNode *col_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY2D_ACCESS; n->sval = strdup(name); n->left = row_expr; n->extra = col_expr;
    return n;
}

ASTNode* make_array2d_assign_node(char *name, ASTNode *row_expr, ASTNode *col_expr, int assign_type, ASTNode *val_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY2D_ASSIGN; n->sval = strdup(name); n->op = assign_type; n->left = row_expr; n->extra = col_expr; n->right = val_expr;
    return n;
}

ASTNode* make_array_init_node(char *name, int size, ASTNode *list) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY_INIT; n->sval = strdup(name); n->ival = size; n->left = list;
    return n;
}

ASTNode* make_array2d_init_node(char *name, int rows, int cols, ASTNode *list) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY2D_INIT; n->sval = strdup(name); n->ival = rows; n->op = cols; n->left = list;
    return n;
}

/* Helper to fill values recursively from SEQ nodes into arrays */
void fill_array_from_seq(char *name, int *idx, ASTNode *node) {
    if (!node) return;
    if (node->type == NODE_SEQ) {
        fill_array_from_seq(name, idx, node->left);
        fill_array_from_seq(name, idx, node->right);
    } else {
        float val = eval_ast_float(node);
        update_array_element(name, (*idx)++, val);
    }
}

/* =====================================================
    AST EVALUATION & EXECUTION
===================================================== */

float eval_ast_float(ASTNode *node) {
    if (!node) return 0.0f;

    switch (node->type) {
        case NODE_INT: return (float)node->ival;
        case NODE_FLOAT: return node->fval;
        case NODE_CHAR: return (float)node->cval;
        case NODE_VAR: {
            int idx = find_symbol(node->sval);
            if (idx != -1) {
                if (symbolTable[idx].type == TYPE_INT || symbolTable[idx].type == TYPE_BOOL) {
                    return (float)get_int(node->sval);
                } else if (symbolTable[idx].type == TYPE_FLOAT) {
                    return get_float(node->sval);
                } else if (symbolTable[idx].type == TYPE_CHAR) {
                    return (float)get_char(node->sval);
                }
            }
            return 0.0f;
        }
        case NODE_POWER: {
            float base = eval_ast_float(node->left);
            float exp = eval_ast_float(node->right);
            return (float)pow(base, exp);
        }
        case NODE_FUNC_CALL: {
            ASTNode *body = find_function(node->sval);
            if (body) {
                int old_return_triggered = return_triggered;
                float old_return_value = return_value;

                return_triggered = 0;
                return_value = 0.0f;

                execute_ast(body);

                float res = return_value;
                return_triggered = old_return_triggered;
                return_value = old_return_value;
                return res;
            }
            return 0.0f;
        }
        case NODE_ARRAY_ACCESS: {
            int idx = (int)eval_ast_float(node->left);
            return get_array_element(node->sval, idx);
        }
        case NODE_ARRAY2D_ACCESS: {
            int r = (int)eval_ast_float(node->left);
            int c = (int)eval_ast_float(node->extra);
            int cols = get_array_cols(node->sval);
            if (cols <= 0) cols = 100;
            int flat_idx = (r * cols) + c;
            return get_array_element(node->sval, flat_idx);
        }
        case NODE_BINOP: {
            float l = eval_ast_float(node->left);
            float r = node->right ? eval_ast_float(node->right) : 0.0f;
            switch (node->op) {
                case '+': return l + r;
                case '-': return l - r;
                case '*': return l * r;
                case '/': 
                    if (r == 0.0f) {
                        printf("\nRuntime Error : Division by zero!\n");
                        return 0.0f;
                    }
                    return l / r; 
                case '%': 
                    if ((int)r == 0) {
                        printf("\nRuntime Error : Modulo by zero!\n");
                        return 0.0f;
                    }
                    return (float)((int)l % (int)r);
                case EQ:  return l == r;
                case NEQ: return l != r;
                case '>': return l > r;
                case '<': return l < r;
                case GTE: return l >= r;
                case LTE: return l <= r;
                case AND: return l && r;
                case OR:  return l || r;
                case NOT: return !l;
            }
        }
        default: return 0.0f;
    }
}

void print_single_arg(ASTNode *node) {
    if (!node) return;
    if (node->type == NODE_STRING) {
        printf("%s", node->sval);
    } else if (node->type == NODE_CHAR) {
        printf("%c", node->cval);
    } else if (node->type == NODE_VAR) {
        int idx = find_symbol(node->sval);
        if (idx != -1 && symbolTable[idx].type == TYPE_CHAR) {
            printf("%c", get_char(node->sval));
            return;
        }
        float val = eval_ast_float(node);
        if (val == (int)val) {
            printf("%d", (int)val);
        } else {
            printf("%.2f", val);
        }
    } else {
        float val = eval_ast_float(node);
        if (val == (int)val) {
            printf("%d", (int)val);
        } else {
            printf("%.2f", val);
        }
    }
}

void execute_print_args(ASTNode *node) {
    if (!node) return;
    if (node->type == NODE_SEQ) {
        execute_print_args(node->left);
        execute_print_args(node->right);
    } else {
        print_single_arg(node);
    }
}

void execute_ast(ASTNode *node) {
    if (!node || return_triggered) return;

    switch (node->type) {
        case NODE_SEQ:
            execute_ast(node->left);
            if (!return_triggered) {
                execute_ast(node->right);
            }
            break;

        case NODE_RETURN:
            return_value = eval_ast_float(node->left);
            return_triggered = 1;
            break;

        case NODE_FUNC_CALL:
            eval_ast_float(node);
            break;

        case NODE_ARRAY_DECL:
            insert_array(node->sval, node->ival);
            break;

        case NODE_ARRAY2D_DECL: {
            int rows = node->ival;
            int cols = node->op;
            insert_array2d(node->sval, rows, cols);
            break;
        }

        case NODE_ARRAY_INIT: {
            insert_array(node->sval, node->ival);
            int idx = 0;
            fill_array_from_seq(node->sval, &idx, node->left);
            break;
        }

        case NODE_ARRAY2D_INIT: {
            int rows = node->ival;
            int cols = node->op;
            insert_array2d(node->sval, rows, cols);
            int flat_idx = 0;
            fill_array_from_seq(node->sval, &flat_idx, node->left);
            break;
        }

        case NODE_ARRAY_ASSIGN: {
            int idx = (int)eval_ast_float(node->left);
            float val = eval_ast_float(node->right);
            if (node->op == '=') {
                update_array_element(node->sval, idx, val);
            } else if (node->op == ADD_ASSIGN) {
                float current = get_array_element(node->sval, idx);
                update_array_element(node->sval, idx, current + val);
            } else if (node->op == SUB_ASSIGN) {
                float current = get_array_element(node->sval, idx);
                update_array_element(node->sval, idx, current - val);
            }
            break;
        }

        case NODE_ARRAY2D_ASSIGN: {
            int r = (int)eval_ast_float(node->left);
            int c = (int)eval_ast_float(node->extra);
            float val = eval_ast_float(node->right);
            int cols = get_array_cols(node->sval);
            if (cols <= 0) cols = 100;
            int flat_idx = (r * cols) + c;

            if (node->op == '=') {
                update_array_element(node->sval, flat_idx, val);
            } else if (node->op == ADD_ASSIGN) {
                float current = get_array_element(node->sval, flat_idx);
                update_array_element(node->sval, flat_idx, current + val);
            } else if (node->op == SUB_ASSIGN) {
                float current = get_array_element(node->sval, flat_idx);
                update_array_element(node->sval, flat_idx, current - val);
            }
            break;
        }

        case NODE_ASSIGN: {
            float val = eval_ast_float(node->left);
            int idx = find_symbol(node->sval);
            
            if (idx != -1) {
                if (symbolTable[idx].type == TYPE_INT || symbolTable[idx].type == TYPE_BOOL) {
                    int current = get_int(node->sval);
                    int res = current;
                    if (node->op == '=') res = (int)val;
                    else if (node->op == ADD_ASSIGN) res = current + (int)val;
                    else if (node->op == SUB_ASSIGN) res = current - (int)val;
                    else if (node->op == MUL_ASSIGN) res = current * (int)val;
                    else if (node->op == DIV_ASSIGN) res = current / (int)val;
                    else if (node->op == MOD_ASSIGN) res = current % (int)val;
                    update_int(node->sval, res);
                } else if (symbolTable[idx].type == TYPE_FLOAT) {
                    float current = get_float(node->sval);
                    float res = current;
                    if (node->op == '=') res = val;
                    else if (node->op == ADD_ASSIGN) res = current + val;
                    else if (node->op == SUB_ASSIGN) res = current - val;
                    else if (node->op == MUL_ASSIGN) res = current * val;
                    else if (node->op == DIV_ASSIGN) res = current / val;
                    else if (node->op == MOD_ASSIGN) res = (float)((int)current % (int)val);
                    update_float(node->sval, res);
                } else if (symbolTable[idx].type == TYPE_CHAR) {
                    char res = (char)val;
                    if (node->op == '=') {
                        update_char(node->sval, res);
                    }
                }
            }
            break;
        }

        case NODE_PRINT: {
            if (node->left) {
                execute_print_args(node->left);
                printf("\n");
            }
            fflush(stdout);
            break;
        }

        case NODE_SCAN: {
            char buffer[100];
            fflush(stdout);
            
            if (scanf("%s", buffer) != 1) {
                printf("\nInput Error : Invalid input!\n");
                while (getchar() != '\n'); 
                break;
            }

            float val = atof(buffer);

            if (node->left && node->extra) { 
                int r = (int)eval_ast_float(node->left);
                int c = (int)eval_ast_float(node->extra);
                int cols = get_array_cols(node->sval);
                if (cols <= 0) cols = 100;
                int flat_idx = (r * cols) + c;
                update_array_element(node->sval, flat_idx, val);
            } else if (node->left) { 
                int idx = (int)eval_ast_float(node->left);
                update_array_element(node->sval, idx, val);
            } else { 
                int idx = find_symbol(node->sval);
                if (idx != -1) {
                    if (symbolTable[idx].type == TYPE_INT || symbolTable[idx].type == TYPE_BOOL) {
                        update_int(node->sval, (int)val);
                    } else if (symbolTable[idx].type == TYPE_FLOAT) {
                        update_float(node->sval, val);
                    }
                }
            }
            fflush(stdout);
            break;
        }

        case NODE_IF:
            if (eval_ast_float(node->left)) execute_ast(node->body);
            else if (node->right) execute_ast(node->right);
            break;

        case NODE_WHILE:
            while (eval_ast_float(node->left) && !return_triggered) {
                execute_ast(node->body);
            }
            break;

        case NODE_FOR:
            execute_ast(node->left); 
            while (eval_ast_float(node->right) && !return_triggered) { 
                execute_ast(node->body);  
                execute_ast(node->extra); 
            }
            break;

        default:
            break;
    }
}

void yyerror(const char *msg) {
    fprintf(stderr, "\nSyntax Error (Line %d): %s\n", yylineno, msg);
}
