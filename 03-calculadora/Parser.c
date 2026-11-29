#include "Parser.h"
#include "Scanner.h"
#include "Main.h"

static token_t* current_token;
static char current_identifier;
static uint32_t symbol_table [26];

bool match(token_type type) {
    if (current_token->type != type)
        return false;

    current_token = getNextToken();
    return true;
}

bool translation_unit(){
    
    if(current_token->type==ERROR) {
        printf("token invalido");
        return false;
    }
    
    if(current_token->type==END_OF_INPUT) return true;
    
    if(!statement()) return false;
   
    if(match(NEWLINE)) return translation_unit();
    if(current_token->type==END_OF_INPUT) return true;
    printf("error de análisis sintáctico");
}


bool statement() {
    if (current_token->type == IDENTIFIER) {
        return statement_identifier_tail();
    }

    if (current_token->type == NUMBER) {
        return term_tail() && expression_tail();
    }

    return false;
}

bool statement_identifier_tail(){
    current_identifier=current_token->identificador;
    match(IDENTIFIER);
    if(match(ASSIGN)){
        if(match(NUMBER)){
            symbol_table[current_identifier-'A']=current_token->value;
            return true;
        }
        printf("error sintactico");
        return false;
    }

    term_tail();

}

bool parse(void) {

    current_token = getNextToken();

    return translation_unit();
}