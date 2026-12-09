/*
 * Question:
 * Using a WHILE loop, keep reading characters from the user into an array
 * (maximum 50) until the user says they do not want to continue. Count and
 * print how many vowels and how many consonants were entered.
 */

#include <stdio.h>
#include <ctype.h>

#define MAX 50

int main()
{
    char alphabet[MAX], choice;
    int vowels = 0, consonants = 0;
    int i = 0;

    while (i < MAX)
    {
        printf("Enter character: ");
        scanf(" %c", &alphabet[i]);

        char lower = tolower((unsigned char)alphabet[i]);
        if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u')
        {
            vowels++;
        }
        else if (isalpha((unsigned char)lower))
        {
            consonants++;
        }
        else
        {
            printf("'%c' is not an alphabet, so it is not counted.\n", alphabet[i]);
        }

        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'N' || choice == 'n')
        {
            break;
        }
        i++;
    }

    printf("No. of vowels = %d\n", vowels);
    printf("No. of consonants = %d\n", consonants);

    return 0;
}
