#include <stdio.h>

char board[3][3];

// Function to initialize the board
void initializeBoard() {
    int i, j;

    for(i = 0; i < 3; i++)
        for(j = 0; j < 3; j++)
            board[i][j] = ' ';
}

// Function to print the board
void printBoard() {
    int i;

    printf("\n");
    for(i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);

        if(i < 2)
            printf("\n---|---|---\n");
    }
    printf("\n");
}

// Function to check if a player has won
int checkWin() {
    int i;

    for(i = 0; i < 3; i++) {
        // Check rows
        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2] &&
           board[i][0] != ' ')
            return 1;

        // Check columns
        if(board[0][i] == board[1][i] &&
           board[1][i] == board[2][i] &&
           board[0][i] != ' ')
            return 1;
    }

    // Check diagonals
    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2] &&
       board[0][0] != ' ')
        return 1;

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0] &&
       board[0][2] != ' ')
        return 1;

    return 0;
}

// Function to check if the game is a draw
int checkDraw() {
    int i, j;

    for(i = 0; i < 3; i++)
        for(j = 0; j < 3; j++)
            if(board[i][j] == ' ')
                return 0;

    return 1;
}

int main() {
    int row, col;
    int status;
    int ch;
    char player = 'X';

    initializeBoard();

    while(1) {
        printBoard();

        printf("Player %c, enter row and column (0, 1, or 2): ", player);

        status = scanf("%d %d", &row, &col);

        // Handle non-numeric input or end of input
        if(status != 2) {
            if(status == EOF)
                break;

            printf("Invalid input! Enter two numbers.\n");

            while((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        // Validate move
        if(row < 0 || row > 2 || col < 0 || col > 2 ||
           board[row][col] != ' ') {
            printf("Invalid move, try again!\n");
            continue;
        }

        board[row][col] = player;

        // Check for win
        if(checkWin()) {
            printBoard();
            printf("Player %c wins!\n", player);
            break;
        }

        // Check for draw
        if(checkDraw()) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }

        // Switch player
        player = (player == 'X') ? 'O' : 'X';
    }

    return 0;
}
