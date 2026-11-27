#include <stdio.h>

int main()
{
    int iterations;
    char alphabet[50], vowel[50], consonant[50];
    int vowel_count = 0, consonant_count = 0;
    printf("Enter no: of iterations: ");
    scanf("%d", &iterations);
    for (int i = 0; i < iterations; i++)
    {
        printf("\nEnter an alphabet: ");
        scanf(" %c", &alphabet[i]);
        if (alphabet[i] == 'a' || alphabet[i] == 'A' ||
            alphabet[i] == 'e' || alphabet[i] == 'E' ||
            alphabet[i] == 'i' || alphabet[i] == 'I' ||
            alphabet[i] == 'o' || alphabet[i] == 'O' ||
            alphabet[i] == 'u' || alphabet[i] == 'U')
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

    return 0;
}