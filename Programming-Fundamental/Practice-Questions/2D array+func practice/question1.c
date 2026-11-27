#include <stdio.h>

int main()
{
    float temperature[3][4];
    float sum = 0, average = 0;
    float max_all = 0, max2 = 0;
    printf("Enter temperature of 4 cities for 3 months: \n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            scanf("%f", &temperature[i][j]);
        }
    }

     for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            printf("%.2f  ", temperature[i][j]);
        }
        printf("\n");
    }

    for (int j = 0; j < 4; j++) // for each city
    {
        sum = 0;
        for (int i = 0; i < 3; i++) // for each month
        {
            sum += temperature[i][j];
        }
        average = sum / 3.0;
        printf("Average Temperature of city %d is %.2f\n", j + 1, average);
    }

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (temperature[i][j] > max_all)
            {
                max_all = temperature[i][j];
            }
        }
    }
    printf("\nMaximum temperature among all 3 citites is %.2f", max_all);

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (max2 < temperature[i][j])
            {
                max2 = temperature[i][j];
            }
        }
    }
    printf("\nMaximum temperature of 2 citites is %.2f", max2);
    return 0;
}