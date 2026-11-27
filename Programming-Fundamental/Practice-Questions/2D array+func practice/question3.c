#include <stdio.h>

int main()
{
    int members[4][7];
    int sum;
    float average = 0;
    printf("Enter the number of members attending each day of the week for 4 trainers: ");
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            scanf("%d", &members[i][j]);
        }
    }
    for (int i = 0; i < 4; i++)
    {
        sum = 0;
        for (int j = 0; j < 7; j++)
        {
            sum += members[i][j];
        }
        average = sum / 7.0;
        printf("\nAverage attendance of trainer %d = %.2f ", i + 1, average);
    }

    int maxDayTotal = 0, maxDayIndex = 0;
    for (int j = 0; j < 7; j++)
    {
        sum = 0;
        for (int i = 0; i < 4; i++)
        {
            sum += members[i][j];
        }
        if (sum > maxDayTotal)
        {
            maxDayTotal = sum;
            maxDayIndex = j;
        }
    }
    printf("Day %d has the maximum total attendance of %d people.\n", maxDayIndex + 1, maxDayTotal);

    int minTrainerTotal = 0, minTrainerIndex = 0;
    for (int i = 0; i < 4; i++)
    {
        sum = 0;
        for (int j = 0; j < 7; j++)
        {
            sum += members[i][j];
        }
        if (i == 0 || sum < minTrainerTotal)
        {
            minTrainerTotal = sum;
            minTrainerIndex = i;
        }
    }

    printf("\nTrainer %d has lowest attendance of %d people.", minTrainerIndex, minTrainerTotal);
    return 0;
}