/*
 * Question:
 * Write a recursive function recursiveConcat(char *dest, char *src) that
 * appends the string src to the end of dest (like strcat) without using any
 * loops or library string functions, and returns the starting address of dest.
 * Read two strings from the user and print the concatenated result.
 */

#include <stdio.h>

char* recursiveConcat(char *dest, char *src)
{
    char *base = dest;  // store start address

    // Step 1: move to end of dest
    if (*dest != '\0')
        return recursiveConcat(dest + 1, src);

    // Step 2: copy src recursively
    if (*src == '\0') {
        *dest = '\0';  // null terminator
        return base;
    }

    *dest = *src;
    recursiveConcat(dest + 1, src + 1);

    return base;  // always return starting address
}

int main()
{
    char str1[200], str2[100];

    printf("Enter first string: ");
    scanf("%99s", str1);

    printf("Enter second string: ");
    scanf("%99s", str2);

    recursiveConcat(str1, str2);

    printf("\nConcatenated string: %s\n", str1);

    return 0;
}
