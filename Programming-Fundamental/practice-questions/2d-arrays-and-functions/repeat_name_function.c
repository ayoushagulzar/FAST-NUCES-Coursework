/*
 * Question:
 * Write a function that takes a name (string) and a number as parameters and
 * prints the name that many times. Read both values from the user in main().
 */

#include <stdio.h>

void printNameRepeatedly(char name[], int times)
{
    for (int i = 0; i < times; i++)
    {
        printf("%s\n", name);
    }
}

int main()
{
    char name[50];
    int number;

    printf("Enter your name: ");
    scanf("%49s", name);
    printf("How many times do you want to repeat your name? ");
    scanf("%d", &number);

    printNameRepeatedly(name, number);

    return 0;
}
