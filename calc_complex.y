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
    
    /* Tabla de símbolos global */
    Simbolo tabla_simbolos[MAX_SYMBOLS];
    int num_simbolos = 0;
    
    /* === NUEVAS: Funciones para el AST === */
    Nodo* crear_nodo_numero(Complex c, const char *expr_str);
    Nodo* crear_nodo_variable(const char *nombre);
    Nodo* crear_nodo_binario(TipoNodo tipo, Nodo *izq, Nodo *der, const char *op);
    Nodo* crear_nodo_unario(Nodo *expr);
    Complex evaluar_nodo(Nodo *nodo);
    void liberar_nodo(Nodo *nodo);
    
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
    
    /* Funciones de tabla de símbolos */
    void agregar_simbolo(const char *nombre, Complex valor);
    Complex* buscar_simbolo(const char *nombre);
    void limpiar_tabla_simbolos();
    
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
    Nodo *nodo;
}

/* === Declaración de tokens con sus tipos === */
%token <real> REAL
%token <str> COMPLEJO_STR IMAGINARY IDENTIFIER
%token WHERE THEN
%token FMT_B FMT_C FMT_P FMT_E

%type <expr_fmt> linea_con_formato expresion_completa
%type <nodo> expr numero_complejo
%type <str> asignacion lista_asignaciones
%type <real> formato_opcional

/* === Precedencia === */
%left '+' '-'
%left '*' '/'
%right UMENOS

%%

/* === Gramática === */
lineas:
      lineas expresion_completa '\n'     { 
          Complex resultado = evaluar_nodo($2.arbol);
          print_complex(resultado, $2.formato, $2.expresion_str); 
          FILE *out = archivo_salida ? archivo_salida : stdout;
          fprintf(out, "\n");
          if (archivo_salida) {
              fflush(archivo_salida);
          }
          free($2.expresion_str);
          liberar_nodo($2.arbol);
          limpiar_tabla_simbolos();
      }
    | lineas expresion_completa          { 
          /* Permitir última línea sin salto de línea */
          Complex resultado = evaluar_nodo($2.arbol);
          print_complex(resultado, $2.formato, $2.expresion_str); 
          FILE *out = archivo_salida ? archivo_salida : stdout;
          fprintf(out, "\n");
          if (archivo_salida) {
              fflush(archivo_salida);
          }
          free($2.expresion_str);
          liberar_nodo($2.arbol);
          limpiar_tabla_simbolos();
      }
    | lineas '\n'
    | /* vacío */
    | error '\n'           { yyerror("Error de sintaxis"); yyerrok; limpiar_tabla_simbolos(); }
    ;


expresion_completa:
      linea_con_formato                           {
          $$.arbol = $1.arbol;
          $$.expresion_str = $1.expresion_str;
          $$.formato = $1.formato;
      }
    | expr WHERE lista_asignaciones formato_opcional  {
          /* La expresión ya está en el AST, las variables están en la tabla */
          $$.arbol = $1;
          
          /* Construir string completo con where */
          size_t len = strlen($1->expresion_str) + strlen(" where ") + strlen($3) + 1;
          char *full_expr = malloc(len);
          sprintf(full_expr, "%s where %s", $1->expresion_str, $3);
          
          $$.expresion_str = full_expr;
          $$.formato = $4;
          
          free($3);
      }
    ;

formato_opcional:
      /* vacío */          { $$ = formato_salida_defecto; }
    | FMT_B                { $$ = FMT_BINARIA; }
    | FMT_C                { $$ = FMT_CARTESIANA; }
    | FMT_P                { $$ = FMT_POLAR; }
    | FMT_E                { $$ = FMT_EXPONENCIAL; }
    ;

lista_asignaciones:
      asignacion                        {
          $$ = $1;
      }
    | lista_asignaciones asignacion {
          size_t len = strlen($1) + strlen(" ") + strlen($2) + 1;
          char *result = malloc(len);
          sprintf(result, "%s %s", $1, $2);
          $$ = result;
          free($1);
          free($2);
      }
    ;

