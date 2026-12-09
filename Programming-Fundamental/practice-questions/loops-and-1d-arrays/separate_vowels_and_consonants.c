/*
 * Question:
 * Ask the user how many alphabets they want to enter (maximum 50). Read the
 * alphabets one by one into an array, then store the vowels in one array and
 * the consonants in another array. Finally print both arrays.
 */

#include <stdio.h>
#include <ctype.h>

#define MAX 50

int main()
{
    int iterations;
    char alphabet[MAX], vowel[MAX], consonant[MAX];
    int vowel_count = 0, consonant_count = 0;

    printf("Enter no. of iterations (1-%d): ", MAX);
    scanf("%d", &iterations);

    if (iterations < 1 || iterations > MAX)
    {
        printf("Invalid number of iterations!\n");
        return 1;
    }

    for (int i = 0; i < iterations; i++)
    {
        printf("Enter an alphabet: ");
        scanf(" %c", &alphabet[i]);

        if (!isalpha((unsigned char)alphabet[i]))
        {
            printf("'%c' is not an alphabet, try again.\n", alphabet[i]);
            i--;
            continue;
        }

        char lower = tolower((unsigned char)alphabet[i]);
        if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u')
        {
            vowel[vowel_count++] = alphabet[i];
        }
        else
        {
            consonant[consonant_count++] = alphabet[i];
        }
    }

    printf("\nVowels = ");
    for (int i = 0; i < vowel_count; i++)
    {
        printf(" %c ", vowel[i]);
    }

    printf("\nConsonants = ");
    for (int i = 0; i < consonant_count; i++)
    {
        printf(" %c ", consonant[i]);
    }
    printf("\n");

    return 0;
}
