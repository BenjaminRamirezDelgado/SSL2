#include <stdio.h>
#include <limits.h>
#include <inttypes.h>
#include <stdbool.h>
#include "SumarDecimalesGetNextDecimal.h"


bool isNonzeroDigit(char c) {
    return c >= '1' && c <= '9';
}

bool isValidDigit(char c) {
    return c >= '0' && c <= '9';
}


bool GetNextDecimal(FILE *s, int *p) {
    char current;
    int numero = 0;
    bool negativo = false;

A:
    if (fread(&current, sizeof(char), 1, s) != 1) {
        return false;
    }

    if (current == '-') {
        negativo = true;
        goto B;
    }

    if (isNonzeroDigit(current)) {
        goto C;
    }

    return false;


B:
    // Después del '-' debe venir un nonzero-digit
    if (fread(&current, sizeof(char), 1, s) != 1) {
        return false;
    }

    if (isNonzeroDigit(current)) {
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

    if (current == '\'') {
        goto D;
    }

    goto FIN;


D:
    // Después de una comilla debe venir obligatoriamente un dígito
    if (fread(&current, sizeof(char), 1, s) != 1) {
        return false;
    }

    if (isValidDigit(current)) {
        goto C;
    }

    return false;


FIN:
    *p = negativo ? -numero : numero;
    return true;
}


int main(void) {
    int suma = 0;
    int current;

    while (GetNextDecimal(stdin, &current)) {

        if ((current > 0 && suma > INT_MAX - current) ||
            (current < 0 && suma < INT_MIN - current)) {

            fprintf(stderr, "Error: overflow\n");
            return 1;
        }

        suma += current;

        printf("current = %d\n", current);
        printf("suma = %d\n", suma);
    }

    return 0;
}