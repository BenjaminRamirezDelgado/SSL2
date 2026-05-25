#include <stdio.h>

int sonIguales(char *primerElemento, char *segundoElemento) {

    char *punteroPrimero;
    char *punteroSegundo;

    for (punteroPrimero = primerElemento, punteroSegundo =segundoElemento; *punteroPrimero != '\0' && *punteroSegundo != '\0'; punteroPrimero++, punteroSegundo++)
        if (*punteroPrimero != *punteroSegundo)
            return 0;

    return 1;
}

int main(int argc, char *argv[]) {

    char *argumentoBase = argv[1];

    //tomo el primer argumento como base, para comparar con el resto, ya que todos deben ser iguales.
    // el primero que no coincida con el primer argumento ya devuelvo 0
    for (char **argumentos = argv + 2; *argumentos != NULL; argumentos++) {
        if (!sonIguales(argumentoBase, *argumentos)) {
            printf("0");
            return 0;
        }
    }
    printf("1");
    return 0;
}