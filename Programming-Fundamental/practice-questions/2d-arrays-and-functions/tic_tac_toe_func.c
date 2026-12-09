/*
 * Question:
 * Solve the Tic-Tac-Toe board checker again, this time using functions:
 *   inputGrid()   -> reads the 3 x 3 board (X, O, or _ for empty)
 *   printGrid()   -> displays the board and returns the number of empty cells
 *   checkWinner() -> returns 'X', 'O', or 'N' if there is no winner
 * main() prints "Winner is X", "Winner is O", "Match Drawn" or "No winner yet".
 */

#include <stdio.h>
#include <ctype.h>

char board[3][3];

void inputGrid()
{
    printf("Enter the Tic-Tac-Toe board (X, O, or _ for empty):\n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            scanf(" %c", &board[i][j]);
            board[i][j] = toupper((unsigned char)board[i][j]); // treat x and X the same
        }
    }
}

int printGrid()
{
    int emptySpace = 0;
    printf("\n=== Board ===\n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf(" %c", board[i][j]);
            if (board[i][j] == '_')
            {
                emptySpace++;
            }
        }
        printf("\n");
    }
    printf("Available Moves = %d\n", emptySpace);
    return emptySpace; // Return empty spaces for main
}

char checkWinner()
{
    char winner = 'N';

    // Rows check
    for (int i = 0; i < 3 && winner == 'N'; i++)
    {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != '_')
            winner = board[i][0];
    }

    // Columns check
    for (int j = 0; j < 3 && winner == 'N'; j++)
    {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != '_')
            winner = board[0][j];
    }

    // Left diagonal check
    if (winner == 'N' && board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != '_')
        winner = board[0][0];

    // Right diagonal check
    if (winner == 'N' && board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != '_')
        winner = board[0][2];

    return winner;
}

int main()
{
    inputGrid();
    int emptySpaces = printGrid();
    char winner = checkWinner();

    if (winner == 'X')
        printf("Winner is X\n");
    else if (winner == 'O')
        printf("Winner is O\n");
    else if (emptySpaces == 0)
        printf("Match Drawn\n");
    else
        printf("No winner yet\n");

    return 0;
}
