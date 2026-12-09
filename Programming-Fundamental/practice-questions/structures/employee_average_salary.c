/*
 * Question:
 * Define a structure Employee with data members name, address, age and
 * salary. Take data for n employees in an array allocated dynamically and
 * find the average salary.
 */

#include <stdio.h>
#include <stdlib.h>

struct Employee
{
    char name[50];
    char address[50];
    int age;
    float salary;
};

int main()
{
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Number of employees must be positive.\n");
        return 1;
    }

    struct Employee *emp = (struct Employee *)malloc(n * sizeof(struct Employee));
    if (emp == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    float sum = 0;
    for (int i = 0; i < n; i++)
    {
        printf("\nEmployee %d\n", i + 1);

        printf("Enter name: ");
        scanf(" %49[^\n]", emp[i].name);

        printf("Enter address: ");
        scanf(" %49[^\n]", emp[i].address);

        printf("Enter age: ");
        scanf("%d", &emp[i].age);

        printf("Enter salary: ");
        scanf("%f", &emp[i].salary);

        sum += emp[i].salary;
    }

    float average = sum / n;
    printf("\nAverage Salary: %.2f\n", average);

    free(emp);
    return 0;
}
