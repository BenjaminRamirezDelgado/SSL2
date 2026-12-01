
#include "Parser.h"
#include "Scanner.h"
#include "Main.h"


#define SYMBOL_TABLE_SIZE 26


static uint64_t *symbol_table[SYMBOL_TABLE_SIZE];

static token_t *current_token;



void symbol_table_init(void) {

    for (int i = 0; i < SYMBOL_TABLE_SIZE; i++)
        symbol_table[i] = NULL;
}

void symbol_table_destroy(void) {

    for (int i = 0; i < SYMBOL_TABLE_SIZE; i++) {
        free(symbol_table[i]);
        symbol_table[i] = NULL;
    }
}


bool match(token_type expected) {

    if (current_token->type != expected)
        return false;


    token_destruct(current_token);
    current_token = getNextToken();
        if(current_token->type==ERROR) {
        printf("Se produjo un error lexico, token invalido");
        return false;
    }

    return true;
}


bool translation_unit(void) {

    if (current_token->type == END_OF_INPUT)
        return true;

    if (!statement())
        return false;

    if (current_token->type == NEWLINE) {
        match(NEWLINE);
        return translation_unit();
    }

    if (current_token->type == END_OF_INPUT)
        return true;

    printf("Error sintactico: se esperaba NEWLINE o EOF\n");

    return false;
}



bool statement(void) {

    uint64_t result;

    if (current_token->type == IDENTIFIER)
        return statement_identifier_tail();

    if (current_token->type == NUMBER) {

        result = current_token->value;
        if (!match(NUMBER)) return false;

        if (!term_tail(&result))
            return false;

        if (!expression_tail(&result))
            return false;

        printf("%" PRIu64 "\n", result);

        return true;
    }

    printf("Error sintactico: sentencia invalida\n");

    return false;
}




bool statement_identifier_tail(void) {

    char identifier = current_token->identificador;

    if (!match(IDENTIFIER)) return false;

    int index = identifier - 'A';

    if (current_token->type == ASSIGN) {

        if(!match(ASSIGN))return false;

        if (current_token->type != NUMBER) {
            printf("Error sintactico: se esperaba NUMBER\n");
            return false;
        }

        uint64_t value = current_token->value;

        if(!match(NUMBER))return false;

        if (symbol_table[index] == NULL) {
            symbol_table[index] = malloc(sizeof(uint64_t));
           }

        *symbol_table[index] = value;
        return true;
    }


    if (symbol_table[index] == NULL) {
        printf("Error semantico: identificador no definido\n");
        return false;
    }

    uint64_t result = *symbol_table[index];

    if (!term_tail(&result))
        return false;

    if (!expression_tail(&result))
        return false;

    printf("%" PRIu64 "\n", result);

    return true;
}



bool expression_tail(uint64_t *result) {

    if (current_token->type == PLUS) {

        if(!match(PLUS))return false;

        uint64_t term_result;

        if (!term(&term_result))
            return false;

        /* Control de overflow */

        if (*result > UINT64_MAX - term_result) {
            printf("Error: overflow en suma\n");
            return false;
        }

        *result += term_result;

        return expression_tail(result);
    }

    return true;
}




bool term(uint64_t *result) {

    if (!factor(result))
        return false;

    return term_tail(result);
}




bool term_tail(uint64_t *result) {

    if (current_token->type == MULTIPLY) {

        if(!match(MULTIPLY))return false;

        uint64_t value;

        if (!factor(&value))
            return false;

        /* Control de overflow */

        if (value != 0 && *result > UINT64_MAX / value) {
            printf("Error: overflow en multiplicacion\n");
            return false;
        }

        *result *= value;

        return term_tail(result);
    }

    return true;
}



bool factor(uint64_t *value) {

    if (current_token->type == NUMBER) {

        *value = current_token->value;

        if(!match(NUMBER))return false;

        return true;
    }

    if (current_token->type == IDENTIFIER) {

        char identifier = current_token->identificador;

        if(!match(IDENTIFIER))return false;

        int index = identifier - 'A';

        if (symbol_table[index] == NULL) {
            printf("Error semantico: identificador no definido\n");
            return false;
        }

        *value = *symbol_table[index];

        return true;
    }

    printf("Error sintactico: se esperaba NUMBER o IDENTIFIER\n");

    return false;
}



bool parse(void) {

    symbol_table_init();

    current_token = getNextToken();

    bool success = translation_unit();

    token_destruct(current_token);
    current_token = NULL;

    symbol_table_destroy();

    return success;
}
