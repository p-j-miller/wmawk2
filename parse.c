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
#line 27 "parse.y"

#include <stdio.h>
#include <stdbool.h>
#include "mawk.h"
#include "symtype.h"
#include "code.h"
#include "memory.h"
#include "bi_funct.h"
#include "bi_vars.h"
#include "jmp.h"
#include "field.h"
#include "files.h"
#include "printf.h"


#define  YYMAXDEPTH	200


extern void   eat_nl(void) ;
static void   resize_fblock(FBLOCK *) ;
static void   switch_code_to_main(void) ;
static void   code_array(SYMTAB *) ;
static void   code_call_id(CA_REC *, SYMTAB *) ;
static void   field_A2I(void) ;
static void   check_var(SYMTAB *) ;
static void   check_array(SYMTAB *) ;
static void   RE_as_arg(void) ;
int REempty(PTR) ;

static int scope ;
static FBLOCK *active_funct ;
      /* when scope is SCOPE_FUNCT  */

#define  code_address(x)  if( is_local(x) ) \
			     code2op(L_PUSHA, (x)->offset) ;\
                          else  code2(_PUSHA, (x)->stval.cp)

#define  CDP(x)  (code_base+(x))
/* WARNING: These CDP() calculations become invalid after calls
   that might change code_base.  Which are:  code2(), code2op(),
   code_jmp() and code_pop().
*/

/* this nonsense caters to MSDOS large model */
#define  CODE_FE_PUSHA()  code_ptr->ptr = (PTR) 0 ; code1(FE_PUSHA)


#line 119 "y.tab.c"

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

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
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
    UNEXPECTED = 258,              /* UNEXPECTED  */
    BAD_DECIMAL = 259,             /* BAD_DECIMAL  */
    NL = 260,                      /* NL  */
    SEMI_COLON = 261,              /* SEMI_COLON  */
    LBRACE = 262,                  /* LBRACE  */
    RBRACE = 263,                  /* RBRACE  */
    LBOX = 264,                    /* LBOX  */
    RBOX = 265,                    /* RBOX  */
    COMMA = 266,                   /* COMMA  */
    IO_OUT = 267,                  /* IO_OUT  */
    ASSIGN = 268,                  /* ASSIGN  */
    ADD_ASG = 269,                 /* ADD_ASG  */
    SUB_ASG = 270,                 /* SUB_ASG  */
    MUL_ASG = 271,                 /* MUL_ASG  */
    DIV_ASG = 272,                 /* DIV_ASG  */
    MOD_ASG = 273,                 /* MOD_ASG  */
    POW_ASG = 274,                 /* POW_ASG  */
    QMARK = 275,                   /* QMARK  */
    COLON = 276,                   /* COLON  */
    OR = 277,                      /* OR  */
    AND = 278,                     /* AND  */
    MATCH = 279,                   /* MATCH  */
    EQ = 280,                      /* EQ  */
    NEQ = 281,                     /* NEQ  */
    LT = 282,                      /* LT  */
    LTE = 283,                     /* LTE  */
    GT = 284,                      /* GT  */
    GTE = 285,                     /* GTE  */
    CAT = 286,                     /* CAT  */
    GETLINE = 287,                 /* GETLINE  */
    PLUS = 288,                    /* PLUS  */
    MINUS = 289,                   /* MINUS  */
    MUL = 290,                     /* MUL  */
    DIV = 291,                     /* DIV  */
    MOD = 292,                     /* MOD  */
    NOT = 293,                     /* NOT  */
    UMINUS = 294,                  /* UMINUS  */
    IO_IN = 295,                   /* IO_IN  */
    PIPE = 296,                    /* PIPE  */
    POW = 297,                     /* POW  */
    INC_or_DEC = 298,              /* INC_or_DEC  */
    DOLLAR = 299,                  /* DOLLAR  */
    LPAREN = 300,                  /* LPAREN  */
    RPAREN = 301,                  /* RPAREN  */
    DOUBLE = 302,                  /* DOUBLE  */
    STRING_ = 303,                 /* STRING_  */
    RE = 304,                      /* RE  */
    ID = 305,                      /* ID  */
    D_ID = 306,                    /* D_ID  */
    FUNCT_ID = 307,                /* FUNCT_ID  */
    BUILTIN = 308,                 /* BUILTIN  */
    LENGTH = 309,                  /* LENGTH  */
    FIELD = 310,                   /* FIELD  */
    PRINT = 311,                   /* PRINT  */
    PRINTF = 312,                  /* PRINTF  */
    SPLIT = 313,                   /* SPLIT  */
    MATCH_FUNC = 314,              /* MATCH_FUNC  */
    SUB = 315,                     /* SUB  */
    GSUB = 316,                    /* GSUB  */
    SPRINTF = 317,                 /* SPRINTF  */
    ASORT_FUNC = 318,              /* ASORT_FUNC  */
    ISORT_FUNC = 319,              /* ISORT_FUNC  */
    DO = 320,                      /* DO  */
    WHILE = 321,                   /* WHILE  */
    FOR = 322,                     /* FOR  */
    BREAK = 323,                   /* BREAK  */
    CONTINUE = 324,                /* CONTINUE  */
    IF = 325,                      /* IF  */
    ELSE = 326,                    /* ELSE  */
    IN = 327,                      /* IN  */
    DELETE = 328,                  /* DELETE  */
    BEGIN = 329,                   /* BEGIN  */
    END = 330,                     /* END  */
    EXIT = 331,                    /* EXIT  */
    NEXT = 332,                    /* NEXT  */
    NEXTFILE = 333,                /* NEXTFILE  */
    RETURN = 334,                  /* RETURN  */
    FUNCTION = 335                 /* FUNCTION  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define UNEXPECTED 258
#define BAD_DECIMAL 259
#define NL 260
#define SEMI_COLON 261
#define LBRACE 262
#define RBRACE 263
#define LBOX 264
#define RBOX 265
#define COMMA 266
#define IO_OUT 267
#define ASSIGN 268
#define ADD_ASG 269
#define SUB_ASG 270
#define MUL_ASG 271
#define DIV_ASG 272
#define MOD_ASG 273
#define POW_ASG 274
#define QMARK 275
#define COLON 276
#define OR 277
#define AND 278
#define MATCH 279
#define EQ 280
#define NEQ 281
#define LT 282
#define LTE 283
#define GT 284
#define GTE 285
#define CAT 286
#define GETLINE 287
#define PLUS 288
#define MINUS 289
#define MUL 290
#define DIV 291
#define MOD 292
#define NOT 293
#define UMINUS 294
#define IO_IN 295
#define PIPE 296
#define POW 297
#define INC_or_DEC 298
#define DOLLAR 299
#define LPAREN 300
#define RPAREN 301
#define DOUBLE 302
#define STRING_ 303
#define RE 304
#define ID 305
#define D_ID 306
#define FUNCT_ID 307
#define BUILTIN 308
#define LENGTH 309
#define FIELD 310
#define PRINT 311
#define PRINTF 312
#define SPLIT 313
#define MATCH_FUNC 314
#define SUB 315
#define GSUB 316
#define SPRINTF 317
#define ASORT_FUNC 318
#define ISORT_FUNC 319
#define DO 320
#define WHILE 321
#define FOR 322
#define BREAK 323
#define CONTINUE 324
#define IF 325
#define ELSE 326
#define IN 327
#define DELETE 328
#define BEGIN 329
#define END 330
#define EXIT 331
#define NEXT 332
#define NEXTFILE 333
#define RETURN 334
#define FUNCTION 335

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 75 "parse.y"

CELL *cp ;
SYMTAB *stp ;
int  start ; /* code starting address as offset from code_base */
PF_CP  fp ;  /* ptr to a (print/printf) or (sub/gsub) function */
BI_REC *bip ; /* ptr to info about a builtin */
FBLOCK  *fbp  ; /* ptr to a function block */
ARG2_REC *arg2p ;
CA_REC   *ca_p  ;
int   ival ;
PTR   ptr ;

