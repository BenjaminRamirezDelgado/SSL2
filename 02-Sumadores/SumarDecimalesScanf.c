#include <stdio.h>
#include <limits.h>
#include <inttypes.h>

int main(void) {
    int suma = 0;
    int current;

    while (scanf("%d", &current) == 1) {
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

