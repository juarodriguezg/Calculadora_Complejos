%code requires {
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
    
    /* Estructura para expresión con formato */
    typedef struct {
        Complex valor;
        char *expresion_str;
        Formato formato;
    } ExprConFormato;
    
    extern Formato formato_salida_defecto;
    extern FILE *archivo_entrada;
    extern FILE *archivo_salida;
}

%code {
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <math.h>
    extern FILE *yyin;
    
    #define PI 3.14159265358979323846
    
    void yyerror(const char *s);
    int yylex(void);
    int yydebug = 0;
    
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
    char* format_number(Complex c);
    
    Formato formato_salida_defecto = FMT_BINARIA;
    FILE *archivo_entrada = NULL;
    FILE *archivo_salida = NULL;
}

/* === Union para diferentes tipos de valores === */
%union {
    double real;
    char *str;
    Complex complejo;
    ExprConFormato expr_fmt;
}

/* === Declaración de tokens con sus tipos === */
%token <real> REAL
%token <str> COMPLEJO_STR IMAGINARY
%token ANGULO EXPONENCIAL
%token FMT_B FMT_C FMT_P FMT_E

%type <expr_fmt> expr numero_complejo linea_con_formato

/* === Precedencia === */
%left '+' '-'
%left '*' '/'
%right UMENOS

%%

/* === Gramática === */
lineas:
      lineas linea_con_formato '\n'     { 
          print_complex($2.valor, $2.formato, $2.expresion_str); 
          FILE *out = archivo_salida ? archivo_salida : stdout;
          fprintf(out, "\n");
          if (archivo_salida) {
              fflush(archivo_salida);
          }
          free($2.expresion_str);
      }
    | lineas linea_con_formato          { 
          /* Permitir última línea sin salto de línea */
          print_complex($2.valor, $2.formato, $2.expresion_str); 
          FILE *out = archivo_salida ? archivo_salida : stdout;
          fprintf(out, "\n");
          if (archivo_salida) {
              fflush(archivo_salida);
          }
          free($2.expresion_str);
      }
    | lineas '\n'
    | /* vacío */
    | error '\n'           { yyerror("Error de sintaxis"); yyerrok; }
    ;


linea_con_formato:
      expr                { 
          $$.valor = $1.valor; 
          $$.expresion_str = $1.expresion_str;
          $$.formato = formato_salida_defecto;
      }
    | expr FMT_B          { 
          $$.valor = $1.valor; 
          $$.expresion_str = $1.expresion_str;
          $$.formato = FMT_BINARIA;
      }
    | expr FMT_C          { 
          $$.valor = $1.valor; 
          $$.expresion_str = $1.expresion_str;
          $$.formato = FMT_CARTESIANA;
      }
    | expr FMT_P          { 
          $$.valor = $1.valor; 
          $$.expresion_str = $1.expresion_str;
          $$.formato = FMT_POLAR;
      }
    | expr FMT_E          { 
          $$.valor = $1.valor; 
          $$.expresion_str = $1.expresion_str;
          $$.formato = FMT_EXPONENCIAL;
      }
    ;

