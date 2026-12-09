/*
 * Question:
 * Define a structure Student having data members name, address, marks in
 * C language, and marks in Information Systems. Take data for n students in
 * an array allocated dynamically and find the total marks obtained by each.
 */

#include <stdio.h>
#include <stdlib.h>

struct Student
{
    char name[50];
    char address[50];
    float marksC;
    float marksIS;
};

int main()
{
    int n;
    printf("Enter number of students: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Number of students must be positive.\n");
        return 1;
    }

    struct Student *students = (struct Student *)malloc(n * sizeof(struct Student));
    if (students == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        float total = 0;
        printf("\nStudent %d\n", i + 1);

        printf("Enter name: ");
        scanf(" %49[^\n]", students[i].name);

        printf("Enter address: ");
        scanf(" %49[^\n]", students[i].address);

        printf("Enter marks in C language: ");
        scanf("%f", &students[i].marksC);
        total += students[i].marksC;

        printf("Enter marks in Information Systems: ");
        scanf("%f", &students[i].marksIS);
        total += students[i].marksIS;

        printf("Total marks of %s are %.2f\n", students[i].name, total);
    }

    free(students);
    return 0;
}
