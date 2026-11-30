
#include "Scanner.h"
#include "Main.h"

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define BYTE1 0xE2
#define BYTE2 0x9A

bool isAlpha(int c) {
    return c >= 'A' && c <= 'Z';
}

bool isOperator(int c) {
    return c == '+' || c == '*';
}

bool isDieByte(int c) {
    return c >= 0x80 && c <= 0x85;
}

token_t *token_create(token_type type) {
    token_t* new_token = malloc(sizeof(token_t));
    new_token->type=type;
    return new_token;
}

void token_destruct(token_t *token) {
    free(token);
}

bool isSecondDie(int c) {
    return c >= 0x80 && c <= 0x82;
}





token_t *getNextToken(void) {

    int c;
    int primero;
    int segundo;
    int digito;

    uint32_t currentValue = 0;

    token_t *new_token;

    goto q0;

q0:
    c = getchar();

    if (c == EOF)
        return token_create(END_OF_INPUT);

    if (c == ' ' || c == '\t')
        goto q0;

    if (c == '\n')
        return token_create(NEWLINE);

    if (isAlpha(c) || isOperator(c) || c == '=')
        goto q1;

    if (c == BYTE1)
        goto q21;

    if (c == '0')
        goto q31;

    goto qe;

q1:
    switch (c) {
        case '+':
            return token_create(PLUS);

        case '*':
            return token_create(MULTIPLY);

        case '=':
            return token_create(ASSIGN);

        default:
            new_token = token_create(IDENTIFIER);
            new_token->identificador = c;
            return new_token;
    }

q21:
    c = getchar();

    if (c == BYTE2)
        goto q22;

    goto qe;

q22:
    c = getchar();

    if (c == 0x85) {
        primero = 6;
        goto q23;
    }

    goto qe;

q23:
    c = getchar();

    if (c == BYTE1)
        goto q24;

    goto qe;

q24:
    c = getchar();

    if (c == BYTE2)
        goto q25;

    goto qe;

q25:
    c = getchar();

    if (isSecondDie(c)) {
        segundo = c - 0x7F;
        digito = primero + segundo;

        if (currentValue > (UINT32_MAX - digito) / 10)
            goto qe;

        currentValue = currentValue * 10 + digito;
        goto q26;
    }

    goto qe;

q31:
    primero = 0;
    c = getchar();

    if (c == BYTE1)
        goto q32;

    if (c == '0') {
        segundo = 0;
        digito = primero + segundo;

        currentValue = currentValue * 10 + digito;
        goto q26;
    }

    goto qe;

q32:
    c = getchar();

    if (c == BYTE2)
        goto q33;

    goto qe;

q33:
    c = getchar();

    if (isDieByte(c)) {
        segundo = c - 0x7F;
        digito = primero + segundo;

        if (currentValue > (UINT32_MAX - digito) / 10)
            goto qe;

        currentValue = currentValue * 10 + digito;
        goto q26;
    }

    goto qe;

q26:
    c = getchar();

    if (c == EOF) {
        new_token = token_create(NUMBER);
        new_token->value = currentValue;
        return new_token;
    }

    if (c == BYTE1)
        goto q21;

    if (c == '0')
        goto q31;

    if (c == ' ' || c == '\t') {
        new_token = token_create(NUMBER);
        new_token->value = currentValue;
        return new_token;
    }

    if (c == '\n' || isAlpha(c) || isOperator(c) || c == '=') {
        ungetc(c, stdin);

        new_token = token_create(NUMBER);
        new_token->value = currentValue;
        return new_token;
    }

    goto qe;

qe:
    return token_create(ERROR);
}
