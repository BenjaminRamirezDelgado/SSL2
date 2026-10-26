#include "Scanner.h"

token_t* getNextToken(){
token_t* new_token= token_create();
int c = getchar();
goto INICIO;
INICIO:
    if(c=='*') {new_token->type=MULTIPLY;goto FIN;}
    if(c=='+') {new_token->type=PLUS;goto FIN;}
    if(c=='\n') {new_token->type=NEWLINE;goto FIN;}
    if(c==EOF) {new_token->type=END_OF_INPUT;goto FIN;}

    if(c==' '||c=='\t'){
    c=getchar();
    goto INICIO;
    }
    if(c>='A' && c<='Z'){
        new_token->identifier=c;
        new_token->type=IDENTIFIER;
        goto FIN;
    }
       if(c=='0' || c==0xE2) goto NUMBER; //cada simbolo de dado esta representado en unicode con 3 bytes. los dos primeros siempre son 0xE2 y 0x9A
       
NUMBER:
    
    
    
  





FIN:
return new_token;
}