#line 345 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_UNEXPECTED = 3,                 /* UNEXPECTED  */
  YYSYMBOL_BAD_DECIMAL = 4,                /* BAD_DECIMAL  */
  YYSYMBOL_NL = 5,                         /* NL  */
  YYSYMBOL_SEMI_COLON = 6,                 /* SEMI_COLON  */
  YYSYMBOL_LBRACE = 7,                     /* LBRACE  */
  YYSYMBOL_RBRACE = 8,                     /* RBRACE  */
  YYSYMBOL_LBOX = 9,                       /* LBOX  */
  YYSYMBOL_RBOX = 10,                      /* RBOX  */
  YYSYMBOL_COMMA = 11,                     /* COMMA  */
  YYSYMBOL_IO_OUT = 12,                    /* IO_OUT  */
  YYSYMBOL_ASSIGN = 13,                    /* ASSIGN  */
  YYSYMBOL_ADD_ASG = 14,                   /* ADD_ASG  */
  YYSYMBOL_SUB_ASG = 15,                   /* SUB_ASG  */
  YYSYMBOL_MUL_ASG = 16,                   /* MUL_ASG  */
  YYSYMBOL_DIV_ASG = 17,                   /* DIV_ASG  */
  YYSYMBOL_MOD_ASG = 18,                   /* MOD_ASG  */
  YYSYMBOL_POW_ASG = 19,                   /* POW_ASG  */
  YYSYMBOL_QMARK = 20,                     /* QMARK  */
  YYSYMBOL_COLON = 21,                     /* COLON  */
  YYSYMBOL_OR = 22,                        /* OR  */
  YYSYMBOL_AND = 23,                       /* AND  */
  YYSYMBOL_MATCH = 24,                     /* MATCH  */
  YYSYMBOL_EQ = 25,                        /* EQ  */
  YYSYMBOL_NEQ = 26,                       /* NEQ  */
  YYSYMBOL_LT = 27,                        /* LT  */
  YYSYMBOL_LTE = 28,                       /* LTE  */
  YYSYMBOL_GT = 29,                        /* GT  */
  YYSYMBOL_GTE = 30,                       /* GTE  */
  YYSYMBOL_CAT = 31,                       /* CAT  */
  YYSYMBOL_GETLINE = 32,                   /* GETLINE  */
  YYSYMBOL_PLUS = 33,                      /* PLUS  */
  YYSYMBOL_MINUS = 34,                     /* MINUS  */
  YYSYMBOL_MUL = 35,                       /* MUL  */
  YYSYMBOL_DIV = 36,                       /* DIV  */
  YYSYMBOL_MOD = 37,                       /* MOD  */
  YYSYMBOL_NOT = 38,                       /* NOT  */
  YYSYMBOL_UMINUS = 39,                    /* UMINUS  */
  YYSYMBOL_IO_IN = 40,                     /* IO_IN  */
  YYSYMBOL_PIPE = 41,                      /* PIPE  */
  YYSYMBOL_POW = 42,                       /* POW  */
  YYSYMBOL_INC_or_DEC = 43,                /* INC_or_DEC  */
  YYSYMBOL_DOLLAR = 44,                    /* DOLLAR  */
  YYSYMBOL_LPAREN = 45,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 46,                    /* RPAREN  */
  YYSYMBOL_DOUBLE = 47,                    /* DOUBLE  */
  YYSYMBOL_STRING_ = 48,                   /* STRING_  */
  YYSYMBOL_RE = 49,                        /* RE  */
  YYSYMBOL_ID = 50,                        /* ID  */
  YYSYMBOL_D_ID = 51,                      /* D_ID  */
  YYSYMBOL_FUNCT_ID = 52,                  /* FUNCT_ID  */
  YYSYMBOL_BUILTIN = 53,                   /* BUILTIN  */
  YYSYMBOL_LENGTH = 54,                    /* LENGTH  */
  YYSYMBOL_FIELD = 55,                     /* FIELD  */
  YYSYMBOL_PRINT = 56,                     /* PRINT  */
  YYSYMBOL_PRINTF = 57,                    /* PRINTF  */
  YYSYMBOL_SPLIT = 58,                     /* SPLIT  */
  YYSYMBOL_MATCH_FUNC = 59,                /* MATCH_FUNC  */
  YYSYMBOL_SUB = 60,                       /* SUB  */
  YYSYMBOL_GSUB = 61,                      /* GSUB  */
  YYSYMBOL_SPRINTF = 62,                   /* SPRINTF  */
  YYSYMBOL_ASORT_FUNC = 63,                /* ASORT_FUNC  */
  YYSYMBOL_ISORT_FUNC = 64,                /* ISORT_FUNC  */
  YYSYMBOL_DO = 65,                        /* DO  */
  YYSYMBOL_WHILE = 66,                     /* WHILE  */
  YYSYMBOL_FOR = 67,                       /* FOR  */
  YYSYMBOL_BREAK = 68,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 69,                  /* CONTINUE  */
  YYSYMBOL_IF = 70,                        /* IF  */
  YYSYMBOL_ELSE = 71,                      /* ELSE  */
  YYSYMBOL_IN = 72,                        /* IN  */
  YYSYMBOL_DELETE = 73,                    /* DELETE  */
  YYSYMBOL_BEGIN = 74,                     /* BEGIN  */
  YYSYMBOL_END = 75,                       /* END  */
  YYSYMBOL_EXIT = 76,                      /* EXIT  */
  YYSYMBOL_NEXT = 77,                      /* NEXT  */
  YYSYMBOL_NEXTFILE = 78,                  /* NEXTFILE  */
  YYSYMBOL_RETURN = 79,                    /* RETURN  */
  YYSYMBOL_FUNCTION = 80,                  /* FUNCTION  */
  YYSYMBOL_YYACCEPT = 81,                  /* $accept  */
  YYSYMBOL_program = 82,                   /* program  */
  YYSYMBOL_program_block = 83,             /* program_block  */
  YYSYMBOL_PA_block = 84,                  /* PA_block  */
  YYSYMBOL_85_1 = 85,                      /* $@1  */
  YYSYMBOL_86_2 = 86,                      /* $@2  */
  YYSYMBOL_87_3 = 87,                      /* $@3  */
  YYSYMBOL_88_4 = 88,                      /* $@4  */
  YYSYMBOL_89_5 = 89,                      /* $@5  */
  YYSYMBOL_block = 90,                     /* block  */
  YYSYMBOL_block_or_separator = 91,        /* block_or_separator  */
  YYSYMBOL_statement_list = 92,            /* statement_list  */
  YYSYMBOL_statement = 93,                 /* statement  */
  YYSYMBOL_separator = 94,                 /* separator  */
  YYSYMBOL_expr = 95,                      /* expr  */
  YYSYMBOL_96_6 = 96,                      /* $@6  */
  YYSYMBOL_97_7 = 97,                      /* $@7  */
  YYSYMBOL_98_8 = 98,                      /* $@8  */
  YYSYMBOL_99_9 = 99,                      /* $@9  */
  YYSYMBOL_cat_expr = 100,                 /* cat_expr  */
  YYSYMBOL_p_expr = 101,                   /* p_expr  */
  YYSYMBOL_lvalue = 102,                   /* lvalue  */
  YYSYMBOL_arglist = 103,                  /* arglist  */
  YYSYMBOL_args = 104,                     /* args  */
  YYSYMBOL_builtin = 105,                  /* builtin  */
  YYSYMBOL_string_comma = 106,             /* string_comma  */
  YYSYMBOL_br_fmt_string = 107,            /* br_fmt_string  */
  YYSYMBOL_mark = 108,                     /* mark  */
  YYSYMBOL_pmark = 109,                    /* pmark  */
  YYSYMBOL_printf_args = 110,              /* printf_args  */
  YYSYMBOL_pr_args = 111,                  /* pr_args  */
  YYSYMBOL_arg2 = 112,                     /* arg2  */
  YYSYMBOL_pr_direction = 113,             /* pr_direction  */
  YYSYMBOL_if_front = 114,                 /* if_front  */
  YYSYMBOL_else = 115,                     /* else  */
  YYSYMBOL_do = 116,                       /* do  */
  YYSYMBOL_while_front = 117,              /* while_front  */
  YYSYMBOL_for1 = 118,                     /* for1  */
  YYSYMBOL_for2 = 119,                     /* for2  */
  YYSYMBOL_for3 = 120,                     /* for3  */
  YYSYMBOL_array_loop_front = 121,         /* array_loop_front  */
  YYSYMBOL_field = 122,                    /* field  */
  YYSYMBOL_split_front = 123,              /* split_front  */
  YYSYMBOL_split_back = 124,               /* split_back  */
  YYSYMBOL_re_arg = 125,                   /* re_arg  */
  YYSYMBOL_return_statement = 126,         /* return_statement  */
  YYSYMBOL_getline = 127,                  /* getline  */
  YYSYMBOL_fvalue = 128,                   /* fvalue  */
  YYSYMBOL_getline_file = 129,             /* getline_file  */
  YYSYMBOL_sub_or_gsub = 130,              /* sub_or_gsub  */
  YYSYMBOL_sub_back = 131,                 /* sub_back  */
  YYSYMBOL_function_def = 132,             /* function_def  */
  YYSYMBOL_funct_start = 133,              /* funct_start  */
  YYSYMBOL_funct_head = 134,               /* funct_head  */
  YYSYMBOL_f_arglist = 135,                /* f_arglist  */
  YYSYMBOL_f_args = 136,                   /* f_args  */
  YYSYMBOL_outside_error = 137,            /* outside_error  */
  YYSYMBOL_call_args = 138,                /* call_args  */
  YYSYMBOL_ca_front = 139,                 /* ca_front  */
  YYSYMBOL_ca_back = 140                   /* ca_back  */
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
typedef yytype_int16 yy_state_t;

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
#define YYFINAL  102
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1437

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  81
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  60
/* YYNRULES -- Number of rules.  */
#define YYNRULES  190
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  387

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   335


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
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   152,   152,   153,   156,   157,   158,   161,   167,   166,
     173,   172,   179,   178,   186,   202,   185,   215,   217,   223,
     224,   230,   231,   235,   236,   238,   240,   246,   249,   252,
     256,   262,   270,   270,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,   288,   316,
     315,   323,   322,   329,   330,   329,   335,   336,   340,   342,
     344,   352,   356,   360,   361,   362,   363,   364,   365,   366,
     368,   370,   372,   375,   383,   390,   394,   401,   410,   411,
     414,   416,   421,   440,   444,   455,   469,   477,   487,   500,
     503,   518,   566,   578,   589,   603,   608,   614,   615,   619,
     623,   628,   633,   634,   643,   648,   652,   656,   664,   669,
     675,   695,   721,   745,   746,   750,   751,   768,   772,   785,
     790,   801,   814,   826,   843,   851,   862,   876,   893,   895,
     904,   918,   920,   924,   928,   929,   930,   931,   932,   933,
     934,   940,   944,   951,   953,   984,   992,  1006,  1014,  1028,
    1033,  1038,  1042,  1090,  1097,  1120,  1123,  1126,  1129,  1134,
    1141,  1147,  1152,  1157,  1164,  1166,  1166,  1168,  1172,  1180,
    1199,  1200,  1204,  1209,  1217,  1226,  1245,  1268,  1275,  1276,
    1279,  1285,  1298,  1311,  1323,  1325,  1340,  1342,  1349,  1358,
    1364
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
  "\"end of file\"", "error", "\"invalid token\"", "UNEXPECTED",
  "BAD_DECIMAL", "NL", "SEMI_COLON", "LBRACE", "RBRACE", "LBOX", "RBOX",
  "COMMA", "IO_OUT", "ASSIGN", "ADD_ASG", "SUB_ASG", "MUL_ASG", "DIV_ASG",
  "MOD_ASG", "POW_ASG", "QMARK", "COLON", "OR", "AND", "MATCH", "EQ",
  "NEQ", "LT", "LTE", "GT", "GTE", "CAT", "GETLINE", "PLUS", "MINUS",
  "MUL", "DIV", "MOD", "NOT", "UMINUS", "IO_IN", "PIPE", "POW",
  "INC_or_DEC", "DOLLAR", "LPAREN", "RPAREN", "DOUBLE", "STRING_", "RE",
  "ID", "D_ID", "FUNCT_ID", "BUILTIN", "LENGTH", "FIELD", "PRINT",
  "PRINTF", "SPLIT", "MATCH_FUNC", "SUB", "GSUB", "SPRINTF", "ASORT_FUNC",
  "ISORT_FUNC", "DO", "WHILE", "FOR", "BREAK", "CONTINUE", "IF", "ELSE",
  "IN", "DELETE", "BEGIN", "END", "EXIT", "NEXT", "NEXTFILE", "RETURN",
  "FUNCTION", "$accept", "program", "program_block", "PA_block", "$@1",
  "$@2", "$@3", "$@4", "$@5", "block", "block_or_separator",
  "statement_list", "statement", "separator", "expr", "$@6", "$@7", "$@8",
  "$@9", "cat_expr", "p_expr", "lvalue", "arglist", "args", "builtin",
  "string_comma", "br_fmt_string", "mark", "pmark", "printf_args",
  "pr_args", "arg2", "pr_direction", "if_front", "else", "do",
  "while_front", "for1", "for2", "for3", "array_loop_front", "field",
  "split_front", "split_back", "re_arg", "return_statement", "getline",
  "fvalue", "getline_file", "sub_or_gsub", "sub_back", "function_def",
  "funct_start", "funct_head", "f_arglist", "f_args", "outside_error",
  "call_args", "ca_front", "ca_back", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-235)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-122)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     358,  -235,   561,  -235,  1241,  1241,  1241,   100,  1043,  1274,
    -235,  -235,  -235,   639,  -235,  -235,   -40,  -235,   -30,   -22,
    -235,  -235,  -235,  -235,  -235,  -235,  -235,    12,   280,  -235,
    -235,  -235,   481,  1241,   241,   332,  -235,   559,     9,   245,
    1241,   -13,  -235,    58,    31,    58,    11,  -235,  -235,  -235,
    -235,  -235,    40,    42,    21,    21,    79,    28,   779,    21,
      21,   779,  -235,   482,  -235,  -235,   351,   640,   640,   640,
     813,   640,  -235,  1274,     4,    33,    47,    33,    33,   -37,
     134,  -235,  -235,   134,  -235,   700,    13,   227,  -235,   158,
     101,   106,  1076,  1274,  1274,   124,   126,   130,    58,    58,
    -235,  -235,  -235,  -235,  -235,  -235,  -235,  -235,  1274,  1274,
    1274,  1274,  1274,  1274,  1274,   133,    29,   241,  1241,  1241,
    1241,  1241,  1241,   153,  1241,  1274,  1274,  1274,  1274,  1274,
    1274,  1274,  1274,  1274,  1274,  1274,  1274,  1274,  1274,  -235,
    1274,  -235,  -235,  -235,  -235,  -235,   147,    59,  1274,  -235,
     141,  -235,  -235,  -235,  1307,  1340,  1274,   846,  -235,  -235,
    1274,    21,  -235,   351,  -235,  -235,  -235,   351,    21,  -235,
    -235,  -235,   122,   128,  -235,  -235,   419,  1109,  -235,   891,
     186,   152,   200,   202,  1274,  -235,  1274,   140,  -235,  1274,
     167,  -235,  1373,  1274,  -235,  1028,   902,   560,   778,  1142,
     164,   169,  -235,  -235,  1274,  1274,  1274,  1274,   357,  -235,
    -235,  -235,  -235,  -235,  -235,  -235,  -235,  -235,  -235,   137,
     137,    33,    33,    33,   100,   187,  1006,  1006,  1006,  1006,
    1006,  1006,  1006,  1006,  1006,  1006,  1006,  1006,  1006,  1006,
     916,  -235,  1006,   217,  -235,   184,   220,  1175,  1006,  -235,
     226,   237,  1208,   228,  1274,   237,   237,   927,  -235,   207,
     445,   955,  -235,   239,  -235,  -235,  -235,   640,   206,  -235,
    -235,   967,   640,  1274,  1274,  1274,  1006,  1006,   203,    92,
    -235,   724,   725,  -235,   208,  -235,  -235,   205,  1274,  -235,
      14,    20,  1274,    45,    61,  1006,   982,   236,    16,  -235,
    -235,  1274,  -235,   219,  -235,    69,  1274,  1274,    21,    70,
    1274,  -235,   226,   237,    21,    21,  -235,   221,  -235,  -235,
    1274,  -235,  1274,  -235,  -235,    94,   131,   148,  -235,   648,
    -235,  -235,  -235,  -235,  -235,  -235,   210,  -235,  -235,    75,
     234,  -235,   242,  -235,    29,  -235,   753,  -235,   140,  1006,
    1006,  -235,  -235,   211,    21,  -235,  -235,   240,   179,   994,
     250,  -235,  -235,  -235,  -235,  -235,   248,   251,  -235,  1274,
     100,  -235,  -235,   237,  -235,  -235,    21,    21,  -235,  -235,
    1006,   252,    21,  -235,  -235,  -235,  -235
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,   182,     0,   164,     0,     0,     0,     0,     0,     0,
      58,    59,    62,    60,    89,    89,   149,   128,     0,     0,
     170,   171,    89,    89,    89,     8,    10,     0,     0,     2,
       4,     7,    12,    34,    56,     0,    72,   133,     0,   159,
       0,     0,     5,     0,     0,     0,     0,    32,    33,    95,
      95,   108,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    23,     0,    21,    25,     0,     0,     0,     0,
       0,     0,    29,     0,    60,    70,   133,    71,    69,     0,
      77,    74,    76,   129,   131,     0,     0,   133,    73,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     176,   177,     1,     3,    14,    53,    49,    51,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    57,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    75,
       0,   143,   141,   167,   165,   166,   160,   161,     0,   174,
     178,     6,    18,    26,    78,    78,     0,     0,    27,    28,
       0,    89,   155,     0,    30,    31,   157,     0,     0,    17,
      22,    24,   105,     0,   111,   115,     0,     0,   127,     0,
       0,     0,     0,     0,     0,    61,     0,     0,   132,     0,
     186,   183,     0,    78,   150,    60,     0,     0,     0,     0,
       0,     0,     9,    11,     0,     0,     0,     0,    48,    42,
      43,    44,    45,    46,    47,   119,    19,    13,    20,    63,
      64,    65,    66,    67,   162,    68,    35,    36,    37,    38,
      39,    40,    41,   134,   135,   136,   137,   138,   139,   140,
       0,   168,   154,     0,   180,     0,   179,     0,    80,    97,
      79,   102,     0,    59,     0,   102,   102,     0,   113,    60,
       0,     0,   125,     0,   156,   158,   106,     0,     0,   116,
     117,     0,     0,     0,     0,     0,   100,   101,     0,     0,
     184,    60,     0,   185,     0,   152,   151,     0,     0,    83,
      59,     0,     0,     0,     0,    15,     0,    50,    52,   163,
     144,     0,   175,     0,    99,     0,     0,     0,     0,    59,
       0,    87,    96,   102,     0,     0,   110,     0,   114,   104,
       0,   107,     0,   118,   112,     0,     0,     0,   120,   122,
     188,   190,   187,   189,    82,   142,     0,    85,    86,     0,
       0,   145,     0,   147,     0,    54,     0,   181,    98,    81,
     103,    90,    88,     0,     0,    92,    91,     0,     0,     0,
     122,   121,   130,   123,   153,    84,     0,     0,    16,     0,
       0,   172,   169,   102,    93,   126,     0,     0,   146,   148,
      55,     0,     0,   124,   109,   173,    94
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -235,  -235,   271,  -235,  -235,  -235,  -235,  -235,  -235,    54,
     -42,  -235,   -57,   142,     0,  -235,  -235,  -235,  -235,  -235,
     114,    -6,   111,   -93,  -235,  -195,  -235,    15,   261,     5,
     161,   308,  -234,  -235,  -235,  -235,  -235,  -235,  -235,  -235,
    -235,    44,  -235,  -235,    32,  -235,  -235,  -221,  -235,  -235,
    -235,  -235,  -235,  -235,  -235,  -235,  -235,  -235,  -235,  -235
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,    28,    29,    30,    98,    99,   116,   204,   344,    62,
     217,    63,    64,    65,   248,   206,   207,   205,   369,    33,
      34,    35,   249,   250,    36,   254,   255,    89,   154,   313,
     251,   305,   308,    67,   267,    68,    69,    70,   177,   272,
      71,    37,    38,   142,   243,    72,    39,   146,    40,    41,
     372,    42,    43,    44,   245,   246,    45,   191,   192,   283
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      32,    81,    66,   299,   292,    92,   170,     8,    79,    85,
     172,   173,   174,   -89,   178,    93,    47,    48,    17,   152,
     140,   314,   315,    94,   186,   311,    47,    48,    32,    90,
      91,   306,   148,   144,    47,    48,     2,    95,    96,    97,
     108,   109,   110,   111,   112,   113,   114,    88,    76,    76,
      76,    82,    76,    87,    31,   141,   340,   310,   163,   187,
     337,   167,   100,    66,   101,     2,   338,    66,    66,    66,
     176,    66,   342,   179,   123,   124,   150,    76,   161,   354,
     186,   311,    31,   145,    76,   156,   306,   157,   115,   180,
     139,   341,   196,   197,   198,   182,   279,   149,   183,   151,
    -122,   124,   329,   306,   360,   306,   291,   343,   208,   209,
     210,   211,   212,   213,   214,   348,   352,    87,    75,    77,
      78,   365,    84,   181,   160,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   382,
     240,   361,   306,   -89,     8,    79,   190,   117,   242,   381,
      80,   193,   202,   203,   147,    17,   257,   260,   362,   306,
     261,   312,    76,    76,    76,    76,    76,   189,    76,   199,
     216,   200,   120,   121,   122,   201,   263,   271,   123,   124,
     325,   326,   327,   215,   276,   224,   277,   241,   153,   376,
     306,   244,   282,   266,   268,   273,   158,   159,   188,   339,
     162,   164,   165,   166,   295,   296,   297,   298,   171,   274,
     321,   275,   278,   280,   293,   324,   -89,   312,   144,   294,
     -77,   -77,   -77,   -77,   -77,   -77,   -77,   358,   301,   124,
     302,   303,   219,   220,   221,   222,   223,   306,   225,   311,
     132,   133,   134,   135,   136,   137,   138,    85,   320,   307,
      88,   322,    85,   328,   334,   335,   364,   373,   218,   107,
     108,   109,   110,   111,   112,   113,   114,    66,   145,   347,
     139,   357,    66,   188,   118,   119,   120,   121,   122,   317,
     102,     1,   123,   124,   366,   143,   375,     2,   242,     8,
      79,    87,   367,   363,   378,    80,    87,   379,   385,   103,
      17,   346,   368,   262,   284,   264,   349,   350,   115,   265,
     153,   155,     3,     4,     5,   353,   256,    86,     6,     0,
     336,     0,   359,     7,     8,     9,     0,    10,    11,    12,
      13,     0,    14,    15,    16,    17,     0,     0,    18,    19,
      20,    21,    22,    23,    24,   125,   126,   127,   128,   129,
     130,   131,     0,     0,    25,    26,    47,    48,     0,     1,
      27,     0,     0,     0,   144,     2,     0,     0,     0,   380,
       0,   105,     0,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   109,   110,   111,   112,   113,   114,     0,     0,
       3,     4,     5,     0,     0,     0,     6,     0,   216,     0,
       0,     7,     8,     9,     0,    10,    11,    12,    13,     0,
      14,    15,    16,    17,   145,     0,    18,    19,    20,    21,
      22,    23,    24,   115,     0,   269,     0,     0,     0,     0,
       0,     0,    25,    26,     0,     0,     0,     0,    27,   105,
       0,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     351,   318,     0,     0,     0,     0,   355,   356,     0,     0,
       0,     0,     0,     0,     0,   105,     0,   106,   107,   108,
     109,   110,   111,   112,   113,   114,     0,     0,     0,     0,
       0,     0,     0,   168,     0,     0,   218,    47,    48,     2,
     169,   115,   104,     0,     0,     0,   374,     0,     0,     0,
       0,   105,     0,   106,   107,   108,   109,   110,   111,   112,
     113,   114,     0,     0,     3,     4,     5,   115,   383,   384,
       6,     0,     0,     0,   386,     7,     8,     9,     0,    10,
      11,    12,    13,     0,    14,    15,    16,    17,    49,    50,
      18,    19,    20,    21,    22,    23,    24,    51,    52,    53,
      54,    55,    56,   115,     0,    57,     0,     0,    58,    59,
      60,    61,    46,     0,     0,     0,    47,    48,     2,     0,
       0,   287,   132,   133,   134,   135,   136,   137,   138,     0,
     105,     0,   106,   107,   108,   109,   110,   111,   112,   113,
     114,     0,     0,     3,     4,     5,     0,     0,     0,     6,
       0,     0,   139,     0,     7,     8,     9,     0,    10,    11,
      12,    13,     0,    14,    15,    16,    17,    49,    50,    18,
      19,    20,    21,    22,    23,    24,    51,    52,    53,    54,
      55,    56,   115,     0,    57,     0,     0,    58,    59,    60,
      61,   168,     0,     0,     0,    47,    48,     2,   -89,     0,
       0,     0,   -77,   -77,   -77,   -77,   -77,   -77,   -77,     0,
       0,  -121,  -121,  -121,  -121,  -121,  -121,  -121,     0,     0,
       0,     0,     3,     4,     5,     0,     0,     0,     6,     0,
       0,     0,    88,     7,     8,     9,     0,    10,    11,    12,
      13,   363,    14,    15,    16,    17,    49,    50,    18,    19,
      20,    21,    22,    23,    24,    51,    52,    53,    54,    55,
      56,   184,     0,    57,     0,     0,    58,    59,    60,    61,
     105,     0,   106,   107,   108,   109,   110,   111,   112,   113,
     114,     0,     0,   -89,     0,   330,   332,   -77,   -77,   -77,
     -77,   -77,   -77,   -77,     0,   105,   185,   106,   107,   108,
     109,   110,   111,   112,   113,   114,     0,     0,     0,     0,
       0,     0,     0,     0,   370,     0,     0,    88,     0,     0,
     331,   333,   115,   105,     0,   106,   107,   108,   109,   110,
     111,   112,   113,   114,    47,    48,     0,     0,     0,   288,
       0,     0,     0,     0,     0,     0,     0,   115,   105,   371,
     106,   107,   108,   109,   110,   111,   112,   113,   114,     0,
       0,     3,     4,     5,     0,     0,     0,     6,     0,   175,
       0,     0,     7,     8,     9,   115,    10,    11,    12,    13,
       0,    14,    15,    16,    17,     0,     0,    18,    19,    20,
      21,    22,    23,    24,     0,     3,     4,     5,     0,     0,
     115,     6,   258,     0,     0,     0,     7,     8,     9,     0,
      10,    11,    12,    13,     0,    14,    15,    16,    17,     0,
       0,    18,    19,    20,    21,    22,    23,    24,     3,     4,
       5,     0,     0,     0,     6,     0,     0,     0,     0,     7,
       8,     9,     0,    10,    11,    12,   259,     0,    14,    15,
      16,    17,     0,     0,    18,    19,    20,    21,    22,    23,
      24,   105,     0,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   105,     0,   106,   107,   108,   109,   110,   111,
     112,   113,   114,     0,     0,     0,   105,   185,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   105,   286,   106,
     107,   108,   109,   110,   111,   112,   113,   114,     0,     0,
       0,     0,   300,   115,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   316,   115,   105,     0,   106,   107,   108,
     109,   110,   111,   112,   113,   114,     0,   105,   115,   106,
     107,   108,   109,   110,   111,   112,   113,   114,     0,   115,
       0,   319,   105,   345,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   323,   105,     0,   106,   107,   108,   109,
     110,   111,   112,   113,   114,     0,   105,   115,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   -89,     0,   115,
     377,   -77,   -77,   -77,   -77,   -77,   -77,   -77,     0,     0,
       0,     0,     0,     0,   115,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   115,     0,     0,     0,
       0,    88,     0,     0,   285,     3,     4,     5,   115,     0,
       0,     6,     0,     0,     0,     0,     7,     8,    73,     0,
      10,    11,    12,    74,    83,    14,    15,    16,    17,     0,
       0,    18,    19,    20,    21,    22,    23,    24,     3,     4,
       5,     0,     0,     0,     6,     0,     0,     0,     0,     7,
       8,     9,   194,    10,    11,    12,   195,     0,    14,    15,
      16,    17,     0,     0,    18,    19,    20,    21,    22,    23,
      24,     3,     4,     5,     0,     0,     0,     6,     0,     0,
       0,     0,     7,     8,     9,   270,    10,    11,    12,    13,
       0,    14,    15,    16,    17,     0,     0,    18,    19,    20,
      21,    22,    23,    24,     3,     4,     5,     0,     0,     0,
       6,     0,     0,     0,     0,     7,     8,     9,   289,    10,
     290,    12,    13,     0,    14,    15,    16,    17,     0,     0,
      18,    19,    20,    21,    22,    23,    24,     3,     4,     5,
       0,     0,     0,     6,     0,     0,     0,     0,     7,     8,
       9,   304,    10,    11,    12,    13,     0,    14,    15,    16,
      17,     0,     0,    18,    19,    20,    21,    22,    23,    24,
       3,     4,     5,     0,     0,     0,     6,     0,     0,     0,
       0,     7,     8,     9,   304,    10,   309,    12,    13,     0,
      14,    15,    16,    17,     0,     0,    18,    19,    20,    21,
      22,    23,    24,     3,     4,     5,     0,     0,     0,     6,
       0,     0,     0,     0,     7,     8,    73,     0,    10,    11,
      12,    74,     0,    14,    15,    16,    17,     0,     0,    18,
      19,    20,    21,    22,    23,    24,     3,     4,     5,     0,
       0,     0,     6,     0,     0,     0,     0,     7,     8,     9,
       0,    10,    11,    12,    13,     0,    14,    15,    16,    17,
       0,     0,    18,    19,    20,    21,    22,    23,    24,     3,
       4,     5,     0,     0,     0,     6,     0,     0,     0,     0,
       7,     8,   247,     0,    10,    11,    12,    13,     0,    14,
      15,    16,    17,     0,     0,    18,    19,    20,    21,    22,
      23,    24,     3,     4,     5,     0,     0,     0,     6,     0,
       0,     0,     0,     7,     8,   252,     0,    10,   253,    12,
      13,     0,    14,    15,    16,    17,     0,     0,    18,    19,
      20,    21,    22,    23,    24,     3,     4,     5,     0,     0,
       0,     6,     0,     0,     0,     0,     7,     8,     9,     0,
      10,    11,    12,   281,     0,    14,    15,    16,    17,     0,
       0,    18,    19,    20,    21,    22,    23,    24
};

