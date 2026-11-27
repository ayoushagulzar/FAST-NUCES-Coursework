#include <stdio.h>

int main()
{
    char board[3][3];   // 3x3 Tic-Tac-Toe board
    char winner = 'N';  // 'N' means no winner yet
    int emptyCount = 0; // Count of empty cells
    int i, j;

    // --- Step 1: Input the board ---
    printf("Enter the Tic-Tac-Toe board (X, O, or _ for empty):\n");
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            scanf(" %c", &board[i][j]); // Notice the space before %c to skip whitespaces
        }
    }

    // --- Step 2: Display the board and count empty cells ---
    printf("\nCurrent Board:\n");
    emptyCount = 0; // Reset empty count
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("%c\t", board[i][j]);
            if (board[i][j] == '_')
            {
                emptyCount++;
            }
        }
        printf("\n");
    }

    // --- Step 3: Check for winner ---

    // Check rows
    for (i = 0; i < 3 && winner == 'N'; i++)
    {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != '_')
        {
            winner = board[i][0];
        }
    }

    // Check columns
    for (j = 0; j < 3 && winner == 'N'; j++)
    {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != '_')
        {
            winner = board[0][j];
        }
    }

    // Check diagonals
    if (winner == 'N')
    {
        if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != '_')
            winner = board[0][0];
        else if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != '_')
            winner = board[0][2];
    }

    // --- Step 4: Display the result ---
    printf("\nAvailable Moves: %d\n", emptyCount);

    if (winner == 'X' || winner == 'x')
    {
        printf("Winner is X\n");
    }
    else if (winner == 'O' || winner == 'o')
    {
        printf("Winner is O\n");
    }
    else if (emptyCount == 0)
    {
        printf("Match Drawn\n");
    }
    else
    {
        printf("No winner yet\n");
    }

    return 0;
}
