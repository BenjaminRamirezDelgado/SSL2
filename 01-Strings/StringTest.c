#include "String.h"

#include <assert.h>
#include <stdlib.h>

int main(void)
{
    assert(IsEmpty(""));
    assert(!IsEmpty("a"));

    assert(GetLength("") == 0);
    assert(GetLength("abc") == 3);

    assert(AreEqual("", ""));
    assert(AreEqual("abc", "abc"));
    assert(!AreEqual("abc", "ab"));
    assert(!AreEqual("abc", "abd"));

    assert(AreDecimalDigits("0"));
    assert(AreDecimalDigits("12345"));
    assert(!AreDecimalDigits(""));
    assert(!AreDecimalDigits("12a45"));

    assert(Contains("abc", 'b'));
    assert(!Contains("abc", 'x'));

    assert(ToInteger("0") == 0);
    assert(ToInteger("1988") == 1988);

    assert(StartsWith("lenguaje", ""));
    assert(StartsWith("lenguaje", "len"));
    assert(!StartsWith("lenguaje", "gen"));

    char *concatenated = Concatenate("SSL", "2026");
    assert(concatenated != NULL);
    assert(AreEqual(concatenated, "SSL2026"));
    free(concatenated);

    char *powered = Power("ab", 3);
    assert(powered != NULL);
    assert(AreEqual(powered, "ababab"));
    free(powered);

    char *duplicated = Duplicate("copia");
    assert(duplicated != NULL);
    assert(AreEqual(duplicated, "copia"));
    free(duplicated);

    return 0;
}
