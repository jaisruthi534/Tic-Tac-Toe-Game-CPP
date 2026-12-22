
#include <iostream>
#include <limits>
using namespace std;

// Function to display the game board
void displayBoard(char board[3][3]) {
    cout << "\n";
    cout << "       TIC TAC TOE\n\n";

    for (int i = 0; i < 3; i++) {
        cout << "       ";

        for (int j = 0; j < 3; j++) {
            cout << " " << board[i][j] << " ";

            if (j < 2)
                cout << "|";
        }

        cout << "\n";

        if (i < 2)
            cout << "      ---+---+---\n";
    }

    cout << "\n";
}

// Function to check winning condition
bool checkWin(char board[3][3], char player) {

    // Check rows and columns
    for (int i = 0; i < 3; i++) {

        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    // Check diagonals
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

// Function to check draw condition
bool checkDraw(char board[3][3]) {

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] != 'X' &&
                board[i][j] != 'O')
                return false;
        }
    }

    return true;
}

// Main game function
void playGame() {

    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    char currentPlayer = 'X';
    int position;
    int row, col;

    while (true) {

        displayBoard(board);

        cout << "Player " << currentPlayer
             << ", enter position (1-9): ";

        if (!(cin >> position)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (position < 1 || position > 9) {
            cout << "Invalid position! Choose between 1 and 9.\n";
            continue;
        }

        row = (position - 1) / 3;
        col = (position - 1) % 3;

        if (board[row][col] == 'X' ||
            board[row][col] == 'O') {

            cout << "Position already occupied! Try again.\n";
            continue;
        }

        board[row][col] = currentPlayer;

        // Check winner
        if (checkWin(board, currentPlayer)) {

            displayBoard(board);

            cout << "Congratulations! Player "
                 << currentPlayer << " wins!\n";

            break;
        }

        // Check draw
        if (checkDraw(board)) {

            displayBoard(board);

            cout << "Game Draw!\n";

            break;
        }

        // Switch players
        if (currentPlayer == 'X')
            currentPlayer = 'O';
        else
            currentPlayer = 'X';
    }
}

// Main function
int main() {

    char choice;

    do {

        cout << "\n============================\n";
        cout << "       TIC TAC TOE GAME\n";
        cout << "============================\n";

        playGame();

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> choice;

    } while (choice == 'Y' || choice == 'y');

    cout << "\nThank you for playing!\n";

    return 0;
}