asignacion:
      IDENTIFIER '=' expr                {
          /* Evaluar la expresión AHORA (puede usar variables ya definidas) */
          Complex valor = evaluar_nodo($3);
          agregar_simbolo($1, valor);
          
          /* Construir string de asignación */
          size_t len = strlen($1) + strlen("=") + strlen($3->expresion_str) + 1;
          char *result = malloc(len);
          sprintf(result, "%s=%s", $1, $3->expresion_str);
          
          $$ = result;
          free($1);
          liberar_nodo($3);
      }
    ;

linea_con_formato:
      expr                { 
          $$.arbol = $1;
          $$.expresion_str = $1->expresion_str ? strdup($1->expresion_str) : strdup("");
          $$.formato = formato_salida_defecto;
      }
    | expr FMT_B          { 
          $$.arbol = $1;
          $$.expresion_str = $1->expresion_str ? strdup($1->expresion_str) : strdup("");
          $$.formato = FMT_BINARIA;
      }
    | expr FMT_C          { 
          $$.arbol = $1;
          $$.expresion_str = $1->expresion_str ? strdup($1->expresion_str) : strdup("");
          $$.formato = FMT_CARTESIANA;
      }
    | expr FMT_P          { 
          $$.arbol = $1;
          $$.expresion_str = $1->expresion_str ? strdup($1->expresion_str) : strdup("");
          $$.formato = FMT_POLAR;
      }
    | expr FMT_E          { 
          $$.arbol = $1;
          $$.expresion_str = $1->expresion_str ? strdup($1->expresion_str) : strdup("");
          $$.formato = FMT_EXPONENCIAL;
      }
    ;

expr:
      expr '+' expr        { 
          $$ = crear_nodo_binario(NODE_SUMA, $1, $3, "+");
      }
    | expr '-' expr        { 
          $$ = crear_nodo_binario(NODE_RESTA, $1, $3, "-");
      }
    | expr '*' expr        { 
          $$ = crear_nodo_binario(NODE_MULT, $1, $3, "*");
      }
    | expr '/' expr        { 
          $$ = crear_nodo_binario(NODE_DIV, $1, $3, "/");
      }
    | '(' expr ')'         { 
          $$ = $2;
          char *temp = malloc(strlen($2->expresion_str) + 3);
          sprintf(temp, "(%s)", $2->expresion_str);
          free($2->expresion_str);
          $2->expresion_str = temp;
      }
    | '-' expr %prec UMENOS { 
          $$ = crear_nodo_unario($2);
      }
    | IDENTIFIER           {
          $$ = crear_nodo_variable($1);
          free($1);
      }
    | numero_complejo      { 
          $$ = $1;
      }
    ;

numero_complejo:
      REAL                 { 
          Complex c;
          c.real = $1; 
          c.imag = 0;
          char *expr_str = malloc(50);
          sprintf(expr_str, "%.6g", $1);
          $$ = crear_nodo_numero(c, expr_str);
          free(expr_str);
      }
    | IMAGINARY            {
          char *str = $1;
          Complex c;
          c.real = 0;
          
          if (strcmp(str, "i") == 0 || strcmp(str, "I") == 0) {
              c.imag = 1.0;
          } else if (strcmp(str, "-i") == 0 || strcmp(str, "-I") == 0) {
              c.imag = -1.0;
          } else if (strcmp(str, "+i") == 0 || strcmp(str, "+I") == 0) {
              c.imag = 1.0;
          } else {
              char *temp = strdup(str);
              int len = strlen(temp);
              if (temp[len-1] == 'i' || temp[len-1] == 'I') {
                  temp[len-1] = '\0';
              }
              c.imag = atof(temp);
              free(temp);
          }
          
          $$ = crear_nodo_numero(c, $1);
          free($1);
      }
    | COMPLEJO_STR         { 
          char *str = $1;
          Complex c = {0, 0};
          
          if (strchr(str, ',')) {
              double x, y;
              if (sscanf(str, "(%lf,%lf)", &x, &y) == 2) {
                  c = cartesiano_a_complejo(x, y);
              }
          } else if (strstr(str, "∠") || strstr(str, "<")) {
              double r, theta;
              if (sscanf(str, "%lf∠%lf", &r, &theta) == 2 || 
                  sscanf(str, "%lf<%lf", &r, &theta) == 2) {
                  c = polar_a_complejo(r, grados_a_radianes(theta));
              }
          } else if (strstr(str, "e^")) {
              double r, theta;
              if (sscanf(str, "%lf*e^(%lfi)", &r, &theta) == 2) {
                  c = exponencial_a_complejo(r, theta);
              }
          } else {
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
                  c.real = 0;
                  c.imag = atof(str);
              } else {
                  c.real = atof(str);
                  c.imag = 0;
              }
          }
          
          $$ = crear_nodo_numero(c, $1);
          free($1);
      }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

