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
    
    extern Formato formato_salida;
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
    
    /* Funciones de conversión */
    Complex cartesiano_a_complejo(double x, double y);
    Complex polar_a_complejo(double r, double theta);
    Complex exponencial_a_complejo(double r, double theta);
    
    /* Funciones de impresión */
    void print_complex(Complex c);
    void print_binaria(Complex c);
    void print_cartesiana(Complex c);
    void print_polar(Complex c);
    void print_exponencial(Complex c);
    
    /* Funciones auxiliares */
    double complejo_modulo(Complex c);
    double complejo_argumento(Complex c);
    double grados_a_radianes(double grados);
    double radianes_a_grados(double radianes);
    
    Formato formato_salida = FMT_BINARIA;
    FILE *archivo_entrada = NULL;
    FILE *archivo_salida = NULL;
}

/* === Union para diferentes tipos de valores === */
%union {
    double real;
    char *str;
    Complex complejo;
}

/* === Declaración de tokens con sus tipos === */
%token <real> REAL
%token <str> COMPLEJO_STR
%token ANGULO EXPONENCIAL

%type <complejo> expr numero_complejo

/* === Precedencia === */
%left '+' '-'
%left '*' '/'
%right UMENOS

%%

/* === Gramática === */
lineas:
      lineas expr '\n'     { 
          print_complex($2); 
          FILE *out = archivo_salida ? archivo_salida : stdout;
          fprintf(out, "\n");
          if (archivo_salida) {
              fflush(archivo_salida); /* Asegurar que se escriba inmediatamente */
          }
      }
    | lineas '\n'
    | /* vacío */
    | error '\n'           { yyerror("Error de sintaxis"); yyerrok; }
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
    | numero_complejo      { $$ = $1; }
    ;

numero_complejo:
      REAL                 { 
          $$.real = $1; 
          $$.imag = 0; 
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
          
          free($1);
          $$ = c;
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

/* === FUNCIONES DE IMPRESIÓN === */

void print_binaria(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    
    /* Formato binómico: a+bi */
    if (fabs(c.imag) < 1e-10) {
        fprintf(out, "= %.6g", c.real);
    } else if (fabs(c.real) < 1e-10) {
        fprintf(out, "= %.6gi", c.imag);
    } else if (c.imag > 0) {
        fprintf(out, "= %.6g+%.6gi", c.real, c.imag);
    } else {
        fprintf(out, "= %.6g%.6gi", c.real, c.imag);
    }
}

void print_cartesiana(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    
    /* Formato cartesiano: (a,b) */
    fprintf(out, "= (%.6g,%.6g)", c.real, c.imag);
}

void print_polar(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    double r = complejo_modulo(c);
    double theta = complejo_argumento(c);
    double theta_grados = radianes_a_grados(theta);
    
    /* Formato polar: r∠θ */
    fprintf(out, "= %.6g∠%.6g°", r, theta_grados);
}

void print_exponencial(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    double r = complejo_modulo(c);
    double theta = complejo_argumento(c);
    
    /* Formato exponencial: r*e^(θi) */
    fprintf(out, "= %.6g*e^(%.6gi)", r, theta);
}

void print_complex(Complex c) {
    switch (formato_salida) {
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
    fprintf(stderr, "\nFormatos de salida:\n");
    fprintf(stderr, "  -b  Binaria (a+bi) [por defecto]\n");
    fprintf(stderr, "  -c  Cartesiana (a,b)\n");
    fprintf(stderr, "  -p  Polar (r∠θ)\n");
    fprintf(stderr, "  -e  Exponencial (r*e^(θi))\n");
    fprintf(stderr, "\nOpciones de archivo:\n");
    fprintf(stderr, "  -i archivo  Lee entrada desde archivo\n");
    fprintf(stderr, "  -o archivo  Escribe salida a archivo\n");
    fprintf(stderr, "\nFormatos de entrada aceptados:\n");
    fprintf(stderr, "  Binaria: a+bi, a-bi, bi\n");
    fprintf(stderr, "  Cartesiana: (a,b)\n");
    fprintf(stderr, "  Polar: r∠θ, r<θ (θ en grados)\n");
    fprintf(stderr, "  Exponencial: r*e^(θi) (θ en radianes)\n");
    fprintf(stderr, "\nEjemplos:\n");
    fprintf(stderr, "  %s -p -i entrada.txt -o salida.txt\n", programa);
    fprintf(stderr, "  %s -e < entrada.txt\n", programa);
    fprintf(stderr, "  echo \"3+4i * 5-2i\" | %s -c\n", programa);
}

int main(int argc, char **argv) {
    int formato_especificado = 0;
    
    /* Procesar argumentos */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-b") == 0) {
            formato_salida = FMT_BINARIA;
            formato_especificado = 1;
        } else if (strcmp(argv[i], "-c") == 0) {
            formato_salida = FMT_CARTESIANA;
            formato_especificado = 1;
        } else if (strcmp(argv[i], "-p") == 0) {
            formato_salida = FMT_POLAR;
            formato_especificado = 1;
        } else if (strcmp(argv[i], "-e") == 0) {
            formato_salida = FMT_EXPONENCIAL;
            formato_especificado = 1;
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
        printf("Formato de salida: ");
        switch (formato_salida) {
            case FMT_BINARIA: printf("Binaria (a+bi)\n"); break;
            case FMT_CARTESIANA: printf("Cartesiana (a,b)\n"); break;
            case FMT_POLAR: printf("Polar (r∠θ)\n"); break;
            case FMT_EXPONENCIAL: printf("Exponencial (r*e^(θi))\n"); break;
        }
        printf("\n");
    }
    
    yyparse();
    
    if (archivo_entrada) fclose(archivo_entrada);
    if (archivo_salida) fclose(archivo_salida);
    
    return 0;
}