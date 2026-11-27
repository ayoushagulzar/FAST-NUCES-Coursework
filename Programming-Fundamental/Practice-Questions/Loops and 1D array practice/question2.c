#include <stdio.h>

int main()
{
    char alphabet[50], choice;
    int vowels = 0, consonants = 0;
    int i = 0;
    while (i < 50)
    {
        printf("Enter character: ");
        scanf(" %c", &alphabet[i]);
        if (alphabet[i] == 'a' || alphabet[i] == 'A' ||
            alphabet[i] == 'e' || alphabet[i] == 'E' ||
            alphabet[i] == 'i' || alphabet[i] == 'I' ||
            alphabet[i] == 'o' || alphabet[i] == 'O' ||
            alphabet[i] == 'u' || alphabet[i] == 'U')
        {
            vowels++;
        }
        else
        {
            consonants++;
        }
        printf("Do you want to continue?");
        scanf(" %c", &choice);
        if (choice == 'N' || choice == 'n')
        {
            break;
        }
        i++;
    }
    printf("No: of vowels = %d\n", vowels);
    printf("No: of consonants = %d\n", consonants);
    return 0;
}