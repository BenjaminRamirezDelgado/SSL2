#include "Scanner.h"

//EN UTF-8 
/*
    Primer byte: 0xE2

    Segundo byte: 0x9A

    Tercer byte: varía entre 0x80 y 0x85

    ⚀ (Dado 1): 0xE2 0x9A 0x80

    ⚁ (Dado 2): 0xE2 0x9A 0x81

    ⚂ (Dado 3): 0xE2 0x9A 0x82

    ⚃ (Dado 4): 0xE2 0x9A 0x83

    ⚄ (Dado 5): 0xE2 0x9A 0x84

    ⚅ (Dado 6): 0xE2 0x9A 0x85
*/

token_t* getNextToken(){
token_t* new_token= token_create();
int c = getchar();
int i=0;
int buffer [100];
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
    
    new_token->type = ERROR;
    goto FIN;

NUMBER:   //cada numero esta representado por una serie de digitos. cada digito es un par de simbolos que pueden ser de dos tipos: '0' o dado (⚀,⚁,⚂,⚃,⚄,⚅) 
    while (c == '0' || c == 0xE2) {
            int s1 = -1;
            if (c == '0') {
                s1 = 0;
            } else if (c == 0xE2) {
                int c2 = getchar();
                int c3 = getchar();
                if (c2 == 0x9A && c3 >= 0x80 && c3 <= 0x85) {
                    s1 = (c3 - 0x80 + 1);
                } else {
                    new_token->type = ERROR;
                    goto FIN;
                }
            }

            int c_next = getchar();
            int s2 = -1;
            if (c_next == '0') {
                s2 = 0;
            } else if (c_next == 0xE2) {
                int c2 = getchar();
                int c3 = getchar();
                if (c2 == 0x9A && c3 >= 0x80 && c3 <= 0x85) {
                    s2 = (c3 - 0x80 + 1);
                } else {
                    new_token->type = ERROR;
                    goto FIN;
                }
            } else {
                new_token->type = ERROR;
                goto FIN;
            }

            int digito = -1;
            if (s1 == 0) {
                if (s2 == 0) digito = 0;
                else if (s2 >= 1 && s2 <= 6) digito = s2;
            } else if (s1 == 6) {
                if (s2 >= 1 && s2 <= 3) digito = 6 + s2;
            }

            if (digito == -1) {
                new_token->type = ERROR;
                goto FIN;
            }

            buffer[i++] = digito;
            c = getchar();
        }

        if (c != EOF) {
            ungetc(c, stdin);
        }

        if (i == 0) {
            new_token->type = ERROR;
            goto FIN;
        }

        uint32_t val = 0;
        for (int k = 0; k < i; k++) {
            if (val > (uint32_t)(INT_MAX - buffer[k]) / 10) {
                new_token->type = ERROR;
                goto FIN;
            }
            val = val * 10 + buffer[k];
        }

        new_token->type = NUMBER;
        new_token->int_value = val;

    FIN:
    return new_token;
}