#include "Main.h"

#ifndef PARSER_H
#define PARSER_H


bool parse(void);

bool translation_unit(void);
bool statement(void);
bool statement_identifier_tail(void);

bool expression_tail(uint64_t *result);
bool term(uint64_t *result);
bool term_tail(uint64_t *result);
bool factor(uint64_t *result);


#endif