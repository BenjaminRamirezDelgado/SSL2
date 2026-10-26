#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <stdbool.h>

#ifndef PARSER_H
#define PARSER_H

typedef enum{
NUMBER,
IDENTIFIER,
PLUS,
MULTIPLY,
NEWLINE,
END_OF_INPUT,
ERROR
}tokenType;

typedef struct 
{
    tokenType type;
    uint32_t int_value;
    char identifier;
}token_t ;

/*typedef struct  {
token_t* token;
node_t* r_node;
node_t* l_lode;
}node_t;*/



/* Funciones para crear y liberar tokens y nodos */
token_t* token_create(); //devuelve un puntero a token que debe ser liberado
void token_destroy(token_t* token);
bool parse(void);


#endif