#ifndef STRING_H
#define STRING_H

#include <stdbool.h>
#include <stddef.h>

/* Pre: string points to a null-terminated character sequence.
   Post: returns true if string has no characters before '\0'. */
bool IsEmpty(const char *string);

/* Pre: string points to a null-terminated character sequence.
   Post: returns the number of characters before '\0'. */
size_t GetLength(const char *string);

/* Pre: left and right point to null-terminated character sequences.
   Post: returns true if both sequences have the same characters in the same order. */
bool AreEqual(const char *left, const char *right);

/* Pre: string points to a null-terminated character sequence.
   Post: returns true if string is not empty and all its characters are decimal digits. */
bool AreDecimalDigits(const char *string);

/* Pre: string points to a null-terminated character sequence.
   Post: returns true if character appears in string. */
bool Contains(const char *string, char character);

/* Pre: string points to a non-empty null-terminated sequence of decimal digits.
   Post: returns the integer represented by string in base 10. */
int ToInteger(const char *string);

/* Pre: string and prefix point to null-terminated character sequences.
   Post: returns true if string begins with prefix. */
bool StartsWith(const char *string, const char *prefix);

/* Pre: left and right point to null-terminated character sequences.
   Post: returns a new null-terminated string with right appended to left, or NULL if allocation fails. */
char *Concatenate(const char *left, const char *right);

/* Pre: string points to a null-terminated character sequence.
   Post: returns a new string with string repeated times times, or NULL if allocation fails. */
char *Power(const char *string, size_t times);

/* Pre: string points to a null-terminated character sequence.
   Post: returns a new string with the same characters as string, or NULL if allocation fails. */
char *Duplicate(const char *string);

#endif
