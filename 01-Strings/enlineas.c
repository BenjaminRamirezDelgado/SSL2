#include <stdio.h>

int main(int argc, char *argv[])
{
    (void)argc;

    for (char **argument = argv + 1; *argument != NULL; argument++)
        printf("%s\n", *argument);

    return 0;
}
