/*
 * Question:
 * A gym has 4 trainers. Store the number of members attending each trainer's
 * class on each day of the week in a 4 x 7 array. Then:
 *   1. Print the average daily attendance of each trainer.
 *   2. Find the day with the maximum total attendance.
 *   3. Find the trainer with the lowest total attendance.
 */

#include <stdio.h>

int main()
{
    int members[4][7];
    int sum;
    float average = 0;

    printf("Enter the number of members attending each day of the week for 4 trainers:\n");
    for (int i = 0; i < 4; i++)
    {
        printf("Trainer %d (7 days): ", i + 1);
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
        printf("Average attendance of trainer %d = %.2f\n", i + 1, average);
    }

    int maxDayTotal = 0, maxDayIndex = 0;
    for (int j = 0; j < 7; j++)
    {
        sum = 0;
        for (int i = 0; i < 4; i++)
        {
            sum += members[i][j];
        }
        if (j == 0 || sum > maxDayTotal)
        {
            maxDayTotal = sum;
            maxDayIndex = j;
        }
    }
    printf("\nDay %d has the maximum total attendance of %d people.\n", maxDayIndex + 1, maxDayTotal);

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
    printf("Trainer %d has the lowest attendance of %d people.\n", minTrainerIndex + 1, minTrainerTotal);

    return 0;
}
