#include <stdio.h>

void IsEven(int number)
{
    if (number % 2 == 0)
        printf("true\n");
    else
        printf("false\n");
}
int main()
{
    int number;
    printf("Enter number: ");
    scanf("%d", &number);
    IsEven(number);
    return 0;
}