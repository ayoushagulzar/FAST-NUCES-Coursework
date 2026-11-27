#include <stdio.h>
void IsDivisible(int integerNumber1, int integerNumber2);
int main()
{
    int number1, number2;
    printf("Enter First and second number: ");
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