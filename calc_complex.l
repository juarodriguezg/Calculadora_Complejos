%{
#include "calc_complex.tab.h"
#include <stdlib.h>
#include <string.h>
%}

%option noyywrap

digit       [0-9]
sign        [+\-]
realPlus    {digit}+(\.{digit}+)?([Ee]{sign}?{digit}+)?
real        {sign}?{realPlus}

/* Patrones para diferentes formatos */
complex_bin {real}{sign}{realPlus}[iI]
cartesiano  "("{real}","{real}")"
polar       {realPlus}("∠"|"<"){real}
exponencial {realPlus}"*e^("{real}[iI]")"
imaginary   {sign}?{realPlus}?[iI]

%%

{exponencial}    { yylval.str = strdup(yytext); return COMPLEJO_STR; }
{polar}          { yylval.str = strdup(yytext); return COMPLEJO_STR; }
{cartesiano}     { yylval.str = strdup(yytext); return COMPLEJO_STR; }
{complex_bin}    { yylval.str = strdup(yytext); return COMPLEJO_STR; }

":b"             { return FMT_B; }
":c"             { return FMT_C; }
":p"             { return FMT_P; }
":e"             { return FMT_E; }

{imaginary}      { 
    if (strlen(yytext) == 1 && (yytext[0] == 'i' || yytext[0] == 'I')) {
        /* Solo 'i' o 'I' */
        yylval.str = strdup(yytext);
        return IMAGINARY;
    } else if ((yytext[0] == '+' || yytext[0] == '-') && strlen(yytext) == 2 && 
               (yytext[1] == 'i' || yytext[1] == 'I')) {
        /* +i o -i */
        yylval.str = strdup(yytext);
        return IMAGINARY;
    } else {
        /* Número seguido de i (2i, 3.5i, -4i, etc.) */
        yylval.str = strdup(yytext);
        return IMAGINARY;
    }
}

{real}           { yylval.real = atof(yytext); return REAL; }

[ \t]+           { /* ignore spaces */ }
\n               { return '\n'; }

.                { return yytext[0]; }

%%