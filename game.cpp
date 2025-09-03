#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

char board[3][3];

// Initialize the board
void initializeBoard() {
    char start = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = start++;
}

// Display the board
void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

// Check if player has won
bool checkWin(char player) {
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;
    return false;
}

// Check if board is full (draw)
bool checkDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}

// Try to find a winning or blocking move
bool tryMove(char symbol) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                char temp = board[i][j];
                board[i][j] = symbol;
                if (checkWin(symbol)) return true; // Found winning/blocking move
                board[i][j] = temp; // Undo move
            }
        }
    }
    return false;
}

// Smart Computer move
void computerMove(char computerSymbol, char userSymbol) {
    // 1. Try to win
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                char temp = board[i][j];
                board[i][j] = computerSymbol;
                if (checkWin(computerSymbol)) {
                    cout << "Computer chose position " << temp << " (winning move)\n";
                    return;
                }
                board[i][j] = temp;
            }
        }
    }

    // 2. Block user
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                char temp = board[i][j];
                board[i][j] = userSymbol;
                if (checkWin(userSymbol)) {
                    board[i][j] = computerSymbol;
                    cout << "Computer chose position " << temp << " (blocking move)\n";
                    return;
                }
                board[i][j] = temp;
            }
        }
    }

    // 3. Take center if free
    if (board[1][1] != 'X' && board[1][1] != 'O') {
        cout << "Computer chose position 5 (center)\n";
        board[1][1] = computerSymbol;
        return;
    }

    // 4. Take a corner if free
    int corners[4][2] = {{0,0},{0,2},{2,0},{2,2}};
    for (int i = 0; i < 4; i++) {
        int r = corners[i][0], c = corners[i][1];
        if (board[r][c] != 'X' && board[r][c] != 'O') {
            cout << "Computer chose position " << board[r][c] << " (corner)\n";
            board[r][c] = computerSymbol;
            return;
        }
    }

    // 5. Take any side
    int sides[4][2] = {{0,1},{1,0},{1,2},{2,1}};
    for (int i = 0; i < 4; i++) {
        int r = sides[i][0], c = sides[i][1];
        if (board[r][c] != 'X' && board[r][c] != 'O') {
            cout << "Computer chose position " << board[r][c] << " (side)\n";
            board[r][c] = computerSymbol;
            return;
        }
    }
}

int main() {
    int choice, row, col;
    char userSymbol, computerSymbol, currentPlayer;

    initializeBoard();
    cout << "Tic Tac Toe Game (You vs Smart Computer)\n";

    // Let user choose symbol
    cout << "Do you want to be X or O? Enter X or O: ";
    cin >> userSymbol;

    if (userSymbol == 'X' || userSymbol == 'x') {
        userSymbol = 'X';
        computerSymbol = 'O';
    } else {
        userSymbol = 'O';
        computerSymbol = 'X';
    }

    cout << "You are " << userSymbol << ", Computer is " << computerSymbol << ".\n";
    cout << "X always starts first!\n";

    currentPlayer = 'X'; // X always starts

    while (true) {
        displayBoard();

        if (currentPlayer == userSymbol) {
            // Human's turn
            cout << "Your turn. Enter a number (1-9): ";
            cin >> choice;

            if (choice < 1 || choice > 9) {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            row = (choice - 1) / 3;
            col = (choice - 1) % 3;

            if (board[row][col] == 'X' || board[row][col] == 'O') {
                cout << "That spot is already taken! Try again.\n";
                continue;
            }

            board[row][col] = userSymbol;
        } else {
            // Computer's turn
            computerMove(computerSymbol, userSymbol);
        }

        // Check win
        if (checkWin(currentPlayer)) {
            displayBoard();
            if (currentPlayer == userSymbol)
                cout << "🎉 Congratulations! You win!\n";
            else
                cout << "💻 Computer wins! Better luck next time.\n";
            break;
        }

        // Check draw
        if (checkDraw()) {
            displayBoard();
            cout << "It's a draw!\n";
            break;
        }

        // Switch turn
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}