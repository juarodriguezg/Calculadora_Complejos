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

%%

{exponencial}    { yylval.str = strdup(yytext); return COMPLEJO_STR; }
{polar}          { yylval.str = strdup(yytext); return COMPLEJO_STR; }
{cartesiano}     { yylval.str = strdup(yytext); return COMPLEJO_STR; }
{complex_bin}    { yylval.str = strdup(yytext); return COMPLEJO_STR; }
{real}           { yylval.real = atof(yytext); return REAL; }

[ \t]+           { /* ignore spaces */ }
\n               { return '\n'; }

.                { return yytext[0]; }

%%