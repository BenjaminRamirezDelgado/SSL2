#include <stdio.h>

int longitud(char *cadena) {
    int cantidadDeLetras;

    for (cantidadDeLetras = 0; *cadena != '\0'; cadena++) 
        cantidadDeLetras++;

    return cantidadDeLetras;
}

int main(int argc, char *argv[]) {

    // Con char **argumentos serán los strings formados como cadena de caracteres por lo apuntado por *argv 
    //que es una cadena de caracteres. Esta lista se reccore mientras argumentos sea distinto de NULL
    for (char **argumentos = argv + 1; *argumentos != NULL; argumentos++) 
        printf("%d\n", longitud(*argumentos));

    return 0;
}