/* === NUEVAS FUNCIONES PARA EL AST === */

Nodo* crear_nodo_numero(Complex c, const char *expr_str) {
    Nodo *nodo = malloc(sizeof(Nodo));
    nodo->tipo = NODE_NUMERO;
    nodo->dato.numero = c;
    nodo->expresion_str = strdup(expr_str);
    return nodo;
}

Nodo* crear_nodo_variable(const char *nombre) {
    Nodo *nodo = malloc(sizeof(Nodo));
    nodo->tipo = NODE_VARIABLE;
    nodo->dato.variable = strdup(nombre);
    nodo->expresion_str = strdup(nombre);
    return nodo;
}

Nodo* crear_nodo_binario(TipoNodo tipo, Nodo *izq, Nodo *der, const char *op) {
    Nodo *nodo = malloc(sizeof(Nodo));
    nodo->tipo = tipo;
    nodo->dato.binario.izq = izq;
    nodo->dato.binario.der = der;
    nodo->expresion_str = construir_expresion(izq->expresion_str, op, der->expresion_str);
    return nodo;
}

Nodo* crear_nodo_unario(Nodo *expr) {
    Nodo *nodo = malloc(sizeof(Nodo));
    nodo->tipo = NODE_NEG;
    nodo->dato.unario = expr;
    char *temp = malloc(strlen(expr->expresion_str) + 3);
    sprintf(temp, "-%s", expr->expresion_str);
    nodo->expresion_str = temp;
    return nodo;
}

Complex evaluar_nodo(Nodo *nodo) {
    Complex resultado = {0, 0};
    
    if (!nodo) return resultado;
    
    switch (nodo->tipo) {
        case NODE_NUMERO:
            return nodo->dato.numero;
            
        case NODE_VARIABLE: {
            Complex *valor = buscar_simbolo(nodo->dato.variable);
            if (valor) {
                return *valor;
            } else {
                char error_msg[256];
                sprintf(error_msg, "Variable '%s' no definida", nodo->dato.variable);
                yyerror(error_msg);
                return resultado;
            }
        }
            
        case NODE_SUMA: {
            Complex izq = evaluar_nodo(nodo->dato.binario.izq);
            Complex der = evaluar_nodo(nodo->dato.binario.der);
            resultado.real = izq.real + der.real;
            resultado.imag = izq.imag + der.imag;
            return resultado;
        }
            
        case NODE_RESTA: {
            Complex izq = evaluar_nodo(nodo->dato.binario.izq);
            Complex der = evaluar_nodo(nodo->dato.binario.der);
            resultado.real = izq.real - der.real;
            resultado.imag = izq.imag - der.imag;
            return resultado;
        }
            
        case NODE_MULT: {
            Complex izq = evaluar_nodo(nodo->dato.binario.izq);
            Complex der = evaluar_nodo(nodo->dato.binario.der);
            resultado.real = izq.real * der.real - izq.imag * der.imag;
            resultado.imag = izq.real * der.imag + izq.imag * der.real;
            return resultado;
        }
            
        case NODE_DIV: {
            Complex izq = evaluar_nodo(nodo->dato.binario.izq);
            Complex der = evaluar_nodo(nodo->dato.binario.der);
            double divisor = der.real * der.real + der.imag * der.imag;
            if (divisor == 0) {
                yyerror("División por cero");
                return resultado;
            }
            resultado.real = (izq.real * der.real + izq.imag * der.imag) / divisor;
            resultado.imag = (izq.imag * der.real - izq.real * der.imag) / divisor;
            return resultado;
        }
            
        case NODE_NEG: {
            Complex val = evaluar_nodo(nodo->dato.unario);
            resultado.real = -val.real;
            resultado.imag = -val.imag;
            return resultado;
        }
    }
    
    return resultado;
}

