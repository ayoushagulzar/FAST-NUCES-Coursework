#include <stdio.h>

char board[3][3];

void inputGrid() {
    printf("Enter the Tic-Tac-Toe board (X, O, or _ for empty):\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            scanf(" %c", &board[i][j]);
        }
    }
}

int printGrid() {
    int emptyspace = 0;
    printf("\n=== Board ===\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c", board[i][j]);
            if (board[i][j] == '_') {
                emptyspace++;
            }
        }
        printf("\n");
    }
    printf("Available Moves = %d\n", emptyspace);
    return emptyspace;  // Return empty spaces for main
}

char checkWinner() {
    char winner = 'N';

    // Rows Check
    for (int i = 0; i < 3 && winner == 'N'; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != '_') {
            winner = board[i][0];
        }
    }

    // Columns Check
    for (int j = 0; j < 3 && winner == 'N'; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != '_') {
            winner = board[0][j];
        }
    }

    // Left Diagonal Check
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != '_') {
        winner = board[0][0];
    }

    // Right Diagonal Check (Fixed)
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != '_') {
        winner = board[0][2];
    }

    return winner;
}

int main() {
    inputGrid();
    int emptySpaces = printGrid();
    char winner = checkWinner();

    if (winner == 'X' || winner == 'x') {
        printf("Winner is X\n");
    } else if (winner == 'O' || winner == 'o') {
        printf("Winner is O\n");
    } else if (emptySpaces == 0) {
        printf("Match Drawn\n");
    } else {
        printf("No winner yet\n");
    }

    return 0;
}
