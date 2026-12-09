/*
 * Question (FAST-Locker Chaos Game):
 * A hallway has N lockers (all closed) and M students. Student 1 toggles every
 * locker, student 2 toggles every 2nd locker, student 3 every 3rd locker, and
 * so on (toggle = open a closed locker / close an open locker).
 * After all students have passed, show a menu:
 *   1. Show the number of open lockers
 *   2. Show the most toggled locker (and how many times it was toggled)
 *   3. Exit
 */

#include <stdio.h>

int main()
{
    int lockers, students;

    // Get input
    printf("===== FAST-LOCKER CHAOS GAME =====\n");
    printf("Enter number of lockers: ");
    scanf("%d", &lockers);
    printf("Enter number of students: ");
    scanf("%d", &students);

    if (lockers <= 0 || students < 0)
    {
        printf("Invalid input! Lockers must be positive and students cannot be negative.\n");
        return 1;
    }

    // Arrays to track locker states and toggle counts
    int state[lockers];   // 0 = closed, 1 = open
    int toggles[lockers]; // counts how many times each locker was toggled

    // Initialize
    for (int i = 0; i < lockers; i++)
    {
        state[i] = 0; // all lockers closed
        toggles[i] = 0;
    }

    // Simulation
    for (int student = 1; student <= students; student++)
    {
        for (int locker = student; locker <= lockers; locker += student)
        {
            /*Toggles the current locker:
            state[locker-1] -> current state of the locker (0 = closed, 1 = open)
            1 - state[locker-1] flips it:
             If closed (0) -> 1 - 0 = 1 -> becomes open
            If open (1) -> 1 - 1 = 0 -> becomes closed
            Why locker-1?
            Arrays in C are 0-indexed, but locker numbers start at 1.
            So locker 1 is at index 0, locker 2 at index 1, etc.*/
            state[locker - 1] = 1 - state[locker - 1]; // toggle locker
            toggles[locker - 1]++;                     // count toggle
        }
    }

    // Menu-driven interface
    int choice;
    do
    {
        printf("=============================\n");
        printf("1. Show number of open lockers\n");
        printf("2. Show most toggled locker\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            int openCount = 0;
            for (int i = 0; i < lockers; i++)
            {
                if (state[i] == 1)
                    openCount++;
            }
            printf("Number of open lockers: %d\n", openCount);
        }
        else if (choice == 2)
        {
            int maxToggles = 0;
            int lockerNum = 0;
            for (int i = 0; i < lockers; i++)
            {
                if (toggles[i] > maxToggles ||
                    (toggles[i] == maxToggles && i + 1 > lockerNum))
                {
                    maxToggles = toggles[i];
                    lockerNum = i + 1; // locker numbers start from 1
                }
            }
            printf("Most toggled locker: %d (Toggled %d times)\n", lockerNum, maxToggles);
        }
        else if (choice == 3)
        {
            printf("Exiting game...\n");
        }
        else
        {
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 3);

    return 0;
}
