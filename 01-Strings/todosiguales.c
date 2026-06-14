#include "String.h"

#include <stdio.h>

int main(int argc, char *argv[])
{
    char **argument = argv + 1;
    char *base;

    if (argc <= 2) {
        printf("1\n");
        return 0;
    }

    base = *argument;

    for (argument = argument + 1; *argument != NULL; argument++)
        if (!AreEqual(base, *argument)) {
            printf("0\n");
            return 0;
        }

    printf("1\n");
    return 0;
}
