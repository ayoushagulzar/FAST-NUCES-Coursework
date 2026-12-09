/*
 * Question (Scenario 2):
 * A company wants to track daily attendance for n employees over m days
 * using dynamic memory.
 * Tasks:
 *   1. Store 1 for present, 0 for absent.
 *   2. Calculate the number of days present per employee.
 *   3. Calculate the daily attendance percentage.
 */

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int m, n;
    float percentage;

    printf("Enter no. of days: ");
    scanf("%d", &m);
    printf("Enter no. of employees: ");
    scanf("%d", &n);

    if (m <= 0 || n <= 0)
    {
        printf("Days and employees must be positive.\n");
        return 1;
    }

    int (*attendance)[n] = malloc(m * sizeof(*attendance));
    if (attendance == NULL)
    {
        printf("Memory Allocation Failed!\n");
        return 1;
    }

    for (int i = 0; i < m; i++)
    {
        int present = 0;
        printf("\nDay %d\n", i + 1);
        for (int j = 0; j < n; j++)
        {
            int value;
            do
            {
                printf("Employee %d - enter attendance (1 for present, 0 for absent): ", j + 1);
                scanf("%d", &value);
                if (value != 0 && value != 1)
                    printf("Please enter only 0 or 1.\n");
            } while (value != 0 && value != 1);

            *(*(attendance + i) + j) = value;
            if (value == 1)
                present++;
        }

        percentage = ((float)present / n) * 100;
        printf("Daily attendance percentage is %.2f%%\n", percentage);
    }

    printf("\nTotal present days per employee:\n");
    for (int j = 0; j < n; j++)
    {
        int count = 0;
        for (int i = 0; i < m; i++)
        {
            if (*(*(attendance + i) + j) == 1)
                count++;
        }
        printf("Employee %d: %d days present\n", j + 1, count);
    }

    free(attendance);
    return 0;
}
