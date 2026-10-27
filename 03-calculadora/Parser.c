#include "Parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include "Scanner.h"

#define MAX_IDS   64     /* identificadores por termino */
#define MAX_EXPR  1024   /* largo maximo de los terminos simbolicos */
#define MAX_TXT   160    /* texto de un termino simbolico */

token_t* token_create(){
    token_t* new_token = malloc(sizeof(token_t));
    return new_token;
}

void token_destroy(token_t* token){
    free(token);
}

static token_t *actual = NULL;

/* ---------------- Errores ---------------- */

static bool errorSintactico(const char *mensaje) {
    if (actual->type == ERROR)
        fprintf(stderr, "Error lexico: entrada invalida\n");
    else
        fprintf(stderr, "Error sintactico: %s\n", mensaje);
    return false;
}

static bool errorSemantico(const char *mensaje) {
    fprintf(stderr, "Error semantico: %s\n", mensaje);
    return false;
}

static bool desbordamiento(void) {
    return errorSemantico("desbordamiento de uint32_t");
}

/* ---------------- Operaciones con deteccion de desbordamiento ---------------- */

static bool multiplicar(uint32_t a, uint32_t b, uint32_t *resultado) {
    if (a != 0 && b > UINT32_MAX / a)
        return false;
    *resultado = a * b;
    return true;
}

static bool sumar(uint32_t a, uint32_t b, uint32_t *resultado) {
    if (a > UINT32_MAX - b)
        return false;
    *resultado = a + b;
    return true;
}

/* ---------------- Termino ---------------- */

typedef struct {
    bool     tieneNumero;
    uint32_t producto;     /* producto de los factores numericos */
    char     ids[MAX_IDS]; /* identificadores en orden de aparicion */
    int      nIds;
} termino_t;

/* Un termino es numerico si solo tiene numeros o si su producto es 0. */
static bool terminoEsNumerico(const termino_t *t) {
    return t->nIds == 0 || (t->tieneNumero && t->producto == 0);
}

/* ---------------- Expresion ---------------- */

typedef struct {
    bool     hayNumero;
    uint32_t suma;              /* suma de todos los sumandos numericos */
    char     texto[MAX_EXPR];   /* terminos simbolicos separados por '+' */
    int      largo;
} expr_t;

static bool agregarTermino(expr_t *e, const termino_t *t) {
    /* Sumando numerico: se acumula en el total. */
    if (terminoEsNumerico(t)) {
        uint32_t valor = (t->tieneNumero && t->producto == 0) ? 0 : t->producto;

        if (!e->hayNumero) {
            e->hayNumero = true;
            e->suma = valor;
        } else if (!sumar(e->suma, valor, &e->suma)) {
            return desbordamiento();
        }
        return true;
    }

    /* Termino simbolico: "producto*A*B" o "A*B" */
    char tmp[MAX_TXT];
    int k = 0;

    if (t->tieneNumero)
        k += sprintf(tmp, "%" PRIu32, t->producto);

    for (int i = 0; i < t->nIds; i++)
        k += sprintf(tmp + k, "%s%c", k ? "*" : "", t->ids[i]);

    if (e->largo + k + 2 >= MAX_EXPR)
        return errorSemantico("expresion demasiado larga");

    if (e->largo > 0)
        e->texto[e->largo++] = '+';

    memcpy(e->texto + e->largo, tmp, (size_t) k + 1);
    e->largo += k;
    return true;
}

static void imprimirExpresion(const expr_t *e) {
    /* Un cero se omite si hay terminos simbolicos (00+A -> A). */
    bool imprimeNumero = e->hayNumero && (e->suma != 0 || e->largo == 0);

    if (imprimeNumero)
        printf("%" PRIu32, e->suma);

    if (e->largo > 0)
        printf("%s%s", imprimeNumero ? "+" : "", e->texto);

    putchar('\n');
}

/* ---------------- Parser ---------------- */

static void avanzar(void) {
    token_t *anterior = actual;
    actual = getNextToken();
    token_destroy(anterior);
}

/* factor:
         NUMBER
         IDENTIFIER
*/
static bool factor(termino_t *t) {
    if (actual->type == NUMBER) {
        uint32_t v = (uint32_t) actual->int_value;

        if (!t->tieneNumero) {
            t->tieneNumero = true;
            t->producto = v;
        } else if (!multiplicar(t->producto, v, &t->producto)) {
            return desbordamiento();
        }

        avanzar();
        return true;
    }

    if (actual->type == IDENTIFIER) {
        if (t->nIds >= MAX_IDS)
            return errorSemantico("termino demasiado largo");

        t->ids[t->nIds++] = (char) actual->identifier;
        avanzar();
        return true;
    }

    return errorSintactico("se esperaba un numero o un identificador");
}

/* term:
       factor term-tail
   term-tail:
       MULTIPLY factor term-tail
       epsilon
*/
static bool term(expr_t *e) {
    termino_t t = {0};

    if (!factor(&t))
        return false;

    while (actual->type == MULTIPLY) {
        avanzar();

        if (!factor(&t))
            return false;
    }

    return agregarTermino(e, &t);
}

/* expression:
       term expression-tail
   expression-tail:
       PLUS term expression-tail
       epsilon
*/
static bool expression(expr_t *e) {
    if (!term(e))
        return false;

    while (actual->type == PLUS) {
        avanzar();

        if (!term(e))
            return false;
    }

    return true;
}

/* translation-unit:
       EOF
       expression NEWLINE translation-unit
       expression EOF
*/
static bool translationUnit(void) {
    while (actual->type != END_OF_INPUT) {
        expr_t e = {0};

        if (!expression(&e))
            return false;

        if (actual->type == NEWLINE) {
            imprimirExpresion(&e);
            avanzar();
        } else if (actual->type == END_OF_INPUT) {
            imprimirExpresion(&e);
        } else {
            return errorSintactico(
                "se esperaba un salto de linea o el fin de entrada");
        }
    }

    return true;
}

bool parse(void) {
    avanzar();

    bool resultado = translationUnit();

    token_destroy(actual);
    actual = NULL;

    return resultado;
}