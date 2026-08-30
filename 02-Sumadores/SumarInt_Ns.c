#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(int argc, char* argv[]) {

    int n = atoi(argv[1]);

    int suma = 0;
    int current = 0;

    while (fread(&current, n, 1, stdin) == 1) {

        if (current > 0 && suma > INT_MAX - current) {
            fprintf(stderr, "Error: overflow\n");
            return 1;
        }

        suma += current;

        printf("current = %d\n", current);
        printf("suma = %d\n", suma);
    }

    return 0;
}