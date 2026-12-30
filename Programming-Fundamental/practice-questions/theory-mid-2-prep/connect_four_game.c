/*
 * Question (Connect Four Game):
 * Implement Connect Four on a 6 x 7 board: the player (R) plays against the
 * computer (Y), which picks a random non-full column. Each move drops a disc
 * into the lowest empty cell of the chosen column.
 * After each move check for 4 in a row horizontally, vertically and on both
 * diagonals, or a draw when the board is full. Ask to play again at the end.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    char board[6][7];
    int rows = 6, cols = 7;
    int i, j;
    char winner = 'N';
    int full, col;
    int playerTurn;
    char playAgain;

    srand(time(0));

    do
    {
        for (i = 0; i < rows; i++)
        {
            for (j = 0; j < cols; j++)
            {
                board[i][j] = ' ';
            }
        }

        playerTurn = 1;
        winner = 'N';

        printf("\n=============================\n");
        printf("     CONNECT FOUR GAME\n");
        printf("=============================\n");

        while (winner == 'N')
        {
            printf("\n");
            for (i = 0; i < rows; i++)
            {
                printf("|");
                for (j = 0; j < cols; j++)
                {
                    printf(" %c |", board[i][j]);
                }
                printf("\n");
            }
            for (j = 0; j < cols; j++)
            {
                printf("  %d ", j);
            }
            printf("\n");

            if (playerTurn == 1)
            {
                printf("\nYour turn (R). Choose column (0-%d): ", cols - 1);
                scanf("%d", &col);

                while (col < 0 || col >= cols || board[0][col] != ' ')
                {
                    printf("Invalid column! Try again: ");
                    scanf("%d", &col);
                }

                for (i = rows - 1; i >= 0; i--)
                {
                    if (board[i][col] == ' ')
                    {
                        board[i][col] = 'R';
                        break;
                    }
                }
            }
            else
            {
                do
                {
                    col = rand() % cols;
                } while (board[0][col] != ' ');

                printf("\nComputer (Y) chooses column %d\n", col);

                for (i = rows - 1; i >= 0; i--)
                {
                    if (board[i][col] == ' ')
                    {
                        board[i][col] = 'Y';
                        break;
                    }
                }
            }

            winner = 'N';

            // --- Check Horizontal ---
            for (i = 0; i < 6 && winner == 'N'; i++)
            {
                for (j = 0; j < 4 && winner == 'N'; j++)
                {
                    if (board[i][j] != ' ' &&
                        board[i][j] == board[i][j + 1] &&
                        board[i][j] == board[i][j + 2] &&
                        board[i][j] == board[i][j + 3])
                    {
                        winner = board[i][j];
                    }
                }
            }

            // --- Check Vertical ---
            for (j = 0; j < 7 && winner == 'N'; j++)
            {
                for (i = 0; i < 3 && winner == 'N'; i++)
                {
                    if (board[i][j] != ' ' &&
                        board[i][j] == board[i + 1][j] &&
                        board[i][j] == board[i + 2][j] &&
                        board[i][j] == board[i + 3][j])
                    {
                        winner = board[i][j];
                    }
                }
            }

            // --- Check Diagonal (top-left to bottom-right) ---
            for (i = 0; i < 3 && winner == 'N'; i++)
            {
                for (j = 0; j < 4 && winner == 'N'; j++)
                {
                    if (board[i][j] != ' ' &&
                        board[i][j] == board[i + 1][j + 1] &&
                        board[i][j] == board[i + 2][j + 2] &&
                        board[i][j] == board[i + 3][j + 3])
                    {
                        winner = board[i][j];
                    }
                }
            }

            // --- Check Diagonal (bottom-left to top-right) ---
            for (i = 3; i < 6 && winner == 'N'; i++)
            {
                for (j = 0; j < 4 && winner == 'N'; j++)
                {
                    if (board[i][j] != ' ' &&
                        board[i][j] == board[i - 1][j + 1] &&
                        board[i][j] == board[i - 2][j + 2] &&
                        board[i][j] == board[i - 3][j + 3])
                    {
                        winner = board[i][j];
                    }
                }
            }

            // --- Check for Draw ---
            full = 1;
            for (j = 0; j < cols; j++)
            {
                if (board[0][j] == ' ')
                    full = 0;
            }
            if (full && winner == 'N')
                winner = 'D';

            // --- Display Result ---
            if (winner == 'R')
            {
                printf("\nYou (R) win!\n");
                break;
            }
            else if (winner == 'Y')
            {
                printf("\nComputer (Y) wins!\n");
                break;
            }
            else if (winner == 'D')
            {
                printf("\nIt's a draw!\n");
                break;
            }

            playerTurn = !playerTurn;
        }

        printf("\nPlay again? (y/n): ");
        scanf(" %c", &playAgain);

    } while (playAgain == 'y' || playAgain == 'Y');

    printf("\nThanks for playing!\n");
    return 0;
}