expr:
      expr '+' expr        { 
          $$.valor.real = $1.valor.real + $3.valor.real; 
          $$.valor.imag = $1.valor.imag + $3.valor.imag;
          $$.expresion_str = construir_expresion($1.expresion_str, "+", $3.expresion_str);
          free($1.expresion_str);
          free($3.expresion_str);
      }
    | expr '-' expr        { 
          $$.valor.real = $1.valor.real - $3.valor.real; 
          $$.valor.imag = $1.valor.imag - $3.valor.imag;
          $$.expresion_str = construir_expresion($1.expresion_str, "-", $3.expresion_str);
          free($1.expresion_str);
          free($3.expresion_str);
      }
    | expr '*' expr        { 
          /* (a+bi)(c+di) = (ac-bd) + (ad+bc)i */
          $$.valor.real = $1.valor.real * $3.valor.real - $1.valor.imag * $3.valor.imag;
          $$.valor.imag = $1.valor.real * $3.valor.imag + $1.valor.imag * $3.valor.real;
          $$.expresion_str = construir_expresion($1.expresion_str, "*", $3.expresion_str);
          free($1.expresion_str);
          free($3.expresion_str);
      }
    | expr '/' expr        { 
          /* (a+bi)/(c+di) = [(ac+bd) + (bc-ad)i] / (c²+d²) */
          double divisor = $3.valor.real * $3.valor.real + $3.valor.imag * $3.valor.imag;
          if (divisor == 0) {
              yyerror("División por cero");
              $$.valor.real = 0;
              $$.valor.imag = 0;
          } else {
              $$.valor.real = ($1.valor.real * $3.valor.real + $1.valor.imag * $3.valor.imag) / divisor;
              $$.valor.imag = ($1.valor.imag * $3.valor.real - $1.valor.real * $3.valor.imag) / divisor;
          }
          $$.expresion_str = construir_expresion($1.expresion_str, "/", $3.expresion_str);
          free($1.expresion_str);
          free($3.expresion_str);
      }
    | '(' expr ')'         { 
          $$.valor = $2.valor; 
          char *temp = malloc(strlen($2.expresion_str) + 3);
          sprintf(temp, "(%s)", $2.expresion_str);
          $$.expresion_str = temp;
          free($2.expresion_str);
      }
    | '-' expr %prec UMENOS { 
          $$.valor.real = -$2.valor.real; 
          $$.valor.imag = -$2.valor.imag;
          char *temp = malloc(strlen($2.expresion_str) + 3);
          sprintf(temp, "-%s", $2.expresion_str);
          $$.expresion_str = temp;
          free($2.expresion_str);
      }
    | numero_complejo      { 
          $$.valor = $1.valor;
          $$.expresion_str = $1.expresion_str;
      }
    ;

numero_complejo:
      REAL                 { 
          $$.valor.real = $1; 
          $$.valor.imag = 0;
          $$.expresion_str = malloc(50);
          sprintf($$.expresion_str, "%.6g", $1);
      }
    | IMAGINARY            {
          /* Nuevo: manejo de imaginarios solos (i, 2i, -3i, etc.) */
          char *str = $1;
          $$.valor.real = 0;
          
          /* Extraer el coeficiente antes de 'i' */
          if (strcmp(str, "i") == 0 || strcmp(str, "I") == 0) {
              $$.valor.imag = 1.0;
          } else if (strcmp(str, "-i") == 0 || strcmp(str, "-I") == 0) {
              $$.valor.imag = -1.0;
          } else if (strcmp(str, "+i") == 0 || strcmp(str, "+I") == 0) {
              $$.valor.imag = 1.0;
          } else {
              /* Eliminar la 'i' o 'I' al final */
              char *temp = strdup(str);
              int len = strlen(temp);
              if (temp[len-1] == 'i' || temp[len-1] == 'I') {
                  temp[len-1] = '\0';
              }
              $$.valor.imag = atof(temp);
              free(temp);
          }
          
          $$.expresion_str = strdup($1);
          free($1);
      }
    | COMPLEJO_STR         { 
          /* Parseo del string complejo */
          char *str = $1;
          Complex c = {0, 0};
          
          /* Detectar formato */
          if (strchr(str, ',')) {
              /* Formato cartesiano (x,y) */
              double x, y;
              if (sscanf(str, "(%lf,%lf)", &x, &y) == 2) {
                  c = cartesiano_a_complejo(x, y);
              }
          } else if (strstr(str, "∠") || strstr(str, "<")) {
              /* Formato polar r∠θ */
              double r, theta;
              if (sscanf(str, "%lf∠%lf", &r, &theta) == 2 || 
                  sscanf(str, "%lf<%lf", &r, &theta) == 2) {
                  c = polar_a_complejo(r, grados_a_radianes(theta));
              }
          } else if (strstr(str, "e^")) {
              /* Formato exponencial r*e^(θi) */
              double r, theta;
              if (sscanf(str, "%lf*e^(%lfi)", &r, &theta) == 2) {
                  c = exponencial_a_complejo(r, theta);
              }
          } else {
              /* Formato a+bi estándar */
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
                  /* Solo parte imaginaria */
                  c.real = 0;
                  c.imag = atof(str);
              } else {
                  c.real = atof(str);
                  c.imag = 0;
              }
          }
          
          $$.valor = c;
          $$.expresion_str = strdup($1);
          free($1);
      }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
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
    /* r*e^(θi) = r*cos(θ) + r*sin(θ)i */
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