static const yytype_int16 yycheck[] =
{
       0,     7,     2,   224,   199,    45,    63,    44,    45,     9,
      67,    68,    69,     9,    71,    45,     5,     6,    55,     8,
      11,   255,   256,    45,    11,    11,     5,     6,    28,    14,
      15,    11,    45,    39,     5,     6,     7,    22,    23,    24,
      24,    25,    26,    27,    28,    29,    30,    43,     4,     5,
       6,     7,     8,     9,     0,    46,    11,   252,    58,    46,
      46,    61,    50,    63,    52,     7,    46,    67,    68,    69,
      70,    71,    11,    73,    41,    42,    45,    33,    50,   313,
      11,    11,    28,    39,    40,    45,    11,    45,    72,    74,
      43,    46,    92,    93,    94,    80,   189,    43,    83,    45,
      41,    42,    10,    11,    10,    11,   199,    46,   108,   109,
     110,   111,   112,   113,   114,    46,    46,    73,     4,     5,
       6,    46,     8,    79,    45,   125,   126,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   373,
     140,    10,    11,     9,    44,    45,    45,    33,   148,   370,
      50,    45,    98,    99,    40,    55,   156,   157,    10,    11,
     160,   254,   118,   119,   120,   121,   122,     9,   124,    45,
     116,    45,    35,    36,    37,    45,   161,   177,    41,    42,
     273,   274,   275,    50,   184,    32,   186,    40,    46,    10,
      11,    50,   192,    71,    66,     9,    54,    55,    46,   292,
      58,    59,    60,    61,   204,   205,   206,   207,    66,     9,
     267,     9,    72,    46,    50,   272,     9,   310,   224,    50,
      13,    14,    15,    16,    17,    18,    19,   320,    11,    42,
      46,    11,   118,   119,   120,   121,   122,    11,   124,    11,
      13,    14,    15,    16,    17,    18,    19,   247,     9,    12,
      43,    45,   252,    50,    46,    50,    46,    46,   116,    23,
      24,    25,    26,    27,    28,    29,    30,   267,   224,    50,
      43,    50,   272,    46,    33,    34,    35,    36,    37,    72,
       0,     1,    41,    42,    50,    40,    46,     7,   288,    44,
      45,   247,    50,    43,    46,    50,   252,    46,    46,    28,
      55,   301,   344,   161,   193,   163,   306,   307,    72,   167,
     168,    50,    32,    33,    34,   310,   155,     9,    38,    -1,
     288,    -1,   322,    43,    44,    45,    -1,    47,    48,    49,
      50,    -1,    52,    53,    54,    55,    -1,    -1,    58,    59,
      60,    61,    62,    63,    64,    13,    14,    15,    16,    17,
      18,    19,    -1,    -1,    74,    75,     5,     6,    -1,     1,
      80,    -1,    -1,    -1,   370,     7,    -1,    -1,    -1,   369,
      -1,    20,    -1,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    25,    26,    27,    28,    29,    30,    -1,    -1,
      32,    33,    34,    -1,    -1,    -1,    38,    -1,   344,    -1,
      -1,    43,    44,    45,    -1,    47,    48,    49,    50,    -1,
      52,    53,    54,    55,   370,    -1,    58,    59,    60,    61,
      62,    63,    64,    72,    -1,     6,    -1,    -1,    -1,    -1,
      -1,    -1,    74,    75,    -1,    -1,    -1,    -1,    80,    20,
      -1,    22,    23,    24,    25,    26,    27,    28,    29,    30,
     308,     6,    -1,    -1,    -1,    -1,   314,   315,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    20,    -1,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     1,    -1,    -1,   344,     5,     6,     7,
       8,    72,    11,    -1,    -1,    -1,   354,    -1,    -1,    -1,
      -1,    20,    -1,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    -1,    -1,    32,    33,    34,    72,   376,   377,
      38,    -1,    -1,    -1,   382,    43,    44,    45,    -1,    47,
      48,    49,    50,    -1,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    70,    72,    -1,    73,    -1,    -1,    76,    77,
      78,    79,     1,    -1,    -1,    -1,     5,     6,     7,    -1,
      -1,    11,    13,    14,    15,    16,    17,    18,    19,    -1,
      20,    -1,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    -1,    -1,    32,    33,    34,    -1,    -1,    -1,    38,
      -1,    -1,    43,    -1,    43,    44,    45,    -1,    47,    48,
      49,    50,    -1,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    72,    -1,    73,    -1,    -1,    76,    77,    78,
      79,     1,    -1,    -1,    -1,     5,     6,     7,     9,    -1,
      -1,    -1,    13,    14,    15,    16,    17,    18,    19,    -1,
      -1,    13,    14,    15,    16,    17,    18,    19,    -1,    -1,
      -1,    -1,    32,    33,    34,    -1,    -1,    -1,    38,    -1,
      -1,    -1,    43,    43,    44,    45,    -1,    47,    48,    49,
      50,    43,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      70,    11,    -1,    73,    -1,    -1,    76,    77,    78,    79,
      20,    -1,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    -1,    -1,     9,    -1,    11,    11,    13,    14,    15,
      16,    17,    18,    19,    -1,    20,    46,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    11,    -1,    -1,    43,    -1,    -1,
      46,    46,    72,    20,    -1,    22,    23,    24,    25,    26,
      27,    28,    29,    30,     5,     6,    -1,    -1,    -1,    11,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    20,    46,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    -1,
      -1,    32,    33,    34,    -1,    -1,    -1,    38,    -1,     6,
      -1,    -1,    43,    44,    45,    72,    47,    48,    49,    50,
      -1,    52,    53,    54,    55,    -1,    -1,    58,    59,    60,
      61,    62,    63,    64,    -1,    32,    33,    34,    -1,    -1,
      72,    38,     6,    -1,    -1,    -1,    43,    44,    45,    -1,
      47,    48,    49,    50,    -1,    52,    53,    54,    55,    -1,
      -1,    58,    59,    60,    61,    62,    63,    64,    32,    33,
      34,    -1,    -1,    -1,    38,    -1,    -1,    -1,    -1,    43,
      44,    45,    -1,    47,    48,    49,    50,    -1,    52,    53,
      54,    55,    -1,    -1,    58,    59,    60,    61,    62,    63,
      64,    20,    -1,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    20,    -1,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    -1,    -1,    -1,    20,    46,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    20,    46,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    -1,    -1,
      -1,    -1,    46,    72,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    46,    72,    20,    -1,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    -1,    20,    72,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    -1,    72,
      -1,    46,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    46,    20,    -1,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    -1,    20,    72,    22,    23,
      24,    25,    26,    27,    28,    29,    30,     9,    -1,    72,
      46,    13,    14,    15,    16,    17,    18,    19,    -1,    -1,
      -1,    -1,    -1,    -1,    72,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    72,    -1,    -1,    -1,
      -1,    43,    -1,    -1,    46,    32,    33,    34,    72,    -1,
      -1,    38,    -1,    -1,    -1,    -1,    43,    44,    45,    -1,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    -1,
      -1,    58,    59,    60,    61,    62,    63,    64,    32,    33,
      34,    -1,    -1,    -1,    38,    -1,    -1,    -1,    -1,    43,
      44,    45,    46,    47,    48,    49,    50,    -1,    52,    53,
      54,    55,    -1,    -1,    58,    59,    60,    61,    62,    63,
      64,    32,    33,    34,    -1,    -1,    -1,    38,    -1,    -1,
      -1,    -1,    43,    44,    45,    46,    47,    48,    49,    50,
      -1,    52,    53,    54,    55,    -1,    -1,    58,    59,    60,
      61,    62,    63,    64,    32,    33,    34,    -1,    -1,    -1,
      38,    -1,    -1,    -1,    -1,    43,    44,    45,    46,    47,
      48,    49,    50,    -1,    52,    53,    54,    55,    -1,    -1,
      58,    59,    60,    61,    62,    63,    64,    32,    33,    34,
      -1,    -1,    -1,    38,    -1,    -1,    -1,    -1,    43,    44,
      45,    46,    47,    48,    49,    50,    -1,    52,    53,    54,
      55,    -1,    -1,    58,    59,    60,    61,    62,    63,    64,
      32,    33,    34,    -1,    -1,    -1,    38,    -1,    -1,    -1,
      -1,    43,    44,    45,    46,    47,    48,    49,    50,    -1,
      52,    53,    54,    55,    -1,    -1,    58,    59,    60,    61,
      62,    63,    64,    32,    33,    34,    -1,    -1,    -1,    38,
      -1,    -1,    -1,    -1,    43,    44,    45,    -1,    47,    48,
      49,    50,    -1,    52,    53,    54,    55,    -1,    -1,    58,
      59,    60,    61,    62,    63,    64,    32,    33,    34,    -1,
      -1,    -1,    38,    -1,    -1,    -1,    -1,    43,    44,    45,
      -1,    47,    48,    49,    50,    -1,    52,    53,    54,    55,
      -1,    -1,    58,    59,    60,    61,    62,    63,    64,    32,
      33,    34,    -1,    -1,    -1,    38,    -1,    -1,    -1,    -1,
      43,    44,    45,    -1,    47,    48,    49,    50,    -1,    52,
      53,    54,    55,    -1,    -1,    58,    59,    60,    61,    62,
      63,    64,    32,    33,    34,    -1,    -1,    -1,    38,    -1,
      -1,    -1,    -1,    43,    44,    45,    -1,    47,    48,    49,
      50,    -1,    52,    53,    54,    55,    -1,    -1,    58,    59,
      60,    61,    62,    63,    64,    32,    33,    34,    -1,    -1,
      -1,    38,    -1,    -1,    -1,    -1,    43,    44,    45,    -1,
      47,    48,    49,    50,    -1,    52,    53,    54,    55,    -1,
      -1,    58,    59,    60,    61,    62,    63,    64
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     1,     7,    32,    33,    34,    38,    43,    44,    45,
      47,    48,    49,    50,    52,    53,    54,    55,    58,    59,
      60,    61,    62,    63,    64,    74,    75,    80,    82,    83,
      84,    90,    95,   100,   101,   102,   105,   122,   123,   127,
     129,   130,   132,   133,   134,   137,     1,     5,     6,    56,
      57,    65,    66,    67,    68,    69,    70,    73,    76,    77,
      78,    79,    90,    92,    93,    94,    95,   114,   116,   117,
     118,   121,   126,    45,    50,   101,   122,   101,   101,    45,
      50,   102,   122,    51,   101,    95,   112,   122,    43,   108,
     108,   108,    45,    45,    45,   108,   108,   108,    85,    86,
      50,    52,     0,    83,    11,    20,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    72,    87,   101,    33,    34,
      35,    36,    37,    41,    42,    13,    14,    15,    16,    17,
      18,    19,    13,    14,    15,    16,    17,    18,    19,    43,
      11,    46,   124,    40,   102,   122,   128,   101,    45,    90,
      45,    90,     8,    94,   109,   109,    45,    45,    94,    94,
      45,    50,    94,    95,    94,    94,    94,    95,     1,     8,
      93,    94,    93,    93,    93,     6,    95,   119,    93,    95,
     108,   122,   108,   108,    11,    46,    11,    46,    46,     9,
      45,   138,   139,    45,    46,    50,    95,    95,    95,    45,
      45,    45,    90,    90,    88,    98,    96,    97,    95,    95,
      95,    95,    95,    95,    95,    50,    90,    91,    94,   101,
     101,   101,   101,   101,    32,   101,    95,    95,    95,    95,
      95,    95,    95,    95,    95,    95,    95,    95,    95,    95,
      95,    40,    95,   125,    50,   135,   136,    45,    95,   103,
     104,   111,    45,    48,   106,   107,   111,    95,     6,    50,
      95,    95,    94,   108,    94,    94,    71,   115,    66,     6,
      46,    95,   120,     9,     9,     9,    95,    95,    72,   104,
      46,    50,    95,   140,   103,    46,    46,    11,    11,    46,
      48,   104,   106,    50,    50,    95,    95,    95,    95,   128,
      46,    11,    46,    11,    46,   112,    11,    12,   113,    48,
     106,    11,   104,   110,   113,   113,    46,    72,     6,    46,
       9,    93,    45,    46,    93,   104,   104,   104,    50,    10,
      11,    46,    11,    46,    46,    50,   125,    46,    46,   104,
      11,    46,    11,    46,    89,    21,    95,    50,    46,    95,
      95,    94,    46,   110,   113,    94,    94,    50,   104,    95,
      10,    10,    10,    43,    46,    46,    50,    50,    91,    99,
      11,    46,   131,    46,    94,    46,    10,    46,    46,    46,
      95,   128,   113,    94,    94,    46,    94
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    81,    82,    82,    83,    83,    83,    84,    85,    84,
      86,    84,    87,    84,    88,    89,    84,    90,    90,    91,
      91,    92,    92,    93,    93,    93,    93,    93,    93,    93,
      93,    93,    94,    94,    95,    95,    95,    95,    95,    95,
      95,    95,    95,    95,    95,    95,    95,    95,    95,    96,
      95,    97,    95,    98,    99,    95,   100,   100,   101,   101,
     101,   101,   101,   101,   101,   101,   101,   101,   101,   101,
     101,   101,   101,   101,   101,   101,   101,   102,   103,   103,
     104,   104,   105,   105,   105,   105,   105,   106,   107,   108,
      93,    93,    93,    93,    93,   109,   110,   111,   111,   111,
     112,   112,   113,   113,   114,    93,   115,    93,   116,    93,
     117,    93,    93,   118,   118,   119,   119,   120,   120,    95,
      95,   102,   101,   101,    93,    93,   121,    93,   122,   122,
     122,   122,   122,   101,    95,    95,    95,    95,    95,    95,
      95,   101,   123,   124,   124,   101,   101,   101,   101,   101,
     101,   101,   101,   101,   125,    93,    93,   126,   126,   101,
     101,   101,   101,   101,   127,   128,   128,   129,   129,   101,
     130,   130,   131,   131,   132,   133,   134,   134,   135,   135,
     136,   136,   137,   101,   138,   138,   139,   139,   139,   140,
     140
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     2,     1,     0,     3,
       0,     3,     0,     3,     0,     0,     6,     3,     3,     1,
       1,     1,     2,     1,     2,     1,     2,     2,     2,     1,
       2,     2,     1,     1,     1,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     0,
       4,     0,     4,     0,     0,     7,     1,     2,     1,     1,
       1,     3,     1,     3,     3,     3,     3,     3,     3,     2,
       2,     2,     1,     2,     2,     2,     2,     1,     0,     1,
       1,     3,     5,     4,     6,     5,     5,     2,     3,     0,
       5,     5,     5,     6,     8,     0,     1,     1,     3,     2,
       3,     3,     0,     2,     4,     2,     1,     4,     1,     7,
       4,     2,     4,     3,     4,     1,     2,     1,     2,     3,
       5,     5,     5,     6,     7,     3,     6,     2,     1,     2,
       6,     2,     3,     1,     3,     3,     3,     3,     3,     3,
       3,     2,     5,     1,     3,     5,     7,     5,     7,     1,
       3,     4,     4,     6,     1,     2,     3,     2,     3,     1,
       2,     2,     3,     4,     1,     1,     1,     2,     3,     6,
       1,     1,     1,     3,     2,     4,     2,     2,     0,     1,
       1,     3,     1,     3,     2,     2,     1,     3,     3,     2,
       2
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
  case 7: /* PA_block: block  */
#line 162 "parse.y"
             { /* this do nothing action removes a vacuous warning
                  from Bison */
             }
#line 1947 "y.tab.c"
    break;

  case 8: /* $@1: %empty  */
#line 167 "parse.y"
                { be_setup(scope = SCOPE_BEGIN) ; }
#line 1953 "y.tab.c"
    break;

  case 9: /* PA_block: BEGIN $@1 block  */
#line 170 "parse.y"
                { switch_code_to_main() ; }
#line 1959 "y.tab.c"
    break;

  case 10: /* $@2: %empty  */
#line 173 "parse.y"
                { be_setup(scope = SCOPE_END) ; }
#line 1965 "y.tab.c"
    break;

  case 11: /* PA_block: END $@2 block  */
#line 176 "parse.y"
                { switch_code_to_main() ; }
#line 1971 "y.tab.c"
    break;

  case 12: /* $@3: %empty  */
#line 179 "parse.y"
             { code_jmp(_JZ, (INST*)0) ; }
#line 1977 "y.tab.c"
    break;

  case 13: /* PA_block: expr $@3 block_or_separator  */
#line 182 "parse.y"
             { patch_jmp( code_ptr ) ; }
#line 1983 "y.tab.c"
    break;

  case 14: /* $@4: %empty  */
#line 186 "parse.y"
             {
	       INST *p1 = CDP((yyvsp[-1].start)) ;
             int len ;

	       code_push(p1, code_ptr - p1, scope, active_funct) ;
               code_ptr = p1 ;

               code2op(_RANGE, 1) ;
               code_ptr += 3 ;
               len = code_pop(code_ptr) ;
             code_ptr += len ;
               code1(_STOP) ;
             p1 = CDP((yyvsp[-1].start)) ;
               p1[2].op = code_ptr - (p1+1) ;
             }
#line 2003 "y.tab.c"
    break;

  case 15: /* $@5: %empty  */
#line 202 "parse.y"
             { code1(_STOP) ; }
#line 2009 "y.tab.c"
    break;

  case 16: /* PA_block: expr COMMA $@4 expr $@5 block_or_separator  */
#line 205 "parse.y"
             {
	       INST *p1 = CDP((yyvsp[-5].start)) ;

	       p1[3].op = CDP((yyvsp[0].start)) - (p1+1) ;
               p1[4].op = code_ptr - (p1+1) ;
             }
#line 2020 "y.tab.c"
    break;

  case 17: /* block: LBRACE statement_list RBRACE  */
#line 216 "parse.y"
            { (yyval.start) = (yyvsp[-1].start) ; }
#line 2026 "y.tab.c"
    break;

  case 18: /* block: LBRACE error RBRACE  */
#line 218 "parse.y"
            { (yyval.start) = code_offset ; /* does nothing won't be executed */
              print_flag = getline_flag = paren_cnt = 0 ;
              yyerrok ; }
#line 2034 "y.tab.c"
    break;

  case 20: /* block_or_separator: separator  */
#line 225 "parse.y"
                     { (yyval.start) = code_offset ;
                       code1(_PUSHINT) ; code1(0) ;
                       code2(_PRINT, bi_print) ;
                     }
#line 2043 "y.tab.c"
    break;

  case 24: /* statement: expr separator  */
#line 237 "parse.y"
             { code1(_POP) ; }
#line 2049 "y.tab.c"
    break;

  case 25: /* statement: separator  */
#line 239 "parse.y"
             { (yyval.start) = code_offset ; }
#line 2055 "y.tab.c"
    break;

  case 26: /* statement: error separator  */
#line 241 "parse.y"
              { (yyval.start) = code_offset ;
                print_flag = getline_flag = 0 ;
                paren_cnt = 0 ;
                yyerrok ;
              }
#line 2065 "y.tab.c"
    break;

  case 27: /* statement: BREAK separator  */
#line 247 "parse.y"
             { (yyval.start) = code_offset ; BC_insert('B', code_ptr+1) ;
               code2(_JMP, 0) /* don't use code_jmp ! */ ; }
#line 2072 "y.tab.c"
    break;

  case 28: /* statement: CONTINUE separator  */
#line 250 "parse.y"
             { (yyval.start) = code_offset ; BC_insert('C', code_ptr+1) ;
               code2(_JMP, 0) ; }
#line 2079 "y.tab.c"
    break;

  case 29: /* statement: return_statement  */
#line 253 "parse.y"
             { if ( scope != SCOPE_FUNCT )
                     compile_error("return outside function body") ;
             }
#line 2087 "y.tab.c"
    break;

  case 30: /* statement: NEXT separator  */
#line 257 "parse.y"
              { if ( scope != SCOPE_MAIN )
                   compile_error( "improper use of next" ) ;
                (yyval.start) = code_offset ;
                code1(_NEXT) ;
              }
#line 2097 "y.tab.c"
    break;

  case 31: /* statement: NEXTFILE separator  */
#line 263 "parse.y"
              { if ( scope != SCOPE_MAIN )
                   compile_error( "improper use of nextfile" ) ;
                (yyval.start) = code_offset ;
                code1(_NEXTFILE) ;
              }
#line 2107 "y.tab.c"
    break;

  case 35: /* expr: lvalue ASSIGN expr  */
#line 274 "parse.y"
                                 { code1(_ASSIGN) ; }
#line 2113 "y.tab.c"
    break;

  case 36: /* expr: lvalue ADD_ASG expr  */
#line 275 "parse.y"
                                 { code1(_ADD_ASG) ; }
#line 2119 "y.tab.c"
    break;

  case 37: /* expr: lvalue SUB_ASG expr  */
#line 276 "parse.y"
                                 { code1(_SUB_ASG) ; }
#line 2125 "y.tab.c"
    break;

  case 38: /* expr: lvalue MUL_ASG expr  */
#line 277 "parse.y"
                                 { code1(_MUL_ASG) ; }
#line 2131 "y.tab.c"
    break;

  case 39: /* expr: lvalue DIV_ASG expr  */
#line 278 "parse.y"
                                 { code1(_DIV_ASG) ; }
#line 2137 "y.tab.c"
    break;

  case 40: /* expr: lvalue MOD_ASG expr  */
#line 279 "parse.y"
                                 { code1(_MOD_ASG) ; }
#line 2143 "y.tab.c"
    break;

  case 41: /* expr: lvalue POW_ASG expr  */
#line 280 "parse.y"
                                 { code1(_POW_ASG) ; }
#line 2149 "y.tab.c"
    break;

  case 42: /* expr: expr EQ expr  */
#line 281 "parse.y"
                        { code1(_EQ) ; }
#line 2155 "y.tab.c"
    break;

  case 43: /* expr: expr NEQ expr  */
#line 282 "parse.y"
                        { code1(_NEQ) ; }
#line 2161 "y.tab.c"
    break;

  case 44: /* expr: expr LT expr  */
#line 283 "parse.y"
                       { code1(_LT) ; }
#line 2167 "y.tab.c"
    break;

  case 45: /* expr: expr LTE expr  */
#line 284 "parse.y"
                        { code1(_LTE) ; }
#line 2173 "y.tab.c"
    break;

  case 46: /* expr: expr GT expr  */
#line 285 "parse.y"
                       { code1(_GT) ; }
#line 2179 "y.tab.c"
    break;

  case 47: /* expr: expr GTE expr  */
#line 286 "parse.y"
                        { code1(_GTE) ; }
#line 2185 "y.tab.c"
    break;

  case 48: /* expr: expr MATCH expr  */
#line 289 "parse.y"
          {
	    INST *p3 = CDP((yyvsp[0].start)) ;

            if ( p3 == code_ptr - 2 )
            {
               if ( p3->op == _MATCH0 )  p3->op = _MATCH1 ;

               else /* check for string */
               if ( p3->op == _PUSHS )
               { CELL *cp = ZMALLOC(CELL) ;

                 cp->type = C_STRING ;
                 cp->ptr = p3[1].ptr ;
                 cast_to_RE(cp) ;
                 code_ptr -= 2 ;
                 code2(_MATCH1, cp->ptr) ;
                 ZFREE(cp) ;
               }
               else  code1(_MATCH2) ;
            }
            else code1(_MATCH2) ;

            if ( !(yyvsp[-1].ival) ) code1(_NOT) ;
          }
#line 2214 "y.tab.c"
    break;

  case 49: /* $@6: %empty  */
#line 316 "parse.y"
              { code1(_TEST) ;
                code_jmp(_LJNZ, (INST*)0) ;
              }
#line 2222 "y.tab.c"
    break;

  case 50: /* expr: expr OR $@6 expr  */
#line 320 "parse.y"
          { code1(_TEST) ; patch_jmp(code_ptr) ; }
#line 2228 "y.tab.c"
    break;

  case 51: /* $@7: %empty  */
#line 323 "parse.y"
              { code1(_TEST) ;
		code_jmp(_LJZ, (INST*)0) ;
	      }
#line 2236 "y.tab.c"
    break;

  case 52: /* expr: expr AND $@7 expr  */
#line 327 "parse.y"
              { code1(_TEST) ; patch_jmp(code_ptr) ; }
#line 2242 "y.tab.c"
    break;

  case 53: /* $@8: %empty  */
#line 329 "parse.y"
                     { code_jmp(_JZ, (INST*)0) ; }
#line 2248 "y.tab.c"
    break;

  case 54: /* $@9: %empty  */
#line 330 "parse.y"
                     { code_jmp(_JMP, (INST*)0) ; }
#line 2254 "y.tab.c"
    break;

  case 55: /* expr: expr QMARK $@8 expr COLON $@9 expr  */
#line 332 "parse.y"
         { patch_jmp(code_ptr) ; patch_jmp(CDP((yyvsp[0].start))) ; }
#line 2260 "y.tab.c"
    break;

  case 57: /* cat_expr: cat_expr p_expr  */
#line 337 "parse.y"
            { code1(_CAT) ; }
#line 2266 "y.tab.c"
    break;

  case 58: /* p_expr: DOUBLE  */
#line 341 "parse.y"
          {  (yyval.start) = code_offset ; code2(_PUSHD, (yyvsp[0].ptr)) ; }
#line 2272 "y.tab.c"
    break;

  case 59: /* p_expr: STRING_  */
#line 343 "parse.y"
          { (yyval.start) = code_offset ; code2(_PUSHS, (yyvsp[0].ptr)) ; }
#line 2278 "y.tab.c"
    break;

  case 60: /* p_expr: ID  */
#line 345 "parse.y"
          { check_var((yyvsp[0].stp)) ;
            (yyval.start) = code_offset ;
            if ( is_local((yyvsp[0].stp)) )
            { code2op(L_PUSHI, (yyvsp[0].stp)->offset) ; }
            else code2(_PUSHI, (yyvsp[0].stp)->stval.cp) ;
          }
#line 2289 "y.tab.c"
    break;

  case 61: /* p_expr: LPAREN expr RPAREN  */
#line 353 "parse.y"
          { (yyval.start) = (yyvsp[-1].start) ; }
#line 2295 "y.tab.c"
    break;

  case 62: /* p_expr: RE  */
#line 357 "parse.y"
            { (yyval.start) = code_offset ; code2(_MATCH0, (yyvsp[0].ptr)) ; }
#line 2301 "y.tab.c"
    break;

  case 63: /* p_expr: p_expr PLUS p_expr  */
#line 360 "parse.y"
                                  { code1(_ADD) ; }
#line 2307 "y.tab.c"
    break;

  case 64: /* p_expr: p_expr MINUS p_expr  */
#line 361 "parse.y"
                               { code1(_SUB) ; }
#line 2313 "y.tab.c"
    break;

  case 65: /* p_expr: p_expr MUL p_expr  */
#line 362 "parse.y"
                               { code1(_MUL) ; }
#line 2319 "y.tab.c"
    break;

  case 66: /* p_expr: p_expr DIV p_expr  */
#line 363 "parse.y"
                              { code1(_DIV) ; }
#line 2325 "y.tab.c"
    break;

  case 67: /* p_expr: p_expr MOD p_expr  */
#line 364 "parse.y"
                              { code1(_MOD) ; }
#line 2331 "y.tab.c"
    break;

  case 68: /* p_expr: p_expr POW p_expr  */
#line 365 "parse.y"
                              { code1(_POW) ; }
#line 2337 "y.tab.c"
    break;

  case 69: /* p_expr: NOT p_expr  */
#line 367 "parse.y"
                { (yyval.start) = (yyvsp[0].start) ; code1(_NOT) ; }
#line 2343 "y.tab.c"
    break;

  case 70: /* p_expr: PLUS p_expr  */
#line 369 "parse.y"
                { (yyval.start) = (yyvsp[0].start) ; code1(_UPLUS) ; }
#line 2349 "y.tab.c"
    break;

  case 71: /* p_expr: MINUS p_expr  */
#line 371 "parse.y"
                { (yyval.start) = (yyvsp[0].start) ; code1(_UMINUS) ; }
#line 2355 "y.tab.c"
    break;

  case 73: /* p_expr: ID INC_or_DEC  */
#line 376 "parse.y"
           { check_var((yyvsp[-1].stp)) ;
             (yyval.start) = code_offset ;
             code_address((yyvsp[-1].stp)) ;

             if ( (yyvsp[0].ival) == '+' )  code1(_POST_INC) ;
             else  code1(_POST_DEC) ;
           }
#line 2367 "y.tab.c"
    break;

  case 74: /* p_expr: INC_or_DEC lvalue  */
#line 384 "parse.y"
            { (yyval.start) = (yyvsp[0].start) ;
              if ( (yyvsp[-1].ival) == '+' ) code1(_PRE_INC) ;
              else  code1(_PRE_DEC) ;
            }
#line 2376 "y.tab.c"
    break;

  case 75: /* p_expr: field INC_or_DEC  */
#line 391 "parse.y"
           { if ((yyvsp[0].ival) == '+' ) code1(F_POST_INC ) ;
             else  code1(F_POST_DEC) ;
           }
#line 2384 "y.tab.c"
    break;

  case 76: /* p_expr: INC_or_DEC field  */
#line 395 "parse.y"
           { (yyval.start) = (yyvsp[0].start) ;
             if ( (yyvsp[-1].ival) == '+' ) code1(F_PRE_INC) ;
             else  code1( F_PRE_DEC) ;
           }
#line 2393 "y.tab.c"
    break;

  case 77: /* lvalue: ID  */
#line 402 "parse.y"
        { (yyval.start) = code_offset ;
          check_var((yyvsp[0].stp)) ;
          code_address((yyvsp[0].stp)) ;
        }
#line 2402 "y.tab.c"
    break;

  case 78: /* arglist: %empty  */
#line 410 "parse.y"
            { (yyval.ival) = 0 ; }
#line 2408 "y.tab.c"
    break;

  case 80: /* args: expr  */
#line 415 "parse.y"
            { (yyval.ival) = 1 ; }
#line 2414 "y.tab.c"
    break;

  case 81: /* args: args COMMA expr  */
#line 417 "parse.y"
            { (yyval.ival) = (yyvsp[-2].ival) + 1 ; }
#line 2420 "y.tab.c"
    break;

  case 82: /* builtin: BUILTIN mark LPAREN arglist RPAREN  */
#line 422 "parse.y"
        { BI_REC *p = (yyvsp[-4].bip) ;
          (yyval.start) = (yyvsp[-3].start) ;
          if ( (int)p->min_args > (yyvsp[-1].ival) || (int)p->max_args < (yyvsp[-1].ival) )
            compile_error(
            "wrong number of arguments in call to %s" ,
            p->name ) ;
          if ( p->min_args != p->max_args ) /* variable args */
              { code1(_PUSHINT) ;  code1((yyvsp[-1].ival)) ; }
          code2(_BUILTIN , p->fp) ;
        }
#line 2435 "y.tab.c"
    break;

  case 83: /* builtin: SPRINTF mark LPAREN RPAREN  */
#line 441 "parse.y"
          {   (yyval.start) = (yyvsp[-2].start) ;
	      compile_error("no argments in call to sprintf()") ;
	  }
#line 2443 "y.tab.c"
    break;

  case 84: /* builtin: SPRINTF mark LPAREN string_comma args RPAREN  */
#line 445 "parse.y"
          {   /* the usual case */
	      const Form* form = (Form*) (yyvsp[-2].ptr) ;
	      (yyval.start) = (yyvsp[-4].start) ;
	      if (form && form->num_args != (yyvsp[-1].ival)) {
   compile_error("wrong number of arguments to sprintf, needs %d, has %d",
                    form->num_args+1, (yyvsp[-1].ival)+1) ;
              }
	      code2op(_PUSHINT, (yyvsp[-1].ival) + 1) ;
	      code2(_BUILTIN, bi_sprintf) ;
	  }
#line 2458 "y.tab.c"
    break;

  case 85: /* builtin: SPRINTF mark LPAREN STRING_ RPAREN  */
#line 456 "parse.y"
          { /* PMi: need to check no %s etc present in format string - as no arguments supplied other than format string  => adds 2 more shift/reduce conflicts making 8 in total */
	       STRING* str = (STRING*) (yyvsp[-1].ptr) ;
		   const Form* form = parse_form(str) ;
		   free_STRING(str) ;	  
	      (yyval.start) = (yyvsp[-3].start) ;
	      if (form && form->num_args != 0) {
   compile_error("wrong number of arguments to sprintf, needs %d, has %d",
                    form->num_args+1, 1) ;
              }	
		  code2(PUSHFM, form) ;	  
		  code2op(_PUSHINT,  1) ;
	      code2(_BUILTIN, bi_sprintf) ;
	  }
#line 2476 "y.tab.c"
    break;

  case 86: /* builtin: SPRINTF mark LPAREN args RPAREN  */
#line 470 "parse.y"
          {/* 1st argument is not a constant string - we will do checking of format string at runtime */
	      (yyval.start) = (yyvsp[-3].start) ;
	      code2op(_PUSHINT, (yyvsp[-1].ival)) ;
	      code2(_BUILTIN, bi_sprintf1) ;
	  }
#line 2486 "y.tab.c"
    break;

  case 87: /* string_comma: STRING_ COMMA  */
#line 478 "parse.y"
               {
	           STRING* str = (STRING*) (yyvsp[-1].ptr) ;
		   const Form* form = parse_form(str) ;
		   free_STRING(str) ;
		   (yyval.ptr) = (PTR) form ;
		   code2(PUSHFM, form) ;
		}
#line 2498 "y.tab.c"
    break;

  case 88: /* br_fmt_string: LPAREN STRING_ RPAREN  */
#line 488 "parse.y"
               {
	           STRING* str = (STRING*) (yyvsp[-1].ptr) ;
		   const Form* form = parse_form(str) ;
		   free_STRING(str) ;
		   (yyval.ptr) = (PTR) form ;
		   code2(PUSHFM, form) ;
		   code2op(_PUSHINT,  1) ; /* only 1 arg in this use case */
		}
#line 2511 "y.tab.c"
    break;

  case 89: /* mark: %empty  */
#line 500 "parse.y"
         { (yyval.start) = code_offset ; }
#line 2517 "y.tab.c"
    break;

  case 90: /* statement: PRINT pmark pr_args pr_direction separator  */
#line 504 "parse.y"
            { code2(_PRINT, bi_print) ;
              print_flag = 0 ;
              (yyval.start) = (yyvsp[-3].start) ;
            }
#line 2526 "y.tab.c"
    break;

  case 91: /* statement: PRINTF pmark pr_args pr_direction separator  */
#line 519 "parse.y"
            {/* PMi - generic case  brackets optional, 1st arg can be an expression - also picks up the case printf "fmt" */ 
			void visible_string(FILE* fp, const STRING* sval, int ec); /* in da.c */
			const bool debug_print=false; /* set to true to get printfs for debugging , false removes them */
			/* if format is a constant string we can "compile" it now */
			 int nos_instr=code_offset-(yyvsp[-3].start); 
			 /* $4 is 0 if no "> file" , 1 if "> file" or ">> file" is present */ 
			 if(debug_print) printf("Printf - generic case $3=%d, code_ptr[-nos_instr=%d]=0x%x code_ptr[2-nos_instr=%d]=0x%x, _PUSHS=0x%x,  _PUSHINT=0x%x, %d instructions pr_direction=%d\n",(yyvsp[-2].ival),-nos_instr,code_ptr[-nos_instr].op,2-nos_instr,code_ptr[2-nos_instr].op,_PUSHS, _PUSHINT,code_offset-(yyvsp[-3].start),(yyvsp[-1].ival));
			 if((yyvsp[-2].ival)==1 && ( ((yyvsp[-1].ival)==0 && nos_instr==4) || ((yyvsp[-1].ival)==1 && nos_instr==8)) && code_ptr[2-nos_instr].op==_PUSHINT && code_ptr[-nos_instr].op==_PUSHS)
				{/* printf "zz" => pushs "zz", pushint 1, printf1 -> note we have not yet placed printf1 ($3=1 in this case as only 1 argument to printf)
				    printf "zz" > "file" => pushs "zz", pushint 1,pushs "file", pushint -1, printf1
				    Note that printf  "hello%s","zz" => pushfm      "hello"%s, pushs       "zz",  pushint     2, printf (in this case $3 = 2 as 2 args to printf)
				    and printf "hello" "zz" => pushs       "hello", pushs       "zz", cat, pushint     1, printf1 -> note in this case [and the one above], code_offset-$2 (the number of instructions compiling this statement so far) != 4 (its 7 for this example)
				    so we can only pickup the 1st case (just printf "zz") or 3rd (printf "zz" > "file") - luckily those are the only cases we need as all the others are already covered 
				 */
				 STRING *str= (STRING *) code_ptr[1-nos_instr].ptr ;
				 if(debug_print) 
					{printf(" - constant str found for format:");
					 visible_string(stdout, str, '"');
					 printf("\n");
					}
				 /* parse format string */
				 const Form* form = parse_form(str) ;
				 free_STRING(str) ;/* no longer needed, captured within form */
				 // change compiled code to pushfm , pushint, printf
				 code_ptr[-nos_instr].op=PUSHFM;
				 code_ptr[1-nos_instr].ptr= (PTR)form;
				 if(debug_print) printf(" format compiled: &form=%p, form->num_args=%d\n",form,form?form->num_args:0);
				 if(form && form->num_args+1 !=code_ptr[3-nos_instr].op)
					{
				 	 compile_error("wrong number of arguments to printf, needs %d, has %d",
						form->num_args+1, code_ptr[3-nos_instr].op);
					}
				  code2(_PRINT, bi_printf) ;
				  print_flag = 0 ;
				  (yyval.start) = (yyvsp[-3].start) ;					
				}
			 else
				{/* format is not a constant - will have to parse format at runtime */
				 code2(_PRINT, bi_printf1) ;
				  print_flag = 0 ;
				  (yyval.start) = (yyvsp[-3].start) ;
				  if ((yyvsp[-2].ival) == 0) 
						{
						 compile_error("no arguments in call to printf") ;
						}
				}
	    }
#line 2578 "y.tab.c"
    break;

  case 92: /* statement: PRINTF pmark br_fmt_string pr_direction separator  */
#line 567 "parse.y"
             {  /* PMi - case with just ( format ) and no other arguments */
		  const Form* form = (Form*) (yyvsp[-2].ptr) ;		 
	      if (form && form->num_args != 0) 
			{
			 compile_error("wrong number of arguments to printf, needs %d, has %d",
                    form->num_args+1, 1) ;
			}
         code2(_PRINT, bi_printf) ;		 
         print_flag = 0 ;
		 (yyval.start) = (yyvsp[-3].start) ;
	     }
#line 2594 "y.tab.c"
    break;

  case 93: /* statement: PRINTF pmark string_comma printf_args pr_direction separator  */
#line 579 "parse.y"
             {  const Form* form = (Form*) (yyvsp[-3].ptr) ;
	        if (form && form->num_args != (yyvsp[-2].ival)) 
				{
				 compile_error("wrong number of arguments to printf, needs %d, has %d",
                    form->num_args+1, (yyvsp[-2].ival)+1) ;
				}
	        code2(_PRINT, bi_printf) ;
	        print_flag = 0 ;
			(yyval.start) = (yyvsp[-4].start) ;
	     }
#line 2609 "y.tab.c"
    break;

  case 94: /* statement: PRINTF pmark LPAREN string_comma printf_args RPAREN pr_direction separator  */
#line 590 "parse.y"
             {  const Form* form = (Form*) (yyvsp[-4].ptr) ;
	        if (form && form->num_args != (yyvsp[-3].ival)) 
				{
				 compile_error("wrong number of arguments to printf, needs %d, has %d",
                    form->num_args+1, (yyvsp[-3].ival)+1) ;
				}
	        code2(_PRINT, bi_printf) ;
	        print_flag = 0 ;
			(yyval.start) = (yyvsp[-6].start) ;
	     }
#line 2624 "y.tab.c"
    break;

  case 95: /* pmark: %empty  */
#line 603 "parse.y"
           { (yyval.start) = code_offset ;
			 print_flag = 1 ;
			}
#line 2632 "y.tab.c"
    break;

  case 96: /* printf_args: args  */
#line 609 "parse.y"
           { code2op(_PUSHINT, (yyvsp[0].ival) + 1) ;
		    (yyval.ival)=(yyvsp[0].ival);
		}
#line 2640 "y.tab.c"
    break;

  case 97: /* pr_args: arglist  */
#line 614 "parse.y"
                   { code2op(_PUSHINT, (yyvsp[0].ival)) ; }
#line 2646 "y.tab.c"
    break;

  case 98: /* pr_args: LPAREN arg2 RPAREN  */
#line 616 "parse.y"
           { (yyval.ival) = (yyvsp[-1].arg2p)->cnt ; zfree((yyvsp[-1].arg2p),sizeof(ARG2_REC)) ;
             code2op(_PUSHINT, (yyval.ival)) ;
           }
#line 2654 "y.tab.c"
    break;

  case 99: /* pr_args: LPAREN RPAREN  */
#line 620 "parse.y"
           { (yyval.ival)=0 ; code2op(_PUSHINT, 0) ; }
#line 2660 "y.tab.c"
    break;

  case 100: /* arg2: expr COMMA expr  */
#line 624 "parse.y"
           { (yyval.arg2p) = (ARG2_REC*) zmalloc(sizeof(ARG2_REC)) ;
             (yyval.arg2p)->start = (yyvsp[-2].start) ;
             (yyval.arg2p)->cnt = 2 ;
           }
#line 2669 "y.tab.c"
    break;

  case 101: /* arg2: arg2 COMMA expr  */
#line 629 "parse.y"
            { (yyval.arg2p) = (yyvsp[-2].arg2p) ; (yyval.arg2p)->cnt++ ; }
#line 2675 "y.tab.c"
    break;

  case 102: /* pr_direction: %empty  */
#line 633 "parse.y"
                        {(yyval.ival)=0;}
#line 2681 "y.tab.c"
    break;

  case 103: /* pr_direction: IO_OUT expr  */
#line 635 "parse.y"
                { code2op(_PUSHINT, (yyvsp[-1].ival)) ; 
				 (yyval.ival)=1;
				}
#line 2689 "y.tab.c"
    break;

  case 104: /* if_front: IF LPAREN expr RPAREN  */
#line 644 "parse.y"
            {  (yyval.start) = (yyvsp[-1].start) ; eat_nl() ; code_jmp(_JZ, (INST*)0) ; }
#line 2695 "y.tab.c"
    break;

  case 105: /* statement: if_front statement  */
#line 649 "parse.y"
                { patch_jmp( code_ptr ) ;  }
#line 2701 "y.tab.c"
    break;

  case 106: /* else: ELSE  */
#line 652 "parse.y"
                { eat_nl() ; code_jmp(_JMP, (INST*)0) ; }
#line 2707 "y.tab.c"
    break;

  case 107: /* statement: if_front statement else statement  */
#line 657 "parse.y"
                { patch_jmp(code_ptr) ;
		  patch_jmp(CDP((yyvsp[0].start))) ;
		}
#line 2715 "y.tab.c"
    break;

  case 108: /* do: DO  */
#line 665 "parse.y"
        { eat_nl() ; BC_new() ; }
#line 2721 "y.tab.c"
    break;

  case 109: /* statement: do statement WHILE LPAREN expr RPAREN separator  */
#line 670 "parse.y"
        { (yyval.start) = (yyvsp[-5].start) ;
          code_jmp(_JNZ, CDP((yyvsp[-5].start))) ;
          BC_clear(code_ptr, CDP((yyvsp[-2].start))) ; }
#line 2729 "y.tab.c"
    break;

  case 110: /* while_front: WHILE LPAREN expr RPAREN  */
#line 676 "parse.y"
                { eat_nl() ; BC_new() ;
                  (yyval.start) = (yyvsp[-1].start) ;

                  /* check if const expression */
                  if ( code_ptr - 2 == CDP((yyvsp[-1].start)) &&
                       code_ptr[-2].op == _PUSHD &&
                       *(double*)code_ptr[-1].ptr != 0.0
                     )
                     code_ptr -= 2 ;
                  else
		  { INST *p3 = CDP((yyvsp[-1].start)) ;
		    code_push(p3, code_ptr-p3, scope, active_funct) ;
		    code_ptr = p3 ;
                    code2(_JMP, (INST*)0) ; /* code2() not code_jmp() */
		  }
                }
#line 2750 "y.tab.c"
    break;

  case 111: /* statement: while_front statement  */
#line 696 "parse.y"
                {
		  int  saved_offset ;
		  int len ;
		  INST *p1 = CDP((yyvsp[-1].start)) ;
		  INST *p2 = CDP((yyvsp[0].start)) ;

                  if ( p1 != p2 )  /* real test in loop */
		  {
		    p1[1].op = code_ptr-(p1+1) ;
		    saved_offset = code_offset ;
		    len = code_pop(code_ptr) ;
		    code_ptr += len ;
		    code_jmp(_JNZ, CDP((yyvsp[0].start))) ;
		    BC_clear(code_ptr, CDP(saved_offset)) ;
		  }
		  else /* while(1) */
		  {
		    code_jmp(_JMP, p1) ;
		    BC_clear(code_ptr, CDP((yyvsp[0].start))) ;
		  }
                }
#line 2776 "y.tab.c"
    break;

  case 112: /* statement: for1 for2 for3 statement  */
#line 722 "parse.y"
                {
		  int cont_offset = code_offset ;
                  unsigned len = code_pop(code_ptr) ;
		  INST *p2 = CDP((yyvsp[-2].start)) ;
		  INST *p4 = CDP((yyvsp[0].start)) ;

                  code_ptr += len ;

		  if ( p2 != p4 )  /* real test in for2 */
		  {
                    p4[-1].op = code_ptr - p4 + 1 ;
		    len = code_pop(code_ptr) ;
		    code_ptr += len ;
                    code_jmp(_JNZ, CDP((yyvsp[0].start))) ;
		  }
		  else /*  for(;;) */
		  code_jmp(_JMP, p4) ;

		  BC_clear(code_ptr, CDP(cont_offset)) ;

                }
#line 2802 "y.tab.c"
    break;

  case 113: /* for1: FOR LPAREN SEMI_COLON  */
#line 745 "parse.y"
                                    { (yyval.start) = code_offset ; }
#line 2808 "y.tab.c"
    break;

  case 114: /* for1: FOR LPAREN expr SEMI_COLON  */
#line 747 "parse.y"
           { (yyval.start) = (yyvsp[-1].start) ; code1(_POP) ; }
#line 2814 "y.tab.c"
    break;

  case 115: /* for2: SEMI_COLON  */
#line 750 "parse.y"
                        { (yyval.start) = code_offset ; }
#line 2820 "y.tab.c"
    break;

  case 116: /* for2: expr SEMI_COLON  */
#line 752 "parse.y"
           {
             if ( code_ptr - 2 == CDP((yyvsp[-1].start)) &&
                  code_ptr[-2].op == _PUSHD &&
                  * (double*) code_ptr[-1].ptr != 0.0
                )
                    code_ptr -= 2 ;
             else
	     {
	       INST *p1 = CDP((yyvsp[-1].start)) ;
	       code_push(p1, code_ptr-p1, scope, active_funct) ;
	       code_ptr = p1 ;
	       code2(_JMP, (INST*)0) ;
	     }
           }
#line 2839 "y.tab.c"
    break;

  case 117: /* for3: RPAREN  */
#line 769 "parse.y"
           { eat_nl() ; BC_new() ;
	     code_push((INST*)0,0, scope, active_funct) ;
	   }
#line 2847 "y.tab.c"
    break;

  case 118: /* for3: expr RPAREN  */
#line 773 "parse.y"
           { INST *p1 = CDP((yyvsp[-1].start)) ;

	     eat_nl() ; BC_new() ;
             code1(_POP) ;
             code_push(p1, code_ptr - p1, scope, active_funct) ;
             code_ptr -= code_ptr - p1 ;
           }
#line 2859 "y.tab.c"
    break;

  case 119: /* expr: expr IN ID  */
#line 786 "parse.y"
           { check_array((yyvsp[0].stp)) ;
             code_array((yyvsp[0].stp)) ;
             code1(A_TEST) ;
            }
#line 2868 "y.tab.c"
    break;

  case 120: /* expr: LPAREN arg2 RPAREN IN ID  */
#line 791 "parse.y"
           { (yyval.start) = (yyvsp[-3].arg2p)->start ;
             code2op(A_CAT, (yyvsp[-3].arg2p)->cnt) ;
             zfree((yyvsp[-3].arg2p), sizeof(ARG2_REC)) ;

             check_array((yyvsp[0].stp)) ;
             code_array((yyvsp[0].stp)) ;
             code1(A_TEST) ;
           }
#line 2881 "y.tab.c"
    break;

  case 121: /* lvalue: ID mark LBOX args RBOX  */
#line 802 "parse.y"
           {
             if ( (yyvsp[-1].ival) > 1 )
             { code2op(A_CAT, (yyvsp[-1].ival)) ; }

             check_array((yyvsp[-4].stp)) ;
             if( is_local((yyvsp[-4].stp)) )
             { code2op(LAE_PUSHA, (yyvsp[-4].stp)->offset) ; }
             else code2(AE_PUSHA, (yyvsp[-4].stp)->stval.array) ;
             (yyval.start) = (yyvsp[-3].start) ;
           }
#line 2896 "y.tab.c"
    break;

  case 122: /* p_expr: ID mark LBOX args RBOX  */
#line 815 "parse.y"
           {
             if ( (yyvsp[-1].ival) > 1 )
             { code2op(A_CAT, (yyvsp[-1].ival)) ; }

             check_array((yyvsp[-4].stp)) ;
             if( is_local((yyvsp[-4].stp)) )
             { code2op(LAE_PUSHI, (yyvsp[-4].stp)->offset) ; }
             else code2(AE_PUSHI, (yyvsp[-4].stp)->stval.array) ;
             (yyval.start) = (yyvsp[-3].start) ;
           }
#line 2911 "y.tab.c"
    break;

  case 123: /* p_expr: ID mark LBOX args RBOX INC_or_DEC  */
#line 827 "parse.y"
           {
             if ( (yyvsp[-2].ival) > 1 )
             { code2op(A_CAT,(yyvsp[-2].ival)) ; }

             check_array((yyvsp[-5].stp)) ;
             if( is_local((yyvsp[-5].stp)) )
             { code2op(LAE_PUSHA, (yyvsp[-5].stp)->offset) ; }
             else code2(AE_PUSHA, (yyvsp[-5].stp)->stval.array) ;
             if ( (yyvsp[0].ival) == '+' )  code1(_POST_INC) ;
             else  code1(_POST_DEC) ;

             (yyval.start) = (yyvsp[-4].start) ;
           }
#line 2929 "y.tab.c"
    break;

  case 124: /* statement: DELETE ID mark LBOX args RBOX separator  */
#line 844 "parse.y"
             {
               (yyval.start) = (yyvsp[-4].start) ;
               if ( (yyvsp[-2].ival) > 1 ) { code2op(A_CAT, (yyvsp[-2].ival)) ; }
               check_array((yyvsp[-5].stp)) ;
               code_array((yyvsp[-5].stp)) ;
               code1(A_DEL) ;
             }
#line 2941 "y.tab.c"
    break;

  case 125: /* statement: DELETE ID separator  */
#line 852 "parse.y"
             {
		(yyval.start) = code_offset ;
		check_array((yyvsp[-1].stp)) ;
		code_array((yyvsp[-1].stp)) ;
		code1(DEL_A) ;
	     }
#line 2952 "y.tab.c"
    break;

  case 126: /* array_loop_front: FOR LPAREN ID IN ID RPAREN  */
#line 863 "parse.y"
                    { eat_nl() ; BC_new() ;
                      (yyval.start) = code_offset ;

                      check_var((yyvsp[-3].stp)) ;
                      code_address((yyvsp[-3].stp)) ;
                      check_array((yyvsp[-1].stp)) ;
                      code_array((yyvsp[-1].stp)) ;

                      code2(SET_ALOOP, (INST*)0) ;
                    }
#line 2967 "y.tab.c"
    break;

  case 127: /* statement: array_loop_front statement  */
#line 877 "parse.y"
              {
		INST *p2 = CDP((yyvsp[0].start)) ;

	        p2[-1].op = code_ptr - p2 + 1 ;
                BC_clear( code_ptr+2 , code_ptr) ;
		code_jmp(ALOOP, p2) ;
		code1(POP_AL) ;
              }
#line 2980 "y.tab.c"
    break;

  case 128: /* field: FIELD  */
#line 894 "parse.y"
           { (yyval.start) = code_offset ; code2(F_PUSHA, (yyvsp[0].cp)) ; }
#line 2986 "y.tab.c"
    break;

  case 129: /* field: DOLLAR D_ID  */
#line 896 "parse.y"
           { check_var((yyvsp[0].stp)) ;
             (yyval.start) = code_offset ;
             if ( is_local((yyvsp[0].stp)) )
             { code2op(L_PUSHI, (yyvsp[0].stp)->offset) ; }
             else code2(_PUSHI, (yyvsp[0].stp)->stval.cp) ;

	     CODE_FE_PUSHA() ;
           }
#line 2999 "y.tab.c"
    break;

  case 130: /* field: DOLLAR D_ID mark LBOX args RBOX  */
#line 905 "parse.y"
           {
             if ( (yyvsp[-1].ival) > 1 )
             { code2op(A_CAT, (yyvsp[-1].ival)) ; }

             check_array((yyvsp[-4].stp)) ;
             if( is_local((yyvsp[-4].stp)) )
             { code2op(LAE_PUSHI, (yyvsp[-4].stp)->offset) ; }
             else code2(AE_PUSHI, (yyvsp[-4].stp)->stval.array) ;

	     CODE_FE_PUSHA()  ;

             (yyval.start) = (yyvsp[-3].start) ;
           }
#line 3017 "y.tab.c"
    break;

  case 131: /* field: DOLLAR p_expr  */
#line 919 "parse.y"
           { (yyval.start) = (yyvsp[0].start) ;  CODE_FE_PUSHA() ; }
#line 3023 "y.tab.c"
    break;

  case 132: /* field: LPAREN field RPAREN  */
#line 921 "parse.y"
           { (yyval.start) = (yyvsp[-1].start) ; }
#line 3029 "y.tab.c"
    break;

  case 133: /* p_expr: field  */
#line 925 "parse.y"
            { field_A2I() ; }
#line 3035 "y.tab.c"
    break;

  case 134: /* expr: field ASSIGN expr  */
#line 928 "parse.y"
                                 { code1(F_ASSIGN) ; }
#line 3041 "y.tab.c"
    break;

  case 135: /* expr: field ADD_ASG expr  */
#line 929 "parse.y"
                                 { code1(F_ADD_ASG) ; }
#line 3047 "y.tab.c"
    break;

  case 136: /* expr: field SUB_ASG expr  */
#line 930 "parse.y"
                                 { code1(F_SUB_ASG) ; }
#line 3053 "y.tab.c"
    break;

  case 137: /* expr: field MUL_ASG expr  */
#line 931 "parse.y"
                                 { code1(F_MUL_ASG) ; }
#line 3059 "y.tab.c"
    break;

  case 138: /* expr: field DIV_ASG expr  */
#line 932 "parse.y"
                                 { code1(F_DIV_ASG) ; }
#line 3065 "y.tab.c"
    break;

  case 139: /* expr: field MOD_ASG expr  */
#line 933 "parse.y"
                                 { code1(F_MOD_ASG) ; }
#line 3071 "y.tab.c"
    break;

  case 140: /* expr: field POW_ASG expr  */
#line 934 "parse.y"
                                 { code1(F_POW_ASG) ; }
#line 3077 "y.tab.c"
    break;

  case 141: /* p_expr: split_front split_back  */
#line 941 "parse.y"
            { code2(_BUILTIN, bi_split) ; }
#line 3083 "y.tab.c"
    break;

  case 142: /* split_front: SPLIT LPAREN expr COMMA ID  */
#line 945 "parse.y"
            { (yyval.start) = (yyvsp[-2].start) ;
              check_array((yyvsp[0].stp)) ;
              code_array((yyvsp[0].stp))  ;
            }
#line 3092 "y.tab.c"
    break;

  case 143: /* split_back: RPAREN  */
#line 952 "parse.y"
                { code2(_PUSHI, &fs_shadow) ; }
#line 3098 "y.tab.c"
    break;

  case 144: /* split_back: COMMA expr RPAREN  */
#line 954 "parse.y"
                {
                  if ( CDP((yyvsp[-1].start)) == code_ptr - 2 )
                  {
                    if (code_ptr[-2].op == _MATCH0) {
                        RE_as_arg() ;
			{
			    /* see if // needs conversion */
			    CELL* cp = (CELL*) code_ptr[-1].ptr ;
			    if (REempty(cp->ptr)) {
			        cp->type = C_SNULL ;
				cp->ptr = 0 ;
			    }
			}
		    }
                    else
                    if ( code_ptr[-2].op == _PUSHS )
                    { CELL *cp = ZMALLOC(CELL) ;

                      cp->type = C_STRING ;
                      cp->ptr = code_ptr[-1].ptr ;
                      cast_for_split(cp) ;
                      code_ptr[-2].op = _PUSHC ;
                      code_ptr[-1].ptr = (PTR) cp ;
                    }
                  }
                }
#line 3129 "y.tab.c"
    break;

  case 145: /* p_expr: ASORT_FUNC mark LPAREN ID RPAREN  */
#line 985 "parse.y"
         { 
           (yyval.start) = (yyvsp[-3].start) ;
       	  check_array((yyvsp[-1].stp)) ;
 	      code_array((yyvsp[-1].stp)) ;
           code1(_PUSHINT) ; code1(1) ;
           code2(_BUILTIN, bi_asort) ; 
         }
#line 3141 "y.tab.c"
    break;

  case 146: /* p_expr: ASORT_FUNC mark LPAREN ID COMMA ID RPAREN  */
#line 993 "parse.y"
         { 
           (yyval.start) = (yyvsp[-5].start) ;
       	   check_array((yyvsp[-1].stp)) ;
 	      code_array((yyvsp[-1].stp)) ;
       	   check_array((yyvsp[-3].stp)) ;
 	       code_array((yyvsp[-3].stp)) ;
           code1(_PUSHINT) ; code1(2) ;
           code2(_BUILTIN, bi_asort) ; 
         }
#line 3155 "y.tab.c"
    break;

  case 147: /* p_expr: ISORT_FUNC mark LPAREN ID RPAREN  */
#line 1007 "parse.y"
         { 
           (yyval.start) = (yyvsp[-3].start) ;
       	  check_array((yyvsp[-1].stp)) ;
 	      code_array((yyvsp[-1].stp)) ;
           code1(_PUSHINT) ; code1(1) ;
           code2(_BUILTIN, bi_isort) ; 
         }
#line 3167 "y.tab.c"
    break;

  case 148: /* p_expr: ISORT_FUNC mark LPAREN ID COMMA ID RPAREN  */
#line 1015 "parse.y"
         { 
           (yyval.start) = (yyvsp[-5].start) ;
       	   check_array((yyvsp[-1].stp)) ;
 	      code_array((yyvsp[-1].stp)) ;
       	   check_array((yyvsp[-3].stp)) ;
 	       code_array((yyvsp[-3].stp)) ;
           code1(_PUSHINT) ; code1(2) ;
           code2(_BUILTIN, bi_isort) ; 
         }
#line 3181 "y.tab.c"
    break;

  case 149: /* p_expr: LENGTH  */
#line 1029 "parse.y"
          { (yyval.start) = code_offset ;
	    code2(_PUSHI,field) ;
            code2(_BUILTIN,bi_length) ;
	  }
#line 3190 "y.tab.c"
    break;

  case 150: /* p_expr: LENGTH LPAREN RPAREN  */
#line 1034 "parse.y"
          { (yyval.start) = code_offset ;
	    code2(_PUSHI,field) ;
            code2(_BUILTIN,bi_length) ;
	  }
#line 3199 "y.tab.c"
    break;

  case 151: /* p_expr: LENGTH LPAREN expr RPAREN  */
#line 1039 "parse.y"
          { (yyval.start) = (yyvsp[-1].start) ;
            code2(_BUILTIN,bi_length) ;
	  }
#line 3207 "y.tab.c"
    break;

  case 152: /* p_expr: LENGTH LPAREN ID RPAREN  */
#line 1043 "parse.y"
          {
	      SYMTAB* stp = (yyvsp[-1].stp) ;
	      (yyval.start) = code_offset ;
	      switch(stp->type) {
	          case ST_VAR:
		      code2(_PUSHI, stp->stval.cp) ;
		      code2(_BUILTIN, bi_length) ;
		      break ;
		  case ST_ARRAY:
		      code2(A_PUSHA, stp->stval.array) ;
		      code2(_BUILTIN, bi_alength) ;
		      break ;
		  case ST_LOCAL_VAR:
		      code2op(L_PUSHI, stp->offset) ;
		      code2(_BUILTIN, bi_length) ;
		      break ;
		  case ST_LOCAL_ARRAY:
		      code2op(LA_PUSHA, stp->offset) ;
		      code2(_BUILTIN, bi_alength) ;
		      break ;

		  case ST_NONE:
		      /* could go on modified resolve list, but too much work to
		         figure that out.  Will be patched at run time */
		       code2(PI_LOAD, stp) ;
		       code2(_BUILTIN, bi_length) ;
		       break ;
		   case ST_LOCAL_NONE:
		       {   /* ditto, patched at run-time */
		           Local_PI* pi = (Local_PI *)zmalloc(sizeof(Local_PI)) ;
			   pi->fbp = active_funct ;
			   pi->offset = stp->offset ;
			   code2(LPI_LOAD, pi) ;
			   code2(_BUILTIN, bi_length) ;
			}
			break ;
		   default:
		       type_error(stp) ;
		       break ;
	      }
	   }
#line 3253 "y.tab.c"
    break;

  case 153: /* p_expr: MATCH_FUNC LPAREN expr COMMA re_arg RPAREN  */
#line 1091 "parse.y"
        { (yyval.start) = (yyvsp[-3].start) ;
          code2(_BUILTIN, bi_match) ;
        }
#line 3261 "y.tab.c"
    break;

  case 154: /* re_arg: expr  */
#line 1098 "parse.y"
             {
	       INST *p1 = CDP((yyvsp[0].start)) ;

               if ( p1 == code_ptr - 2 )
               {
                 if ( p1->op == _MATCH0 ) RE_as_arg() ;
                 else
                 if ( p1->op == _PUSHS )
                 { CELL *cp = ZMALLOC(CELL) ;

                   cp->type = C_STRING ;
                   cp->ptr = p1[1].ptr ;
                   cast_to_RE(cp) ;
                   p1->op = _PUSHC ;
                   p1[1].ptr = (PTR) cp ;
                 }
               }
             }
#line 3284 "y.tab.c"
    break;

  case 155: /* statement: EXIT separator  */
#line 1121 "parse.y"
                    { (yyval.start) = code_offset ;
                      code1(_EXIT0) ; }
#line 3291 "y.tab.c"
    break;

  case 156: /* statement: EXIT expr separator  */
#line 1124 "parse.y"
                    { (yyval.start) = (yyvsp[-1].start) ; code1(_EXIT) ; }
#line 3297 "y.tab.c"
    break;

  case 157: /* return_statement: RETURN separator  */
#line 1127 "parse.y"
                    { (yyval.start) = code_offset ;
                      code1(_RET0) ; }
#line 3304 "y.tab.c"
    break;

  case 158: /* return_statement: RETURN expr separator  */
#line 1130 "parse.y"
                    { (yyval.start) = (yyvsp[-1].start) ; code1(_RET) ; }
#line 3310 "y.tab.c"
    break;

  case 159: /* p_expr: getline  */
#line 1135 "parse.y"
          { (yyval.start) = code_offset ;
            code2(F_PUSHA, &field[0]) ;
            code1(_PUSHINT) ; code1(0) ;
            code2(_BUILTIN, bi_getline) ;
            getline_flag = 0 ;
          }
#line 3321 "y.tab.c"
    break;

  case 160: /* p_expr: getline fvalue  */
#line 1142 "parse.y"
          { (yyval.start) = (yyvsp[0].start) ;
            code1(_PUSHINT) ; code1(0) ;
            code2(_BUILTIN, bi_getline) ;
            getline_flag = 0 ;
          }
#line 3331 "y.tab.c"
    break;

  case 161: /* p_expr: getline_file p_expr  */
#line 1148 "parse.y"
          { code1(_PUSHINT) ; code1(F_IN) ;
            code2(_BUILTIN, bi_getline) ;
            /* getline_flag already off in yylex() */
          }
#line 3340 "y.tab.c"
    break;

  case 162: /* p_expr: p_expr PIPE GETLINE  */
#line 1153 "parse.y"
          { code2(F_PUSHA, &field[0]) ;
            code1(_PUSHINT) ; code1(PIPE_IN) ;
            code2(_BUILTIN, bi_getline) ;
          }
#line 3349 "y.tab.c"
    break;

  case 163: /* p_expr: p_expr PIPE GETLINE fvalue  */
#line 1158 "parse.y"
          {
            code1(_PUSHINT) ; code1(PIPE_IN) ;
            code2(_BUILTIN, bi_getline) ;
          }
#line 3358 "y.tab.c"
    break;

  case 164: /* getline: GETLINE  */
#line 1164 "parse.y"
                     { getline_flag = 1 ; }
#line 3364 "y.tab.c"
    break;

  case 167: /* getline_file: getline IO_IN  */
#line 1169 "parse.y"
                 { (yyval.start) = code_offset ;
                   code2(F_PUSHA, field+0) ;
                 }
#line 3372 "y.tab.c"
    break;

  case 168: /* getline_file: getline fvalue IO_IN  */
#line 1173 "parse.y"
                 { (yyval.start) = (yyvsp[-1].start) ; }
#line 3378 "y.tab.c"
    break;

  case 169: /* p_expr: sub_or_gsub LPAREN re_arg COMMA expr sub_back  */
#line 1181 "parse.y"
           {
	     INST *p5 = CDP((yyvsp[-1].start)) ;
	     INST *p6 = CDP((yyvsp[0].start)) ;

             if ( p6 - p5 == 2 && p5->op == _PUSHS  )
             { /* cast from STRING to REPL at compile time */
               CELL *cp = ZMALLOC(CELL) ;
               cp->type = C_STRING ;
               cp->ptr = p5[1].ptr ;
               cast_to_REPL(cp) ;
               p5->op = _PUSHC ;
               p5[1].ptr = (PTR) cp ;
             }
             code2(_BUILTIN, (yyvsp[-5].fp)) ;
             (yyval.start) = (yyvsp[-3].start) ;
           }
#line 3399 "y.tab.c"
    break;

  case 170: /* sub_or_gsub: SUB  */
#line 1199 "parse.y"
                    { (yyval.fp) = bi_sub ; }
#line 3405 "y.tab.c"
    break;

  case 171: /* sub_or_gsub: GSUB  */
#line 1200 "parse.y"
                    { (yyval.fp) = bi_gsub ; }
#line 3411 "y.tab.c"
    break;

  case 172: /* sub_back: RPAREN  */
#line 1205 "parse.y"
                { (yyval.start) = code_offset ;
                  code2(F_PUSHA, &field[0]) ;
                }
#line 3419 "y.tab.c"
    break;

  case 173: /* sub_back: COMMA fvalue RPAREN  */
#line 1210 "parse.y"
                { (yyval.start) = (yyvsp[-1].start) ; }
#line 3425 "y.tab.c"
    break;

  case 174: /* function_def: funct_start block  */
#line 1218 "parse.y"
                 {
		   resize_fblock((yyvsp[-1].fbp)) ;
                   restore_ids() ;
		   switch_code_to_main() ;
                 }
#line 3435 "y.tab.c"
    break;

  case 175: /* funct_start: funct_head LPAREN f_arglist RPAREN  */
#line 1227 "parse.y"
                 { eat_nl() ;
                   scope = SCOPE_FUNCT ;
                   active_funct = (yyvsp[-3].fbp) ;
                   *main_code_p = active_code ;

		   (yyvsp[-3].fbp)->nargs = (yyvsp[-1].ival) ;
                   if ( (yyvsp[-1].ival) )
                        (yyvsp[-3].fbp)->typev = (char *)
			    memset( zmalloc((yyvsp[-1].ival)), ST_LOCAL_NONE, (yyvsp[-1].ival)) ;
                   else (yyvsp[-3].fbp)->typev = (char *) 0 ;

		   code_ptr = code_base =
                       (INST *) zmalloc(INST_BYTES(PAGESZ));
		   code_limit = code_base + PAGESZ ;
		   code_warn = code_limit - CODEWARN ;
                 }
#line 3456 "y.tab.c"
    break;

  case 176: /* funct_head: FUNCTION ID  */
#line 1246 "parse.y"
                 { FBLOCK  *fbp ;

                   if ( (yyvsp[0].stp)->type == ST_NONE )
                   {
                         (yyvsp[0].stp)->type = ST_FUNCT ;
                         fbp = (yyvsp[0].stp)->stval.fbp =
                             (FBLOCK *) zmalloc(sizeof(FBLOCK)) ;
                         fbp->name = (yyvsp[0].stp)->name ;
			 fbp->code = (INST*) 0 ;
                   }
                   else
                   {
                         type_error( (yyvsp[0].stp) ) ;

                         /* this FBLOCK will not be put in
                            the symbol table */
                         fbp = (FBLOCK*) zmalloc(sizeof(FBLOCK)) ;
                         fbp->name = "" ;
                   }
                   (yyval.fbp) = fbp ;
                 }
#line 3482 "y.tab.c"
    break;

  case 177: /* funct_head: FUNCTION FUNCT_ID  */
#line 1269 "parse.y"
                 { (yyval.fbp) = (yyvsp[0].fbp) ;
                   if ( (yyvsp[0].fbp)->code )
                       compile_error("redefinition of %s" , (yyvsp[0].fbp)->name) ;
                 }
#line 3491 "y.tab.c"
    break;

  case 178: /* f_arglist: %empty  */
#line 1275 "parse.y"
                          { (yyval.ival) = 0 ; }
#line 3497 "y.tab.c"
    break;

  case 180: /* f_args: ID  */
#line 1280 "parse.y"
              { (yyvsp[0].stp) = save_id((yyvsp[0].stp)->name) ;
                (yyvsp[0].stp)->type = ST_LOCAL_NONE ;
                (yyvsp[0].stp)->offset = 0 ;
                (yyval.ival) = 1 ;
              }
#line 3507 "y.tab.c"
    break;

  case 181: /* f_args: f_args COMMA ID  */
#line 1286 "parse.y"
              { if ( is_local((yyvsp[0].stp)) )
                  compile_error("%s is duplicated in argument list",
                    (yyvsp[0].stp)->name) ;
                else
                { (yyvsp[0].stp) = save_id((yyvsp[0].stp)->name) ;
                  (yyvsp[0].stp)->type = ST_LOCAL_NONE ;
                  (yyvsp[0].stp)->offset = (yyvsp[-2].ival) ;
                  (yyval.ival) = (yyvsp[-2].ival) + 1 ;
                }
              }
#line 3522 "y.tab.c"
    break;

  case 182: /* outside_error: error  */
#line 1299 "parse.y"
                 {  /* we may have to recover from a bungled function
		       definition */
		   /* can have local ids, before code scope
		      changes  */
		    restore_ids() ;

		    switch_code_to_main() ;
		 }
#line 3535 "y.tab.c"
    break;

  case 183: /* p_expr: FUNCT_ID mark call_args  */
#line 1312 "parse.y"
           { (yyval.start) = (yyvsp[-1].start) ;
             code2(_CALL, (yyvsp[-2].fbp)) ;

             if ( (yyvsp[0].ca_p) )  code1((yyvsp[0].ca_p)->arg_num+1) ;
             else  code1(0) ;

	     check_fcall((yyvsp[-2].fbp), scope, code_move_level, active_funct,
			 (yyvsp[0].ca_p), token_lineno) ;
           }
#line 3549 "y.tab.c"
    break;

  case 184: /* call_args: LPAREN RPAREN  */
#line 1324 "parse.y"
               { (yyval.ca_p) = (CA_REC *) 0 ; }
#line 3555 "y.tab.c"
    break;

  case 185: /* call_args: ca_front ca_back  */
#line 1326 "parse.y"
               { (yyval.ca_p) = (yyvsp[0].ca_p) ;
                 (yyval.ca_p)->link = (yyvsp[-1].ca_p) ;
                 (yyval.ca_p)->arg_num = (yyvsp[-1].ca_p) ? (yyvsp[-1].ca_p)->arg_num+1 : 0 ;
               }
#line 3564 "y.tab.c"
    break;

  case 186: /* ca_front: LPAREN  */
#line 1341 "parse.y"
              { (yyval.ca_p) = (CA_REC *) 0 ; }
#line 3570 "y.tab.c"
    break;

  case 187: /* ca_front: ca_front expr COMMA  */
#line 1343 "parse.y"
              { (yyval.ca_p) = ZMALLOC(CA_REC) ;
                (yyval.ca_p)->link = (yyvsp[-2].ca_p) ;
                (yyval.ca_p)->type = CA_EXPR  ;
                (yyval.ca_p)->arg_num = (yyvsp[-2].ca_p) ? (yyvsp[-2].ca_p)->arg_num+1 : 0 ;
		(yyval.ca_p)->call_offset = code_offset ;
              }
#line 3581 "y.tab.c"
    break;

  case 188: /* ca_front: ca_front ID COMMA  */
#line 1350 "parse.y"
              { (yyval.ca_p) = ZMALLOC(CA_REC) ;
                (yyval.ca_p)->link = (yyvsp[-2].ca_p) ;
                (yyval.ca_p)->arg_num = (yyvsp[-2].ca_p) ? (yyvsp[-2].ca_p)->arg_num+1 : 0 ;

                code_call_id((yyval.ca_p), (yyvsp[-1].stp)) ;
              }
#line 3592 "y.tab.c"
    break;

  case 189: /* ca_back: expr RPAREN  */
#line 1359 "parse.y"
              { (yyval.ca_p) = ZMALLOC(CA_REC) ;
                (yyval.ca_p)->type = CA_EXPR ;
		(yyval.ca_p)->call_offset = code_offset ;
              }
#line 3601 "y.tab.c"
    break;

  case 190: /* ca_back: ID RPAREN  */
#line 1365 "parse.y"
              { (yyval.ca_p) = ZMALLOC(CA_REC) ;
                code_call_id((yyval.ca_p), (yyvsp[-1].stp)) ;
              }
#line 3609 "y.tab.c"
    break;


#line 3613 "y.tab.c"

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

#line 1373 "parse.y"


/* resize the code for a user function */

static void  resize_fblock( FBLOCK * fbp )
{
  CODEBLOCK *p = ZMALLOC(CODEBLOCK) ;
  unsigned dummy ;

  code2op(_RET0, _HALT) ;
	/* make sure there is always a return */

  *p = active_code ;
  fbp->code = code_shrink(p, &dummy) ;
      /* code_shrink() zfrees p */

  if ( dump_code_flag ) add_to_fdump_list(fbp) ;
}


/* convert FE_PUSHA  to  FE_PUSHI
   or F_PUSH to F_PUSHI
*/

static void  field_A2I(void)
{ CELL *cp ;

  if ( code_ptr[-1].op == FE_PUSHA &&
       code_ptr[-1].ptr == (PTR) 0)
  /* On most architectures, the two tests are the same; a good
     compiler might eliminate one.  On LM_DOS, and possibly other
     segmented architectures, they are not */
  { code_ptr[-1].op = FE_PUSHI ; }
  else
  {
    cp = (CELL *) code_ptr[-1].ptr ;

    if ( cp == field  || (cp > NF && cp <= LAST_PFIELD) )
    {
         code_ptr[-2].op = _PUSHI  ;
    }
    else if ( cp == NF )
    { code_ptr[-2].op = NF_PUSHI ; code_ptr-- ; }

    else
    {
      code_ptr[-2].op = F_PUSHI ;
      code_ptr -> op = field_addr_to_index( (CELL *)code_ptr[-1].ptr ) ;
      code_ptr++ ;
    }
  }
}

/* we've seen an ID in a context where it should be a VAR,
   check that's consistent with previous usage */

static void check_var(SYMTAB * p )
{
      switch(p->type)
      {
        case ST_NONE : /* new id */
            p->type = ST_VAR ;
            p->stval.cp = ZMALLOC(CELL) ;
            p->stval.cp->type = C_NOINIT ;
            break ;

        case ST_LOCAL_NONE :
            p->type = ST_LOCAL_VAR ;
            active_funct->typev[p->offset] = ST_LOCAL_VAR ;
            break ;

        case ST_VAR :
        case ST_LOCAL_VAR :  break ;

        default :
            type_error(p) ;
            break ;
      }
}

/* we've seen an ID in a context where it should be an ARRAY,
   check that's consistent with previous usage */
static  void  check_array(SYMTAB *p)
{
      switch(p->type)
      {
        case ST_NONE :  /* a new array */
            p->type = ST_ARRAY ;
            p->stval.array = new_ARRAY() ;
            break ;

        case  ST_ARRAY :
        case  ST_LOCAL_ARRAY :
            break ;

        case  ST_LOCAL_NONE  :
            p->type = ST_LOCAL_ARRAY ;
            active_funct->typev[p->offset] = ST_LOCAL_ARRAY ;
            break ;

        default : type_error(p) ; break ;
      }
}

static void code_array(SYMTAB* p)
{
  if ( is_local(p) ) code2op(LA_PUSHA, p->offset) ;
  else  code2(A_PUSHA, p->stval.array) ;
}


/* we've seen an ID as an argument to a user defined function */

static void  code_call_id(CA_REC * p, SYMTAB * ip )
{ static CELL dummy ;

  p->call_offset = code_offset ;
     /* This always get set now.  So that fcall:relocate_arglist
	works. */

  switch( ip->type )
  {
    case  ST_VAR  :
            p->type = CA_EXPR ;
            code2(_PUSHI, ip->stval.cp) ;
            break ;

    case  ST_LOCAL_VAR  :
            p->type = CA_EXPR ;
            code2op(L_PUSHI, ip->offset) ;
            break ;

    case  ST_ARRAY  :
            p->type = CA_ARRAY ;
            code2(A_PUSHA, ip->stval.array) ;
            break ;

    case  ST_LOCAL_ARRAY :
            p->type = CA_ARRAY ;
            code2op(LA_PUSHA, ip->offset) ;
            break ;

    /* not enough info to code it now; it will have to
       be patched later */

    case  ST_NONE :
            p->type = ST_NONE ;
            p->sym_p = ip ;
            code2(_PUSHI, &dummy) ;
            break ;

    case  ST_LOCAL_NONE :
            p->type = ST_LOCAL_NONE ;
            p->type_p = & active_funct->typev[ip->offset] ;
            code2op(L_PUSHI, ip->offset) ;
            break ;


#ifdef   DEBUG
    default :
            bozo("code_call_id") ;
#endif

  }
}

/* an RE by itself was coded as _MATCH0 , change to
   push as an expression */

static void RE_as_arg(void)
{ CELL *cp = ZMALLOC(CELL) ;

  code_ptr -= 2 ;
  cp->type = C_RE ;
  cp->ptr = code_ptr[1].ptr ;
  code2(_PUSHC, cp) ;
}

/* reset the active_code back to the MAIN block */
static void
switch_code_to_main(void)
{
   switch(scope)
   {
     case SCOPE_BEGIN :
	*begin_code_p = active_code ;
	active_code = *main_code_p ;
	break ;

     case SCOPE_END :
	*end_code_p = active_code ;
	active_code = *main_code_p ;
	break ;

     case SCOPE_FUNCT :
	active_code = *main_code_p ;
	break ;

     case SCOPE_MAIN :
	break ;
   }
   active_funct = (FBLOCK*) 0 ;
   scope = SCOPE_MAIN ;
}


void
parse(void)
{
   if ( yyparse() || compile_error_count != 0 ) mawk_exit(2) ;

   scan_cleanup() ;
   set_code() ;
   /* code must be set before call to resolve_fcalls() */
   if ( resolve_list )  resolve_fcalls() ;

   if ( compile_error_count != 0 ) mawk_exit(2) ;
   if ( dump_code_flag ) { dump_code() ; mawk_exit(0) ; }
}

