%code requires {
    /* Estructura para números complejos */
    typedef struct {
        double real;
        double imag;
    } Complex;
}

%code {
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <math.h>
    
    void yyerror(const char *s);
    int yylex(void);
    Complex parse_complex(const char *str);
    void print_complex(Complex c);
}

/* === Union para diferentes tipos de valores === */
%union {
    double real;
    char *str;
    Complex complejo;
}

/* === Declaración de tokens con sus tipos === */
%token <real> REAL
%token <str> COMPLEJO

%type <complejo> expr

/* === Precedencia === */
%left '+' '-'
%left '*' '/'
%right UMENOS

%%

/* === Gramática === */
lineas:
      lineas expr '\n'     { print_complex($2); printf("\n"); }
    | lineas '\n'
    | /* vacío */
    | error '\n'           { yyerror("Reintroduzca la línea anterior:"); yyerrok; }
    ;

expr:
      expr '+' expr        { 
          $$.real = $1.real + $3.real; 
          $$.imag = $1.imag + $3.imag; 
      }
    | expr '-' expr        { 
          $$.real = $1.real - $3.real; 
          $$.imag = $1.imag - $3.imag; 
      }
    | expr '*' expr        { 
          /* (a+bi)(c+di) = (ac-bd) + (ad+bc)i */
          $$.real = $1.real * $3.real - $1.imag * $3.imag;
          $$.imag = $1.real * $3.imag + $1.imag * $3.real;
      }
    | expr '/' expr        { 
          /* (a+bi)/(c+di) = [(ac+bd) + (bc-ad)i] / (c²+d²) */
          double divisor = $3.real * $3.real + $3.imag * $3.imag;
          if (divisor == 0) {
              yyerror("División por cero");
              $$.real = 0;
              $$.imag = 0;
          } else {
              $$.real = ($1.real * $3.real + $1.imag * $3.imag) / divisor;
              $$.imag = ($1.imag * $3.real - $1.real * $3.imag) / divisor;
          }
      }
    | '(' expr ')'         { $$ = $2; }
    | '-' expr %prec UMENOS { 
          $$.real = -$2.real; 
          $$.imag = -$2.imag; 
      }
    | REAL                 { 
          $$.real = $1; 
          $$.imag = 0; 
      }
    | COMPLEJO             { 
          $$ = parse_complex($1); 
          free($1); 
      }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

/* Función para parsear un número complejo de la forma "a+bi" o "a-bi" */
Complex parse_complex(const char *str) {
    Complex c;
    char *temp = strdup(str);
    int len = strlen(temp);
    
    /* Buscar el signo del término imaginario*/
    int sign_pos = -1;
    for (int i = len - 2; i > 0; i--) {
        if ((temp[i] == '+' || temp[i] == '-') && 
            (temp[i-1] >= '0' && temp[i-1] <= '9')) {
            sign_pos = i;
            break;
        }
    }
    
    if (sign_pos > 0) {
        temp[sign_pos] = '\0';
        c.real = atof(temp);
        c.imag = atof(temp + sign_pos + 1);
        if (temp[sign_pos] == '-') {
            c.imag = -c.imag;
        }
    } else {
        c.real = 0;
        c.imag = 0;
    }
    
    free(temp);
    return c;
}

/* Función para imprimir un número complejo */
void print_complex(Complex c) {
    if (c.imag == 0) {
        printf("= %g", c.real);
    } else if (c.real == 0) {
        printf("= %gi", c.imag);
    } else if (c.imag > 0) {
        printf("= %g+%gi", c.real, c.imag);
    } else {
        printf("= %g%gi", c.real, c.imag);
    }
}

int main(void) {
    printf("Calculadora de números complejos (Ctrl+D para salir)\n");
    yyparse();
    return 0;
}