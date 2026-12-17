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

#line 240 "y.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
