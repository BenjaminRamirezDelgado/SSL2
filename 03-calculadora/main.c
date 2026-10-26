#include"Parser.h"
#include"Scanner.h"


#include <stdio.h>
#include "Scanner.h"

int main(void) {
    token_t *token;

    do {
        token = getNextToken();

        switch (token->type) {
            case MULTIPLY:
                printf("MULTIPLY (*)\n");
                break;

            case PLUS:
                printf("PLUS (+)\n");
                break;

            case NEWLINE:
                printf("NEWLINE\n");
                break;

            case END_OF_INPUT:
                printf("END_OF_INPUT\n");
                break;

            case IDENTIFIER:
                printf("IDENTIFIER (%c)\n", token->identifier);
                break;

            case NUMBER:
                printf("NUMBER (%u)\n", (unsigned int) token->int_value);
                break;

            case ERROR:
                printf("ERROR\n");
                break;

            default:
                printf("TOKEN DESCONOCIDO\n");
                break;
        }

        int fin = token->type == END_OF_INPUT || token->type == ERROR;

        token_destroy(token); /* Si tu TAD ofrece esta función. */

        if (fin)
            break;

    } while (1);

    return 0;
}
