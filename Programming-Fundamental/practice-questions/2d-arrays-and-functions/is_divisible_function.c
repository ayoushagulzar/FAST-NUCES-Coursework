/*
 * Question:
 * Write a function IsDivisible() that takes two integers and prints "true" if
 * the first number is divisible by the second number, otherwise "false".
 * Handle division by zero.
 */

#include <stdio.h>

void IsDivisible(int integerNumber1, int integerNumber2);

int main()
{
    int number1, number2;

    printf("Enter first and second number: ");
    scanf("%d %d", &number1, &number2);
    IsDivisible(number1, number2);

    return 0;
}

void IsDivisible(int integerNumber1, int integerNumber2)
{
    if (integerNumber2 == 0)
        printf("Division by zero is not allowed\n");
    else if (integerNumber1 % integerNumber2 == 0)
        printf("true\n");
    else
        printf("false\n");
}
