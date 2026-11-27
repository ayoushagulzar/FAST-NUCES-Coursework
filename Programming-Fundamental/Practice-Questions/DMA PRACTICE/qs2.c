// Scenario 2: A company wants to track daily attendance for n employees over m days.
// Tasks:
// 1.	Store 1 for present, 0 for absent.
// 2.	Calculate present days present per employee.
// 3.	Calculate daily attendance percentage.

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int m, n;
    float percentage;
    printf("Enter no: of days: ");
    scanf("%d", &m);
    printf("Enter no: of employees: ");
    scanf("%d", &n);

    int (*matrix)[n] = malloc(m * sizeof(*matrix));
    if (matrix == NULL)
    {
        printf("Memory Allocation Failed!\n");
        return -1;
    }
    for (int i = 0; i < m; i++)
    {
        int present = 0;
        printf("Day %d\n", i + 1);
        for (int j = 0; j < n; j++)
        {
            printf("Employee %d\n", j + 1);
            printf("Enter attendance (1 for present , 0 for absent): ");
            scanf("%d", *(matrix + i) + j);

            if (*(*(matrix + i) + j) == 1)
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
            if (*(*(matrix + i) + j) == 1)
                count++;
        }

        printf("Employee %d: %d days present\n", j + 1, count);
    }

    free(matrix);
    return 0;
}