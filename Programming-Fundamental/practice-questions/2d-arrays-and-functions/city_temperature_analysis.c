/*
 * Question:
 * Store the temperature of 4 cities for 3 months in a 2D array
 * (rows = months, columns = cities). Then:
 *   1. Display the temperature table.
 *   2. Print the average temperature of each city.
 *   3. Print the maximum temperature among all 4 cities.
 *   4. Print the maximum temperature of the first 2 cities.
 */

#include <stdio.h>

#define MONTHS 3
#define CITIES 4

int main()
{
    float temperature[MONTHS][CITIES];
    float sum = 0, average = 0;
    float max_all, max_two;

    printf("Enter temperature of %d cities for %d months:\n", CITIES, MONTHS);
    for (int i = 0; i < MONTHS; i++)
    {
        for (int j = 0; j < CITIES; j++)
        {
            scanf("%f", &temperature[i][j]);
        }
    }

    printf("\nTemperature table (rows = months, columns = cities):\n");
    for (int i = 0; i < MONTHS; i++)
    {
        for (int j = 0; j < CITIES; j++)
        {
            printf("%.2f  ", temperature[i][j]);
        }
        printf("\n");
    }

    printf("\n");
    for (int j = 0; j < CITIES; j++) // for each city
    {
        sum = 0;
        for (int i = 0; i < MONTHS; i++) // for each month
        {
            sum += temperature[i][j];
        }
        average = sum / MONTHS;
        printf("Average temperature of city %d is %.2f\n", j + 1, average);
    }

    // Start from a real value so negative temperatures work too
    max_all = temperature[0][0];
    for (int i = 0; i < MONTHS; i++)
    {
        for (int j = 0; j < CITIES; j++)
        {
            if (temperature[i][j] > max_all)
            {
                max_all = temperature[i][j];
            }
        }
    }
    printf("\nMaximum temperature among all %d cities is %.2f\n", CITIES, max_all);

    // First 2 cities = first 2 columns, across every month
    max_two = temperature[0][0];
    for (int i = 0; i < MONTHS; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            if (temperature[i][j] > max_two)
            {
                max_two = temperature[i][j];
            }
        }
    }
    printf("Maximum temperature of the first 2 cities is %.2f\n", max_two);

    return 0;
}
