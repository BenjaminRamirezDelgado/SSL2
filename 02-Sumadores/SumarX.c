#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include "SumarX.h"



bool getNextX(FILE *s, int *p) {
    unsigned char b1, b2, b3;

    if (fread(&b1, 1, 1, s) != 1)
        return false;

    if (b1 != 0xE2)
        return false;

    if (fread(&b2, 1, 1, s) != 1)
        return false;

    if (b2 != 0x9A)
        return false;

    if (fread(&b3, 1, 1, s) != 1)
        return false;

    switch (b3) {
        case 0x80:
            *p = 1;
            return true;

        case 0x81:
            *p = 2;
            return true;

        case 0x82:
            *p = 3;
            return true;

        case 0x83:
            *p = 4;
            return true;

        case 0x84:
            *p = 5;
            return true;

        case 0x85:
            *p = 6;
            return true;

        default:
            return false;
    }
}


int main(void) {
    int suma = 0;
    int current;

    while (getNextX(stdin, &current)) {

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