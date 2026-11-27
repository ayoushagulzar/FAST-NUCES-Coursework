#include <stdio.h>

int main()
{
    int food[3][7];
    int sum = 0, maxFoodAll = 0;
    float average = 0;
    printf("Enter the amount of food eaten by each monkey during one week: ");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            scanf("%d", &food[i][j]);
        }
    }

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