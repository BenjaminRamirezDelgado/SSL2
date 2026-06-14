#include "String.h"

#include <stdio.h>

int main(int argc, char *argv[])
{
    (void)argc;

    for (char **argument = argv + 1; *argument != NULL; argument++)
        printf("%zu\n", GetLength(*argument));

    return 0;
}
