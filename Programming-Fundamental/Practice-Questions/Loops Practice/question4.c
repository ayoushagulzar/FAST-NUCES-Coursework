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
        else
        {
            printf("is negative number\n");
        }
    }

    return 0;
}
