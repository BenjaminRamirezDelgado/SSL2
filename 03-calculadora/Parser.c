#include "Parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include "Scanner.h"

#define MAX_IDS 64
#define MAX_EXPR 1024
#define MAX_TXT 160

token_t *token_create(void)
{
    return malloc(sizeof(token_t));
}

void token_destroy(token_t *token)
{
    free(token);
}

static token_t *actual = NULL;

/* ---------------- Errores ---------------- */

static bool errorSintactico(const char *mensaje)
{
    if (actual->type == ERROR)
        fprintf(stderr, "Error lexico: entrada invalida\n");
    else
        fprintf(stderr, "Error sintactico: %s\n", mensaje);

    return false;
}

static bool errorSemantico(const char *mensaje)
{
    fprintf(stderr, "Error semantico: %s\n", mensaje);
    return false;
}

static bool desbordamiento(void)
{
    return errorSemantico("desbordamiento de uint32_t");
}

/* ---------------- Operaciones numericas ---------------- */

static bool multiplicar(uint32_t a, uint32_t b,
                        uint32_t *resultado)
{
    if (a != 0 && b > UINT32_MAX / a)
        return false;

    *resultado = a * b;
    return true;
}

static bool sumar(uint32_t a, uint32_t b,
                  uint32_t *resultado)
{
    if (a > UINT32_MAX - b)
        return false;

    *resultado = a + b;
    return true;
}

/* ---------------- Termino ---------------- */

typedef struct
{
    bool tieneNumero;
    uint32_t producto;
    char ids[MAX_IDS];
    int nIds;
} termino_t;

static bool terminoEsNumerico(const termino_t *t)
{
    return t->nIds == 0 ||
           (t->tieneNumero && t->producto == 0);
}

/* ---------------- Expresion ---------------- */

typedef struct
{
    bool hayNumero;
    uint32_t suma;
    char texto[MAX_EXPR];
    int largo;
} expr_t;

/* Agrega un identificador al texto del termino. */
static bool agregarIdentificadores(const termino_t *t,int i,char *tmp,
int *k)
{
    if (i >= t->nIds)
        return true;

    int escritos = sprintf(
        tmp + *k,
        "%s%c",
        *k ? "*" : "",
        t->ids[i]);

    *k += escritos;

    return agregarIdentificadores(t, i + 1, tmp, k);
}

static bool agregarTermino(expr_t *e, const termino_t *t)
{
    if (terminoEsNumerico(t))
    {
        uint32_t valor = t->tieneNumero ? t->producto : 0;

        if (!e->hayNumero)
        {
            e->hayNumero = true;
            e->suma = valor;
        }
        else if (!sumar(e->suma, valor, &e->suma))
        {
            return desbordamiento();
        }

        return true;
    }

    char tmp[MAX_TXT];
    int k = 0;

    if (t->tieneNumero)
        k += sprintf(tmp, "%" PRIu32, t->producto);

    if (!agregarIdentificadores(t, 0, tmp, &k))
        return false;

    if (e->largo + k + 2 >= MAX_EXPR)
        return errorSemantico("expresion demasiado larga");

    if (e->largo > 0)
        e->texto[e->largo++] = '+';

    memcpy(e->texto + e->largo, tmp, (size_t)k + 1);
    e->largo += k;

    return true;
}

static void imprimirExpresion(const expr_t *e)
{
    bool imprimeNumero =
        e->hayNumero && (e->suma != 0 || e->largo == 0);

    if (imprimeNumero)
        printf("%" PRIu32, e->suma);

    if (e->largo > 0)
        printf("%s%s", imprimeNumero ? "+" : "", e->texto);

    putchar('\n');
}

/* ---------------- Avance del scanner ---------------- */

static void avanzar(void)
{
    token_t *anterior = actual;
    actual = getNextToken();
    token_destroy(anterior);
}

/* ---------------- Parser ---------------- */

/*
 * factor:
 *     NUMBER
 *     IDENTIFIER
 */
static bool factor(termino_t *t)
{
    if (actual->type == NUMBER)                           //si es numero, lo guarda en la productoria
    {
        uint32_t v = (uint32_t)actual->int_value;

        if (!t->tieneNumero)                              //si el termino_t aun no tiene numero, lo almacena y cambia su estado (tiene numero=true)
        {
            t->tieneNumero = true;
            t->producto = v;
        }
        else if (!multiplicar(t->producto, v, &t->producto)) // si el termino ya tiene numero, agrega el token a la productoria
        {
            return desbordamiento();                         // entra por aca si desborda el resultado
        }

        avanzar();                                           //en este punto, necesita consumir un nuevo token
        return true;
    }

    if (actual->type == IDENTIFIER)
    {
        if (t->nIds >= MAX_IDS)
            return errorSemantico("termino demasiado largo");

        t->ids[t->nIds++] = (char)actual->identifier;

        avanzar();
        return true;
    }

    return errorSintactico(
        "se esperaba un numero o un identificador");
}

/*
 * term:
 *     factor termTail
 *
 * termTail:
 *     MULTIPLY factor termTail
 *     epsilon
 */

static bool termTail(termino_t *t)
{
    if (actual->type != MULTIPLY)
        return true;

    avanzar();

    if (!factor(t))
        return false;

    return termTail(t);
}

static bool term(expr_t *e)
{
    termino_t t = {0};

    if (!factor(&t))
        return false;

    if (!termTail(&t))
        return false;

    return agregarTermino(e, &t);
}

/*
 * expression:
 *     term expressionTail
 *
 * expressionTail:
 *     PLUS term expressionTail
 *     epsilon
 */

static bool expressionTail(expr_t *e)
{
    if (actual->type != PLUS)
        return true;

    avanzar();

    if (!term(e))
        return false;

    return expressionTail(e);
}

static bool expression(expr_t *e)
{
    if (!term(e))
        return false;

    return expressionTail(e);
}

/*
 * translationUnit:
 *     EOF
 *     expression NEWLINE translationUnit
 *     expression EOF
 */

static bool translationUnit(void)
{
    if (actual->type == END_OF_INPUT)
        return true;

    expr_t e = {0};

    if (!expression(&e))
        return false;

    if (actual->type == NEWLINE)
    {
        imprimirExpresion(&e);
        avanzar();

        return translationUnit();
    }

    if (actual->type == END_OF_INPUT)
    {
        imprimirExpresion(&e);
        return true;
    }

    return errorSintactico(
        "se esperaba un salto de linea o el fin de entrada");
}

bool parse(void)
{
    avanzar();

    bool resultado = translationUnit();

    token_destroy(actual);
    actual = NULL;

    return resultado;
}