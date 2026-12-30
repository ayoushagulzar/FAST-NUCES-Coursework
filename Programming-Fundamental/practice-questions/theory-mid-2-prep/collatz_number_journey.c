/*
 * Question (Magical Number Journey):
 * A number travels to the "Number Kingdom" (the number 1) using these rules:
 *   - If the number is even, it SLIDES:  number = number / 2
 *   - If the number is odd,  it JUMPS:   number = number * 3 + 1
 * Write a menu-driven program:
 *   1. Enter a new number and print how many slides and jumps it takes to
 *      reach 1.
 *   2. Exit the program.
 */

#include <stdio.h>

int main()
{
    int number, slides, jumps;
    int choice;

    do
    {
        // Display menu
        printf("\n===== Magical Number Journey =====\n");
        printf("1. Enter a new number and calculate slides and jumps to reach 1\n");
        printf("2. Exit the program\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            slides = 0; // Reset slides for new number
            jumps = 0;  // Reset jumps for new number

            printf("Enter a number: ");
            scanf("%d", &number);

            if (number <= 0)
            {
                printf("Please enter a number greater than 0.\n");
                continue;
            }

            int temp = number; // Preserve original number if needed
            do
            {
                if (number % 2 == 0)
                {
                    number = number / 2;
                    slides++;
                }
                else
                {
                    number = number * 3 + 1;
                    jumps++;
                }
            } while (number != 1);

            printf("The number %d reached the Number Kingdom after %d slides and %d jumps.\n", temp, slides, jumps);
        }
        else if (choice == 2)
        {
            printf("Exiting the program...\n");
        }
        else
        {
            printf("Invalid choice! Please press 1 or 2.\n");
        }

    } while (choice != 2);

    return 0;
}