void liberar_nodo(Nodo *nodo) {
    if (!nodo) return;
    
    switch (nodo->tipo) {
        case NODE_NUMERO:
            break;
        case NODE_VARIABLE:
            free(nodo->dato.variable);
            break;
        case NODE_SUMA:
        case NODE_RESTA:
        case NODE_MULT:
        case NODE_DIV:
            liberar_nodo(nodo->dato.binario.izq);
            liberar_nodo(nodo->dato.binario.der);
            break;
        case NODE_NEG:
            liberar_nodo(nodo->dato.unario);
            break;
    }
    
    if (nodo->expresion_str) {
        free(nodo->expresion_str);
    }
    free(nodo);
}

/* === FUNCIONES DE TABLA DE SÍMBOLOS === */

void agregar_simbolo(const char *nombre, Complex valor) {
    for (int i = 0; i < num_simbolos; i++) {
        if (strcmp(tabla_simbolos[i].nombre, nombre) == 0) {
            tabla_simbolos[i].valor = valor;
            return;
        }
    }
    
    if (num_simbolos < MAX_SYMBOLS) {
        tabla_simbolos[num_simbolos].nombre = strdup(nombre);
        tabla_simbolos[num_simbolos].valor = valor;
        num_simbolos++;
    } else {
        yyerror("Tabla de símbolos llena");
    }
}

Complex* buscar_simbolo(const char *nombre) {
    for (int i = 0; i < num_simbolos; i++) {
        if (strcmp(tabla_simbolos[i].nombre, nombre) == 0) {
            return &tabla_simbolos[i].valor;
        }
    }
    return NULL;
}

void limpiar_tabla_simbolos() {
    for (int i = 0; i < num_simbolos; i++) {
        free(tabla_simbolos[i].nombre);
    }
    num_simbolos = 0;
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

/* === FUNCIONES DE IMPRESIÓN === */

void print_binaria(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    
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
    fprintf(out, "(%.6g,%.6g)", c.real, c.imag);
}

void print_polar(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    double r = complejo_modulo(c);
    double theta = complejo_argumento(c);
    double theta_grados = radianes_a_grados(theta);
    fprintf(out, "%.6g∠%.6g°", r, theta_grados);
}

void print_exponencial(Complex c) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    double r = complejo_modulo(c);
    double theta = complejo_argumento(c);
    fprintf(out, "%.6g*e^(%.6gi)", r, theta);
}

void print_complex(Complex c, Formato formato, const char *expr_str) {
    FILE *out = archivo_salida ? archivo_salida : stdout;
    
    fprintf(out, "%s = ", expr_str);
    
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
    fprintf(stderr, "  Binaria: a+bi, a-bi, bi, i\n");
    fprintf(stderr, "  Cartesiana: (a,b)\n");
    fprintf(stderr, "  Polar: r∠θ (θ en grados)\n");
    fprintf(stderr, "  Exponencial: r*e^(θi) (θ en radianes)\n");
    fprintf(stderr, "\nFlags por línea:\n");
    fprintf(stderr, "  :b  Binaria  :c  Cartesiana  :p  Polar  :e  Exponencial\n");
    fprintf(stderr, "\nCláusula WHERE (NUEVA SINTAXIS):\n");
    fprintf(stderr, "  expresion where var1=valor1 var2=valor2\n");
    fprintf(stderr, "\nEjemplos:\n");
    fprintf(stderr, "  3+4i * 5-2i\n");
    fprintf(stderr, "  x+y where x=5+1i y=2i :p\n");
    fprintf(stderr, "  a-b+3i where a=10+i b=a+a :c\n");
}

int main(int argc, char **argv) {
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
        printf("Formato de salida: ");
        switch (formato_salida_defecto) {
            case FMT_BINARIA: printf("Binaria (a+bi)\n"); break;
            case FMT_CARTESIANA: printf("Cartesiana (a,b)\n"); break;
            case FMT_POLAR: printf("Polar (r∠θ)\n"); break;
            case FMT_EXPONENCIAL: printf("Exponencial (r*e^(θi))\n"); break;
        }
        printf("Sintaxis: expresion where var1=val1 var2=val2\n\n");
    }
    
    yyparse();
    
    if (archivo_entrada) fclose(archivo_entrada);
    if (archivo_salida) fclose(archivo_salida);
    
    return 0;
}