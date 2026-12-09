/*
 * Question (Retirement / 401(k) Contribution Calculator):
 * Take the employee's salary, the employee's contribution percentage and the
 * employer's matching percentage as input.
 *   Employee contribution = salary x contribution %
 *   Employer contribution = employee contribution x matching %
 *   Total contribution    = employee + employer contribution
 * Rules:
 *   - The total contribution cannot exceed the IRS limit of $69,000.
 *   - The total contribution cannot exceed 15% of the salary.
 * If a rule is broken, print a message and cap the total. Print the employee,
 * employer and total contributions.
 */

#include <stdio.h>

int main() {
    float Employee_Salary, Contribution_Percentage, Employer_Matching_Percentage;
    float Employee_Contribution, Employer_Contribution, Total_Contribution;
    const float IRS_Limit = 69000;
    float Max_Allowed_Contribution;

    // Input
    printf("Enter employee's salary: ");
    scanf("%f", &Employee_Salary);

    printf("Enter employee's contribution percentage: ");
    scanf("%f", &Contribution_Percentage);

    printf("Enter employer matching percentage: ");
    scanf("%f", &Employer_Matching_Percentage);

    if (Employee_Salary < 0 || Contribution_Percentage < 0 || Employer_Matching_Percentage < 0) {
        printf("Values cannot be negative.\n");
        return 1;
    }

    // Calculations
    Employee_Contribution = Employee_Salary * (Contribution_Percentage / 100);
    Employer_Contribution = Employee_Contribution * (Employer_Matching_Percentage / 100);
    Total_Contribution = Employee_Contribution + Employer_Contribution;

    // Max 15% of salary rule
    Max_Allowed_Contribution = Employee_Salary * 0.15;

    // Apply conditions
    if (Total_Contribution > IRS_Limit) {
        printf("\nTotal contribution exceeds IRS limit.\n");
        printf("Capping total contribution to IRS limit of $%.2f.\n", IRS_Limit);
        Total_Contribution = IRS_Limit;
    }

    if (Total_Contribution > Max_Allowed_Contribution) {
        printf("\nTotal contribution exceeds 15%% of salary.\n");
        printf("Capping total contribution to 15%% of salary: $%.2f.\n", Max_Allowed_Contribution);
        Total_Contribution = Max_Allowed_Contribution;
    }

    // Output
    printf("\nEmployee Contribution: $%.2f\n", Employee_Contribution);
    printf("Employer Contribution: $%.2f\n", Employer_Contribution);
    printf("Total Contribution: $%.2f\n", Total_Contribution);

    return 0;
}

