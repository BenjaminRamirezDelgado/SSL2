#include "String.h"

#include <stdio.h>

int main(int argc, char *argv[])
{
    int total = 0;
    (void)argc;

    for (char **argument = argv + 1; *argument != NULL; argument++)
        if (AreDecimalDigits(*argument))
            total += ToInteger(*argument);

    printf("%d\n", total);

    return 0;
}
