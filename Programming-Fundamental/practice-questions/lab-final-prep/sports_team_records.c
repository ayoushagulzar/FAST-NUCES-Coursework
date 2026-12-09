/*
 * Question (Sports Team Records):
 * Define a structure Team with teamID, name, wins and losses, and store up to
 * 100 teams in an array. Write a menu-driven program with functions:
 *   1. Add a team (wins and losses start at 0)
 *   2. Update a team's record by ID (increment wins or losses)
 *   3. Display the team with the highest wins and the team with the highest
 *      win percentage
 *   4. Exit
 */

#include <stdio.h>
#include <string.h>

#define MAX_TEAMS 100
#define NAME_LEN 50

typedef struct
{
    int teamID;
    char name[NAME_LEN];
    int wins;
    int losses;
} Team;

// Function prototypes
void addTeam(Team teams[], int *count);
void updateTeam(Team teams[], int count);
void displayBestTeams(Team teams[], int count);

int main()
{
    Team teams[MAX_TEAMS];
    int count = 0;
    int choice;

    do
    {
        printf("\nMenu:\n");
        printf("1. Add Team\n");
        printf("2. Update Team Record\n");
        printf("3. Display Best Teams\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addTeam(teams, &count);
            break;
        case 2:
            updateTeam(teams, count);
            break;
        case 3:
            displayBestTeams(teams, count);
            break;
        case 4:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice. Try again.\n");
        }

    } while (choice != 4);

    return 0;
}

// Function to add a new team
void addTeam(Team teams[], int *count)
{
    if (*count >= MAX_TEAMS)
    {
        printf("Cannot add more teams. Array full.\n");
        return;
    }

    printf("Enter Team ID: ");
    scanf("%d", &teams[*count].teamID);

    printf("Enter Team Name: ");
    scanf(" %49[^\n]", teams[*count].name);

    teams[*count].wins = 0;
    teams[*count].losses = 0;

    (*count)++;
    printf("Team added successfully!\n");
}

// Function to update a team's record
void updateTeam(Team teams[], int count)
{
    int id, choice, found = 0;
    printf("Enter Team ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++)
    {
        if (teams[i].teamID == id)
        {
            found = 1;
            printf("1. Increment Wins\n");
            printf("2. Increment Losses\n");
            printf("Enter choice: ");
            scanf("%d", &choice);

            if (choice == 1)
            {
                teams[i].wins++;
                printf("Wins updated.\n");
            }
            else if (choice == 2)
            {
                teams[i].losses++;
                printf("Losses updated.\n");
            }
            else
            {
                printf("Invalid choice.\n");
            }
            break;
        }
    }

    if (!found)
    {
        printf("Team ID not found.\n");
    }
}

// Function to display the team with highest wins and highest win percentage
void displayBestTeams(Team teams[], int count)
{
    if (count == 0)
    {
        printf("No teams to display.\n");
        return;
    }

    int maxWinsIndex = 0;
    int maxWinPctIndex = 0;
    double maxWinPct = 0.0;

    for (int i = 0; i < count; i++)
    {
        // Check highest wins
        if (teams[i].wins > teams[maxWinsIndex].wins)
        {
            maxWinsIndex = i;
        }

        // Calculate win percentage manually
        double winPct = 0.0;
        int totalMatches = teams[i].wins + teams[i].losses;
        if (totalMatches != 0)
        {
            winPct = (double)teams[i].wins / totalMatches;
        }

        if (winPct > maxWinPct)
        {
            maxWinPct = winPct;
            maxWinPctIndex = i;
        }
    }

    printf("\nTeam with highest wins:\n");
    printf("ID: %d, Name: %s, Wins: %d, Losses: %d\n",
           teams[maxWinsIndex].teamID,
           teams[maxWinsIndex].name,
           teams[maxWinsIndex].wins,
           teams[maxWinsIndex].losses);

    printf("\nTeam with highest win percentage:\n");
    printf("ID: %d, Name: %s, Wins: %d, Losses: %d\n",
           teams[maxWinPctIndex].teamID,
           teams[maxWinPctIndex].name,
           teams[maxWinPctIndex].wins,
           teams[maxWinPctIndex].losses);
}
