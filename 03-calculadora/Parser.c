#include "Parser.h"
#include <stdlib.h>
#include "Scanner.h"
#include <stdio.h>



token_t* token_create(){
    token_t* new_token = malloc(sizeof(token_t));
    return new_token;
}
 void token_destroy(token_t* token){
        free(token);
 }
 
static token_t *actual = NULL;

/* Avanza al siguiente token y libera el anterior. */
static void avanzar(void) {
    token_t *anterior = actual;
    actual = getNextToken();
    token_destroy(anterior);
}

static bool errorSintactico(const char *mensaje) {
    fprintf(stderr, "Error sintactico: %s\n", mensaje);
    return false;
}

/* factor ::= NUMBER | IDENTIFIER */
static bool factor(void) {
    if (actual->type == NUMBER ||
        actual->type == IDENTIFIER) {
        avanzar();
        return true;
    }

    return errorSintactico(
        "se esperaba un numero o un identificador"
    );
}

/* term-tail ::= "*" factor term-tail | epsilon */
static bool termTail(void) {
    while (actual->type == MULTIPLY) {
        avanzar();

        if (!factor())
            return false;
    }

    return true;
}

/* term ::= factor term-tail */
static bool term(void) {
    if (!factor())
        return false;

    return termTail();
}

/* expression-tail ::= "+" term expression-tail | epsilon */
static bool expressionTail(void) {
    while (actual->type == PLUS) {
        avanzar();

        if (!term())
            return false;
    }

    return true;
}

/* expression ::= term expression-tail */
static bool expression(void) {
    if (!term())
        return false;

    return expressionTail();
}

/*
translation-unit ::=
      expression NEWLINE translation-unit
    | expression EOF
    | EOF
*/
static bool translationUnit(void) {
    if (actual->type == END_OF_INPUT)
        return true;

    if (!expression())
        return false;

    if (actual->type == NEWLINE) {
        printf("Expresion valida\n");
        avanzar();
        return translationUnit();
    }

    if (actual->type == END_OF_INPUT) {
        printf("Expresion valida\n");
        return true;
    }

    return errorSintactico(
        "se esperaba un salto de linea o el fin de entrada"
    );
}

bool parse(void) {
    avanzar();

    bool resultado = translationUnit();

    free(actual);
    actual = NULL;

    return resultado;
}




