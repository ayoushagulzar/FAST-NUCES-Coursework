#include <stdio.h>

int main()
{
    int zeros = 0, positive = 0, negative = 0;
    int number;
    char choice;
    do
    {
        printf("Enter number: ");
        scanf("%d", &number);
        if (number > 0)
            positive++;
        else if (number < 0)
            negative++;
        else
            zeros++;
        printf("Do you want to continue?");
        scanf(" %c", &choice);
    } while (choice == 'Y' || choice == 'y');

    printf("No: of positive numbers = %d\n", positive);
    printf("No: of negative numbers = %d\n", negative);
    printf("No: of zeros = %d", zeros);

    return 0;
}