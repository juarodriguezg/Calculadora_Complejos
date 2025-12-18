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

#ifndef YY_YY_CALC_COMPLEX_TAB_H_INCLUDED
# define YY_YY_CALC_COMPLEX_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 1 "calc_complex.y"

    #include <stdio.h>
    /* Estructura para números complejos */
    typedef struct {
        double real;
        double imag;
    } Complex;
    
    /* Formatos de entrada/salida */
    typedef enum {
        FMT_BINARIA,      /* a+bi (formato binómico) */
        FMT_CARTESIANA,   /* (a,b) */
        FMT_POLAR,        /* r∠θ */
        FMT_EXPONENCIAL   /* r*e^(θi) */
    } Formato;
    
    /* === NUEVO: Tipos de nodos para el AST === */
    typedef enum {
        NODE_NUMERO,
        NODE_VARIABLE,
        NODE_SUMA,
        NODE_RESTA,
        NODE_MULT,
        NODE_DIV,
        NODE_NEG
    } TipoNodo;
    
    /* Estructura de nodo del AST */
    typedef struct Nodo {
        TipoNodo tipo;
        union {
            Complex numero;           /* Para NODE_NUMERO */
            char *variable;           /* Para NODE_VARIABLE */
            struct {                  /* Para operaciones binarias */
                struct Nodo *izq;
                struct Nodo *der;
            } binario;
            struct Nodo *unario;     /* Para NODE_NEG */
        } dato;
        char *expresion_str;
    } Nodo;
    
    /* Estructura para expresión con formato */
    typedef struct {
        Nodo *arbol;              /* AST en lugar de valor directo */
        char *expresion_str;
        Formato formato;
    } ExprConFormato;
    
    /* Tabla de símbolos */
    #define MAX_SYMBOLS 100
    typedef struct {
        char *nombre;
        Complex valor;
    } Simbolo;
    
    extern Formato formato_salida_defecto;
    extern FILE *archivo_entrada;
    extern FILE *archivo_salida;

#line 110 "calc_complex.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    REAL = 258,                    /* REAL  */
    COMPLEJO_STR = 259,            /* COMPLEJO_STR  */
    IMAGINARY = 260,               /* IMAGINARY  */
    IDENTIFIER = 261,              /* IDENTIFIER  */
    WHERE = 262,                   /* WHERE  */
    THEN = 263,                    /* THEN  */
    FMT_B = 264,                   /* FMT_B  */
    FMT_C = 265,                   /* FMT_C  */
    FMT_P = 266,                   /* FMT_P  */
    FMT_E = 267,                   /* FMT_E  */
    UMENOS = 268                   /* UMENOS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 117 "calc_complex.y"

    double real;
    char *str;
    Complex complejo;
    ExprConFormato expr_fmt;
    Nodo *nodo;

#line 148 "calc_complex.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_CALC_COMPLEX_TAB_H_INCLUDED  */
