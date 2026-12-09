/*
 * Question:
 * A zoo keeps 3 monkeys. Store the amount of food (in pounds) eaten by each
 * monkey on each day of one week in a 3 x 7 array. For each monkey print:
 *   - the average amount of food eaten per day,
 *   - the least amount eaten in a day,
 *   - the greatest amount eaten in a day.
 * Also print the maximum amount of food eaten by any monkey on any day.
 */

#include <stdio.h>

int main()
{
    int food[3][7];
    int sum = 0, maxFoodAll = 0;
    float average = 0;

    printf("Enter the amount of food eaten by each monkey during one week:\n");
    for (int i = 0; i < 3; i++)
    {
        printf("Monkey %d (7 days): ", i + 1);
        for (int j = 0; j < 7; j++)
        {
            scanf("%d", &food[i][j]);
        }
    }

    maxFoodAll = food[0][0];
    int minFoodMonkey, maxFoodMonkey;
    for (int i = 0; i < 3; i++)
    {
        sum = 0;
        minFoodMonkey = food[i][0]; // Initialize with first day
        maxFoodMonkey = food[i][0]; // Initialize with first day
        for (int j = 0; j < 7; j++)
        {
            sum += food[i][j];

            if (food[i][j] < minFoodMonkey)
                minFoodMonkey = food[i][j];
            if (food[i][j] > maxFoodMonkey)
                maxFoodMonkey = food[i][j];

            if (food[i][j] > maxFoodAll) // overall max
                maxFoodAll = food[i][j];
        }

        average = sum / 7.0;
        printf("\nMonkey %d:\n", i + 1);
        printf("Average food eaten = %.2f pounds\n", average);
        printf("Least amount eaten = %d pounds\n", minFoodMonkey);
        printf("Greatest amount eaten = %d pounds\n", maxFoodMonkey);
    }

    printf("\nMaximum amount of food eaten by any monkey = %d pounds\n", maxFoodAll);

    return 0;
}