char* format_number(Complex c) {
    char *result = malloc(100);
    if (fabs(c.imag) < 1e-10) {
        sprintf(result, "%.6g", c.real);
    } else if (fabs(c.real) < 1e-10) {
        sprintf(result, "%.6gi", c.imag);
    } else if (c.imag > 0) {
        sprintf(result, "%.6g+%.6gi", c.real, c.imag);
    } else {
        sprintf(result, "%.6g%.6gi", c.real, c.imag);
    }
    return result;
}

/* === FUNCIONES DE IMPRESIÓN === */

void print_binaria(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    
    /* Formato binómico: a+bi */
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
    
    /* Formato cartesiano: (a,b) */
    fprintf(out, "(%.6g,%.6g)", c.real, c.imag);
}

void print_polar(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    double r = complejo_modulo(c);
    double theta = complejo_argumento(c);
    double theta_grados = radianes_a_grados(theta);
    
    /* Formato polar: r∠θ */
    fprintf(out, "%.6g∠%.6g°", r, theta_grados);
}

void print_exponencial(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    double r = complejo_modulo(c);
    double theta = complejo_argumento(c);
    
    /* Formato exponencial: r*e^(θi) */
    fprintf(out, "%.6g*e^(%.6gi)", r, theta);
}

void print_complex(Complex c, Formato formato, const char *expr_str) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    
    /* Imprimir la expresión original */
    fprintf(out, "%s = ", expr_str);
    
    /* Imprimir el resultado en el formato especificado */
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
    fprintf(stderr, "  Binaria: a+bi, a-bi, bi, i (imaginarios solos)\n");
    fprintf(stderr, "  Cartesiana: (a,b)\n");
    fprintf(stderr, "  Polar: r∠θ, r<θ (θ en grados)\n");
    fprintf(stderr, "  Exponencial: r*e^(θi) (θ en radianes)\n");
    fprintf(stderr, "\nFlags por línea:\n");
    fprintf(stderr, "  :b  Mostrar resultado en formato binaria\n");
    fprintf(stderr, "  :c  Mostrar resultado en formato cartesiana\n");
    fprintf(stderr, "  :p  Mostrar resultado en formato polar\n");
    fprintf(stderr, "  :e  Mostrar resultado en formato exponencial\n");
    fprintf(stderr, "\nEjemplos:\n");
    fprintf(stderr, "  3+4i * 5-2i        -> usa formato por defecto\n");
    fprintf(stderr, "  3+4i * 5-2i :p     -> resultado en polar\n");
    fprintf(stderr, "  i + 2i :c          -> imaginarios solos, resultado cartesiano\n");
    fprintf(stderr, "  %s -p -i entrada.txt -o salida.txt\n", programa);
}

int main(int argc, char **argv) {
    /* Procesar argumentos */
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
        printf("Formato de salida por defecto: ");
        switch (formato_salida_defecto) {
            case FMT_BINARIA: printf("Binaria (a+bi)\n"); break;
            case FMT_CARTESIANA: printf("Cartesiana (a,b)\n"); break;
            case FMT_POLAR: printf("Polar (r∠θ)\n"); break;
            case FMT_EXPONENCIAL: printf("Exponencial (r*e^(θi))\n"); break;
        }
        printf("Usa :b, :c, :p, :e al final de cada línea para cambiar formato\n");
        printf("\n");
    }
    
    yyparse();
    
    if (archivo_entrada) fclose(archivo_entrada);
    if (archivo_salida) fclose(archivo_salida);
    
    return 0;
}