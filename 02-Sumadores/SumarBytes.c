#include <stdio.h>
#include "SumarBytes.h"

int SumarBytes(void)
{
    int suma,c = 0;
    for(;(c = getchar()) != EOF;) suma += c;
    return suma;
}
int main (void){

    SumarBytes();
    return 0;
}