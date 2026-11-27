#include <stdio.h>
#include <math.h>

int main()
{
    float initialValue = -150.99;
    float endValue = 89.86;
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
