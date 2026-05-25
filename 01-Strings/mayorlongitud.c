#include <stdio.h>

int longitud(char *cadenaDeCaracteres) {
    int cantidad;
    for (cantidad = 0; *cadenaDeCaracteres != '\0'; cadenaDeCaracteres++)
        cantidad++;

    return cantidad;
}

int main(int argc, char *argv[]) {

    char *mayorLongitud = argv[1];

    for (char **argumentos = argv + 2; *argumentos != NULL; argumentos++)
        if (longitud(*argumentos) > longitud(mayorLongitud))
            mayorLongitud = *argumentos;

    printf("%s\n", mayorLongitud);

    return 0;
}