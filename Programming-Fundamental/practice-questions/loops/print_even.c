/*
 * Question 02 (Part B - using a WHILE loop):
 * Take two inputs from the user, i.e. the initial and ending values for a loop.
 * Iterate over the given range and print all iteration values that are EVEN.
 * For example, if the initial value is 10 and the ending value is 15,
 * the program should print 10, 12, 14.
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

    int i = initialValue;
    while (i <= endValue)
    {
        if (i % 2 == 0)
        {
            printf("%d ", i);
        }
        i++;
    }
    printf("\n");

    return 0;
}
