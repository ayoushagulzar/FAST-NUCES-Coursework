/*
 * Question (Collatz Series):
 * Starting from a number (16), generate and print the series until the number
 * becomes 1, using these rules:
 *   - If the number is even, divide it by 2.
 *   - If the number is odd, multiply it by 3 and add 1.
 */

#include <stdio.h>

int main()
{
    int number = 16;

    printf("Series = %d\t", number);
    while (number != 1)
    {
        if (number % 2 == 0)
            number = number / 2;
        else
            number = (number * 3) + 1;

        printf("%d\t", number);
    }
    printf("\n");

    return 0;
}
