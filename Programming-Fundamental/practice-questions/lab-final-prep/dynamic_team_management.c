/*
 * Question (Sports Teams with Dynamic Memory):
 * Define a structure Team with teamID, name, wins and losses. Ask the user for
 * the initial number of teams and allocate the array dynamically (calloc).
 * Write a menu-driven program:
 *   1. Add a new team (wins and losses start at 0). If the array is full,
 *      double its capacity using realloc.
 *   2. Display all teams.
 *   3. Exit (free the memory).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50

typedef struct {
    int teamID;
    char name[NAME_LEN];
    int wins;
    int losses;
} Team;

void displayTeams(Team *teams, int count) {
    if (count == 0) {
        printf("No teams to display.\n");
        return;
    }
    printf("\nCurrent Teams:\n");
    for (int i = 0; i < count; i++) {
        printf("Team ID: %d, Name: %s, Wins: %d, Losses: %d\n",
               teams[i].teamID, teams[i].name, teams[i].wins, teams[i].losses);
    }
}

Team* addTeam(Team *teams, int *capacity, int *count) {
    if (*count == *capacity) {
        int newCapacity = (*capacity) * 2;
        Team *temp = (Team*) realloc(teams, newCapacity * sizeof(Team));
        if (temp == NULL) {
            printf("Failed to allocate more memory! Team not added.\n");
            return teams; // return old pointer (still full, so stop here)
        }
        teams = temp;
        *capacity = newCapacity;
        printf("Resized team array to %d.\n", newCapacity);
    }

    printf("Enter Team ID: ");
    scanf("%d", &teams[*count].teamID);

    printf("Enter Team Name: ");
    scanf(" %49[^\n]", teams[*count].name);

    teams[*count].wins = 0;
    teams[*count].losses = 0;

    (*count)++;

    printf("Team added successfully!\n");
    return teams;
}

int main() {
    int capacity, count = 0;
    printf("Enter initial number of teams: ");
    scanf("%d", &capacity);

    if (capacity <= 0) {
        printf("Initial number of teams must be at least 1.\n");
        return 1;
    }

    Team *teams = (Team*) calloc(capacity, sizeof(Team));
    if (teams == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    int choice;
    do {
        printf("\nMenu:\n");
        printf("1. Add New Team\n");
        printf("2. Display Teams\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                teams = addTeam(teams, &capacity, &count);
                break;
            case 2:
                displayTeams(teams, count);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    } while(choice != 3);

    free(teams);
    return 0;
}
