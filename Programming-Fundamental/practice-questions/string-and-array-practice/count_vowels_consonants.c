/*
 * Question:
 * Read a word or sentence from the user and count the number of vowels and
 * consonants in it. Ignore digits, spaces and symbols.
 */

#include <stdio.h>

int main()
{
    char str[100] = "";
    int i = 0;
    int vowels = 0, consonants = 0;

    printf("Enter a word: ");
    scanf("%99[^\n]", str); // can include spaces, stops at Enter

    while (str[i] != '\0')
    {
        char ch = str[i];

        // Check if it is a letter
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))
        {
            // Convert uppercase to lowercase for simplicity
            if (ch >= 'A' && ch <= 'Z')
            {
                ch = ch + ('a' - 'A');
            }

            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')
                vowels++;
            else
                consonants++;
        }

        i++;
    }

    printf("Number of vowels: %d\n", vowels);
    printf("Number of consonants: %d\n", consonants);

    return 0;
}
