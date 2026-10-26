#include "Scanner.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* Lee un simbolo: '0' o un dado Unicode.
   Devuelve su valor entre 0 y 6. */
static bool leerSimbolo(int primerByte, int *simbolo) {
    if (primerByte == '0') {
        *simbolo = 0;
        return true;
    }

    if (primerByte != 0xE2)
        return false;

    int segundoByte = getchar();
    int tercerByte = getchar();

    if (segundoByte != 0x9A)
        return false;

    if (tercerByte < 0x80 || tercerByte > 0x85)
        return false;

    *simbolo = tercerByte - 0x7F;
    return true;
}

token_t* getNextToken() {
    token_t* new_token = token_create();
    int c = getchar();

    uint32_t value = 0;
    int primero, segundo, digit;

    goto INICIO;

INICIO:
    if (c == '*') {
        new_token->type = MULTIPLY;
        goto FIN;
    }

    if (c == '+') {
        new_token->type = PLUS;
        goto FIN;
    }

    if (c == '\n') {
        new_token->type = NEWLINE;
        goto FIN;
    }

    if (c == EOF) {
        new_token->type = END_OF_INPUT;
        goto FIN;
    }

    if (c == ' ' || c == '\t') {
        c = getchar();
        goto INICIO;
    }

    if (c >= 'A' && c <= 'Z') {
        new_token->identifier = c;
        new_token->type = IDENTIFIER;
        goto FIN;
    }

    if (c == '0' || c == 0xE2)
        goto NUMBER;

    new_token->type = ERROR;
    goto FIN;

NUMBER:
    value = 0;

    while (true) {
        /* Primer simbolo del par */
        if (!leerSimbolo(c, &primero)) {
            new_token->type = ERROR;
            goto FIN;
        }

        /* Segundo simbolo del par */
        c = getchar();

        if (c != '0' && c != 0xE2) {
            new_token->type = ERROR;
            goto FIN;
        }

        if (!leerSimbolo(c, &segundo)) {
            new_token->type = ERROR;
            goto FIN;
        }

        /* Convertir el par en un digito decimal */
        if (primero == 0) {
            digit = segundo;
        } else if (primero == 6 && segundo >= 1 && segundo <= 3) {
            digit = 6 + segundo;
        } else {
            new_token->type = ERROR;
            goto FIN;
        }

        /* Comprobar overflow antes de acumular */
        if (value > (UINT32_MAX - (uint32_t) digit) / 10) {
            new_token->type = ERROR;
            goto FIN;
        }

        value = value * 10 + (uint32_t) digit;

        /* Leer el comienzo del siguiente simbolo */
        c = getchar();

        if (c != '0' && c != 0xE2) {
            if (c != EOF)
                ungetc(c, stdin);

            new_token->int_value = value;
            new_token->type = NUMBER;
            goto FIN;
        }
    }

FIN:
    return new_token;
}