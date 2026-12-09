/*
 * Question 03 (Part C - using a DO-WHILE loop):
 * Write a program that iterates from -150.99 to 89.86 and prints all iteration
 * values that are DIVISIBLE by 3.0. The loop should increment by 0.1 per
 * iteration.
 */

#include <stdio.h>
#include <math.h>

int main()
{
    float initialValue = -150.99;
    float endValue = 89.86;

    // Note: every value in this sequence ends in .x9, so none is exactly divisible by 3.0
    do
    {
        // Use fmodf and fabsf for float arguments
        if (fabsf(fmodf(initialValue, 3.0f)) < 0.0001f) // % is not used for float
        {
            printf("%.2f ", initialValue);
        }
        initialValue += 0.1f;
    } while (initialValue <= endValue);

    return 0;
}
