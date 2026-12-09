/*
 * Question 01:
 * Take two inputs from the user, i.e. the initial and ending values for a loop.
 * Write a program that iterates over the given range and prints all iteration
 * values. For example, if the initial value is 10 and the ending value is 15,
 * the program should print 10, 11, 12, 13, 14, 15.
 */

#include <stdio.h>

int main()
{
    int initialValue;
    int endValue;

    printf("Enter initial value: ");
    scanf("%d", &initialValue);
    printf("Enter ending value: ");
    scanf("%d", &endValue);

    for (int i = initialValue; i <= endValue; i++)
    {
        printf("%d ", i);
    }
    printf("\n");

    return 0;
}
