#include "String.h"

#include <stdlib.h>

bool IsEmpty(const char *string)
{
    return *string == '\0';
}

size_t GetLength(const char *string)
{
    return IsEmpty(string) ? 0 : 1 + GetLength(string + 1);
}

bool AreEqual(const char *left, const char *right)
{
    for (; *left != '\0' && *right != '\0'; left++, right++)
        if (*left != *right)
            return false;

    return *left == *right;
}

bool AreDecimalDigits(const char *string)
{
    if (IsEmpty(string))
        return false;

    for (; *string != '\0'; string++)
        if (*string < '0' || *string > '9')
            return false;

    return true;
}

bool Contains(const char *string, char character)
{
    for (; *string != '\0'; string++)
        if (*string == character)
            return true;

    return false;
}

int ToInteger(const char *string)
{
    int result = 0;

    for (; *string != '\0'; string++)
        result = result * 10 + (*string - '0');

    return result;
}

bool StartsWith(const char *string, const char *prefix)
{
    for (; *prefix != '\0'; string++, prefix++)
        if (*string != *prefix)
            return false;

    return true;
}

char *Concatenate(const char *left, const char *right)
{
    size_t leftLength = GetLength(left);
    size_t rightLength = GetLength(right);
    char *result = malloc(leftLength + rightLength + 1);
    char *cursor = result;

    if (result == NULL)
        return NULL;

    for (; *left != '\0'; left++, cursor++)
        *cursor = *left;

    for (; *right != '\0'; right++, cursor++)
        *cursor = *right;

    *cursor = '\0';
    return result;
}

char *Power(const char *string, size_t times)
{
    size_t length = GetLength(string);
    char *result = malloc(length * times + 1);
    char *cursor = result;

    if (result == NULL)
        return NULL;

    for (; times > 0; times--)
        for (const char *source = string; *source != '\0'; source++, cursor++)
            *cursor = *source;

    *cursor = '\0';
    return result;
}

char *Duplicate(const char *string)
{
    return Concatenate(string, "");
}
