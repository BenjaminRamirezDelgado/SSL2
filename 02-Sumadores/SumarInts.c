#include <stdio.h>
#include "SumarInts.h"

int SumarInts(void)
{
    int suma, numero = 0;

    for ( ; fread(&numero, sizeof(int), 1, stdin) == 1; )
    {
        suma += numero;
    }

    return suma;
}

int main (void){

    SumarInts();

    return 0;
}