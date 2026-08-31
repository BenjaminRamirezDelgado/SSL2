#include <stdio.h>
#include <limits.h>
#include <inttypes.h>
#include <stdbool.h>
#include "SumarDecimalesGetNextDecimal.h"


bool isValidDigit(char c) {
    return c >= '0' && c <= '9';
}


bool GetNextDecimal(FILE *s, int *p) {
    char current;
    int numero = 0;
    int signo = 1;

A:
    if (fread(&current, sizeof(char), 1, s) != 1) {
        return false;
    }

    if (current == '-') {
        signo = -1;
        goto B;
    }

    if (isValidDigit(current)) {
        goto C;
    }

    return false;


B:
    if (fread(&current, sizeof(char), 1, s) != 1) {
        return false;
    }

    if (isValidDigit(current)) {
        goto C;
    }

    return false;


C:
    numero = numero * 10 + (current - '0');

    if (fread(&current, sizeof(char), 1, s) != 1) {
        goto FIN;
    }

    if (isValidDigit(current)) {
        goto C;
    }

FIN:
    if (signo == -1) {
        *p = -numero;
    } else {
        *p = numero;
    }

    return true;
}


int main(void) {
    int suma = 0;
    int current;

    while (GetNextDecimal(stdin, &current)) {
        if((current > 0 && suma > INT_MAX - current) || (current < 0 && suma < INT_MIN - current) ){
            fprintf(stderr, "Error: overflow\n");
            return 1;

        }
        suma += current;

        printf("current = %d\n", current);
        printf("suma = %d\n", suma);
    }

    return 0;
}