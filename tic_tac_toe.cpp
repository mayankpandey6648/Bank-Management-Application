/*
    Mini Game Project - Tic Tac Toe
    ---------------------------------
    A console-based two-player Tic Tac Toe game in C++ demonstrating
    loops, arrays, and conditional logic. Features a dynamically
    redrawn board, full win/draw detection, and a replay option.

*/

#include <iostream>
#include <limits>
#include <string>

using namespace std;

const char EMPTY_CELL = ' ';
const int BOARD_SIZE = 3;

// Print the current board using the 3x3 char array

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    cout << "\n";
    for (int row = 0; row < BOARD_SIZE; row++) {
        cout << "  ";
        for (int col = 0; col < BOARD_SIZE; col++) {
            cout << " " << board[row][col] << " ";
            if (col < BOARD_SIZE - 1) cout << "|";
        }
        cout << "\n";
        if (row < BOARD_SIZE - 1) {
            cout << "  -----------\n";
        }
    }
    cout << "\n";
}

// Show the numbered reference grid so players know which
// number corresponds to which cell (1-9)

void printReferenceGrid() {
    cout << "\nPositions are numbered like this:\n";
    cout << "   1 | 2 | 3\n";
    cout << "  -----------\n";
    cout << "   4 | 5 | 6\n";
    cout << "  -----------\n";
    cout << "   7 | 8 | 9\n\n";
}

// Reset the board to all empty cells

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board[row][col] = EMPTY_CELL;
        }
    }
}

// Convert a 1-9 move number into row/col indices

void moveToRowCol(int move, int& row, int& col) {
    row = (move - 1) / BOARD_SIZE;
    col = (move - 1) % BOARD_SIZE;
}

// Get a valid move from the current player (1-9, unoccupied cell)

int getPlayerMove(char board[BOARD_SIZE][BOARD_SIZE], char currentPlayer) {
    int move;
    int row, col;

    while (true) {
        cout << "Player " << currentPlayer << ", enter your move (1-9): ";

        if (!(cin >> move)) {
            cout << "Invalid input. Please enter a number between 1 and 9.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (move < 1 || move > 9) {
            cout << "Out of range. Please enter a number between 1 and 9.\n";
            continue;
        }

        moveToRowCol(move, row, col);

        if (board[row][col] != EMPTY_CELL) {
            cout << "That cell is already taken. Choose another.\n";
            continue;
        }

        return move;
    }
}

// Check all rows, columns, and diagonals for a winner

bool checkWin(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    // Check rows and columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        bool rowWin = true, colWin = true;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != player) rowWin = false;
            if (board[j][i] != player) colWin = false;
        }
        if (rowWin || colWin) return true;
    }

    // Check diagonals
    bool diag1 = true, diag2 = true;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][i] != player) diag1 = false;
        if (board[i][BOARD_SIZE - 1 - i] != player) diag2 = false;
    }

    return diag1 || diag2;
}

// Check whether the board is completely full (draw condition)

bool isBoardFull(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == EMPTY_CELL) return false;
        }
    }
    return true;
}

// Play a single round of Tic Tac Toe; returns the winning
// character ('X' or 'O'), or ' ' if the game ended in a draw

char playRound() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);

    char currentPlayer = 'X';
    int movesPlayed = 0;

    printReferenceGrid();

    while (true) {
        printBoard(board);

        int move = getPlayerMove(board, currentPlayer);
        int row, col;
        moveToRowCol(move, row, col);
        board[row][col] = currentPlayer;
        movesPlayed++;

        if (checkWin(board, currentPlayer)) {
            printBoard(board);
            cout << "*** Player " << currentPlayer << " wins! ***\n";
            return currentPlayer;
        }

        if (isBoardFull(board)) {
            printBoard(board);
            cout << "*** It's a draw! ***\n";
            return EMPTY_CELL;
        }

        // Switch player
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}


// Ask the player if they want to play again

bool askReplay() {
    char choice;
    while (true) {
        cout << "\nPlay again? (y/n): ";
        cin >> choice;
        choice = tolower(choice);
        if (choice == 'y') return true;
        if (choice == 'n') return false;
        cout << "Please enter 'y' or 'n'.\n";
    }
}

// Main function: game loop with replay support and running score

int main() {
    int scoreX = 0, scoreO = 0, draws = 0;

    cout << "====\n";
    cout << "         TIC TAC TOE\n";
    cout << "====\n";
    cout << "Two players take turns as X and O.\n";

    bool playAgain = true;
    while (playAgain) {
        char winner = playRound();

        if (winner == 'X') scoreX++;
        else if (winner == 'O') scoreO++;
        else draws++;

        cout << "\n--- Score ---\n";
        cout << "Player X: " << scoreX << "   Player O: " << scoreO
             << "   Draws: " << draws << "\n";

        playAgain = askReplay();
    }

    cout << "\nThanks for playing! Final score:\n";
    cout << "Player X: " << scoreX << "   Player O: " << scoreO
         << "   Draws: " << draws << "\n";

    return 0;
}
