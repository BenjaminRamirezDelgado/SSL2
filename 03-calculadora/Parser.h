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
}token;








#endif