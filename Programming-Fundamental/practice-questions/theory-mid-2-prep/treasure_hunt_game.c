/*
 * Question (Treasure Hunt Game):
 * Create a 5 x 5 board where 0 = empty, 1 = obstacle, 2 = player and
 * 3 = treasure. The player starts at the top-left corner. Each turn, print the
 * board and ask for a move (W = up, S = down, A = left, D = right).
 * The player cannot move outside the board or onto an obstacle.
 * The game ends when the player reaches the treasure.
 */

#include <stdio.h>
#include <ctype.h>

int main()
{
    // 5x5 Board: 0=empty, 1=obstacle, 2=player, 3=treasure
    int board[5][5] = {
        {2, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 0},
        {0, 0, 0, 0, 3}};

    int playerRow = 0, playerCol = 0; // Player starting position
    char move;                        // User input for movement

    while (1)
    {
        // Print the board
        printf("\nBoard:\n");
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Ask player for move (accept lowercase too)
        printf("\nMove (W=up, S=down, A=left, D=right): ");
        scanf(" %c", &move);
        move = toupper((unsigned char)move);

        // Clear current player position
        board[playerRow][playerCol] = 0;

        // Move logic with boundary and obstacle check
        if (move == 'W' && playerRow > 0 && board[playerRow - 1][playerCol] != 1)
            playerRow--;
        else if (move == 'S' && playerRow < 4 && board[playerRow + 1][playerCol] != 1)
            playerRow++;
        else if (move == 'A' && playerCol > 0 && board[playerRow][playerCol - 1] != 1)
            playerCol--;
        else if (move == 'D' && playerCol < 4 && board[playerRow][playerCol + 1] != 1)
            playerCol++;
        else
            printf("Invalid move! Try again.\n");

        // Check if player reached treasure
        if (board[playerRow][playerCol] == 3)
        {
            printf("\nCongratulations! You found the treasure!\n");
            break;
        }

        // Mark new player position
        board[playerRow][playerCol] = 2;
    }

    return 0;
}
