#include "String.h"

#include <stdio.h>

int main(int argc, char *argv[])
{
    char **argument = argv + 1;
    char *longest;
    if (argc <= 1)
        return 0;

    longest = *argument;

    for (argument = argument + 1; *argument != NULL; argument++)
        if (GetLength(*argument) > GetLength(longest))
            longest = *argument;

    printf("%s\n", longest);

    return 0;
}
