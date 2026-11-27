// Define a structure of student having data members name, address, marks in C language,
// and marks in information system. Take data for n students in an array dynamically and
// find the total marks obtained.

#include <stdio.h>
#include <stdlib.h>

struct student
{
    char name[50];
    char address[50];
    float marks1;
    float marks2;
};

int main()
{
    int n;
    printf("Enter number of students: ");
    scanf("%d", &n);

    struct student *std;
    std = (struct student *)malloc(n * sizeof(struct student));

    if (std == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        float total = 0;
        printf("\nStudent %d\n", i + 1);

        printf("Enter name: ");
        scanf(" %49[^\n]", std[i].name);

        printf("Enter address: ");
        scanf(" %49[^\n]", std[i].address);

        printf("Enter marks in C language: ");
        scanf("%f", &std[i].marks1);
        total += std[i].marks1;

        printf("Enter marks in Information System: ");
        scanf("%f", &std[i].marks2);
        total += std[i].marks2;

        printf("Total marks of student %d are %.2f\n", i + 1, total);
    }

    free(std);
    return 0;
}