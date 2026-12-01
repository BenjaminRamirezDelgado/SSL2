#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <inttypes.h>

#ifndef MAIN_H
#define MAIN_H

typedef enum{
NUMBER,
IDENTIFIER,
PLUS,
MULTIPLY,
ASSIGN,
NEWLINE,
END_OF_INPUT,
ERROR
}token_type;


typedef struct {
token_type type;
uint32_t value;
char identificador;
}token_t;

void token_destruct(token_t* token);
token_t* token_create(token_type type);


#endif