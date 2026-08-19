#include <iostream>
#include <vector>
#include <limits>

using namespace std;

// Function prototypes
void displayBoard(const vector<vector<char>>& board);
bool makeMove(vector<vector<char>>& board, int cell, char currentPlayer);
bool checkWin(const vector<vector<char>>& board, char player);
bool checkDraw(const vector<vector<char>>& board);
void resetBoard(vector<vector<char>>& board);

int main() {
    char playAgain = 'y';

    cout << "=========================================\n";
    cout << "          TIC TAC TOE MINI GAME          \n";
    cout << "=========================================\n";

    while (playAgain == 'y' || playAgain == 'Y') {
        // Initialize 3x3 board with numbers 1-9 for easy position selection
        vector<vector<char>> board = {
            {'1', '2', '3'},
            {'4', '5', '6'},
            {'7', '8', '9'}
        };

        char currentPlayer = 'X';
        bool gameOver = false;

        while (!gameOver) {
            displayBoard(board);

            int choice;
            cout << "Player " << currentPlayer << ", enter cell number (1-9): ";
            
            if (!(cin >> choice)) {
                cout << "Invalid input! Please enter a number between 1 and 9.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            if (choice < 1 || choice > 9) {
                cout << "Invalid cell number! Choose a number between 1 and 9.\n";
                continue;
            }

            if (!makeMove(board, choice, currentPlayer)) {
                cout << "That position is already taken! Try another one.\n";
                continue;
            }

            // Check for Win
            if (checkWin(board, currentPlayer)) {
                displayBoard(board);
                cout << "🎉 Congratulations! Player " << currentPlayer << " WINS!\n";
                gameOver = true;
            } 
            // Check for Draw
            else if (checkDraw(board)) {
                displayBoard(board);
                cout << "🤝 It's a DRAW! Well played both.\n";
                gameOver = true;
            } 
            // Switch Player
            else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;
        cout << "\n";
    }

    cout << "Thanks for playing! Goodbye!\n";
    return 0;
}

// Render the current 3x3 game board
void displayBoard(const vector<vector<char>>& board) {
    cout << "\n";
    cout << "     |     |     \n";
    cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "  \n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "  \n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "  \n";
    cout << "     |     |     \n\n";
}

// Maps 1-9 to board row/col and places player mark if valid
bool makeMove(vector<vector<char>>& board, int cell, char currentPlayer) {
    int row = (cell - 1) / 3;
    int col = (cell - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = currentPlayer;
        return true;
    }
    return false;
}

// Check 3 rows, 3 columns, and 2 diagonals
bool checkWin(const vector<vector<char>>& board, char p) {
    // Rows and Columns
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == p && board[i][1] == p && board[i][2] == p) ||
            (board[0][i] == p && board[1][i] == p && board[2][i] == p)) {
            return true;
        }
    }
    // Diagonals
    if ((board[0][0] == p && board[1][1] == p && board[2][2] == p) ||
        (board[0][2] == p && board[1][1] == p && board[2][0] == p)) {
        return true;
    }

    return false;
}

// Check if all cells are filled without a win
bool checkDraw(const vector<vector<char>>& board) {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] != 'X' && board[r][c] != 'O') {
                return false; // Still empty spaces left
            }
        }
    }
    return true;
}