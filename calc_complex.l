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
complex_bin {real}{sign}{digit}+(\.{digit}+)?[iI]

%%

{complex_bin}    { yylval.str = strdup(yytext); return COMPLEJO; }
{real}           { yylval.real = atof(yytext); return REAL; }

[ \t]+           { /* ignore spaces */ }
\n               { return '\n'; }

.                { return yytext[0]; }

%%