/*
 * Question 04:
 * Write a program that prints numbers in reverse order from -99.99 to 99.
 * In each iteration it has to tell whether the number is positive or negative.
 */

#include <stdio.h>

int main()
{
    float initialValue;
    float endValue = 99;

    for (initialValue = -99.99; initialValue <= endValue; initialValue++)
    {
        printf("%.2f ", initialValue);
        if (initialValue > 0)
        {
            printf("is positive number\n");
        }
        else if (initialValue < 0)
        {
            printf("is negative number\n");
        }
        else
        {
            printf("is zero\n");
        }
    }

    return 0;
}
