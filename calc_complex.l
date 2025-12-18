%{
#include "calc_complex.tab.h"
#include <stdlib.h>
#include <string.h>

static int newline_pendiente = 0;
%}

%option noyywrap

digit       [0-9]
sign        [+\-]
realPlus    {digit}+(\.{digit}+)?([Ee]{sign}?{digit}+)?
real        {sign}?{realPlus}
identifier  [a-zA-Z_][a-zA-Z0-9_]*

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

"where"          { return WHERE; }
"then"           { return THEN; }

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

{identifier}     { 
    /* Verificar que no sea 'i' o 'I' solo */
    if ((strcmp(yytext, "i") == 0 || strcmp(yytext, "I") == 0)) {
        yylval.str = strdup(yytext);
        return IMAGINARY;
    }
    yylval.str = strdup(yytext); 
    return IDENTIFIER; 
}

{real}           { yylval.real = atof(yytext); return REAL; }

[ \t]+           { /* ignore spaces */ }

\n               { 
    newline_pendiente = 1;
    return '\n'; 
}

.                { return yytext[0]; }

<<EOF>>          {
    if (newline_pendiente) {
        newline_pendiente = 0;
        return '\n';
    }
    yyterminate();
}

%%