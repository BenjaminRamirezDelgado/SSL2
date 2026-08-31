#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

int main(int argc, char* argv[]) {

    int n = atoi(argv[1]);

    uint64_t suma = 0;
    uint64_t current = 0;

    if (n <= 0 || n > sizeof(current)) {
        fprintf(stderr, "Error: N invalido o demasiado grande\n");
        return 1;
    }

    while (fread(&current, n, 1, stdin) == 1) {

        if (current > 0 && suma > UINT64_MAX - current) {
            fprintf(stderr, "Error: overflow\n");
            return 1;
        }

        suma += current;

        printf("current = %" PRIu64 "\n", current);
        printf("suma = %" PRIu64 "\n", suma);

        current = 0;
    }

    return 0;
}