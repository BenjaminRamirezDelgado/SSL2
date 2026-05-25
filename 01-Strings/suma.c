#include <stdio.h>

int transformarANumero(char *cadena) {

    int numero;
    // leo cada caracter de ese numero y por cada uno que tenga lo multiplico por 10, por el número actual y al string le saco 1 numero 
    for (numero = 0; *cadena != '\0'; cadena++) {
        numero = numero * 10 + (*cadena - '0');
    }

    return numero;
}

int main(int argc, char *argv[]) {

    int total = 0;

    //recorro cada numero y lo transformo en entero para sumarlo
    for (char **argumentos = argv + 1; *argumentos != NULL; argumentos++)
        total += transformarANumero(*argumentos);

    printf("%d\n", total);

    return 0;
}