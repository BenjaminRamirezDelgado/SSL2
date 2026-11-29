#include "Parser.h"
#include "Scanner.h"
#include "Main.h"

static token_t* current_token;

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

bool parse(void) {

    current_token = getNextToken();

    return translation_unit();
}