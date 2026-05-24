#include <iostream>

using namespace std;

char board[3][3];
char currentPlayer;

void initializeBoard() {
    char position = '1';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = position++;
        }
    }

    currentPlayer = 'X';
}

void displayBoard() {
    cout << "\n";

    for (int i = 0; i < 3; i++) {
        cout << " ";

        for (int j = 0; j < 3; j++) {
            cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << endl;

        if (i < 2)
            cout << "---|---|---" << endl;
    }

    cout << "\n";
}

bool placeMark(int choice) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = currentPlayer;
        return true;
    }

    return false;
}

bool checkWinner() {

    // Rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == currentPlayer &&
            board[i][1] == currentPlayer &&
            board[i][2] == currentPlayer)
            return true;
    }

    // Columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == currentPlayer &&
            board[1][i] == currentPlayer &&
            board[2][i] == currentPlayer)
            return true;
    }

    // Diagonals
    if (board[0][0] == currentPlayer &&
        board[1][1] == currentPlayer &&
        board[2][2] == currentPlayer)
        return true;

    if (board[0][2] == currentPlayer &&
        board[1][1] == currentPlayer &&
        board[2][0] == currentPlayer)
        return true;

    return false;
}

bool checkDraw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }

    return true;
}

void switchPlayer() {
    if (currentPlayer == 'X')
        currentPlayer = 'O';
    else
        currentPlayer = 'X';
}

int main() {
    char replay;

    do {
        initializeBoard();

        int choice;
        bool gameOver = false;

        cout << "\n===== TIC TAC TOE GAME =====\n";

        while (!gameOver) {
            displayBoard();

            cout << "Player " << currentPlayer
                 << ", Enter Position (1-9): ";

            cin >> choice;

            if (choice < 1 || choice > 9) {
                cout << "Invalid Position!\n";
                continue;
            }

            if (!placeMark(choice)) {
                cout << "Position Already Taken!\n";
                continue;
            }

            if (checkWinner()) {
                displayBoard();
                cout << "Player "
                     << currentPlayer
                     << " Wins!\n";

                gameOver = true;
            }
            else if (checkDraw()) {
                displayBoard();
                cout << "Game Draw!\n";

                gameOver = true;
            }
            else {
                switchPlayer();
            }
        }

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

    } while (replay == 'Y' || replay == 'y');

    cout << "\nThank You For Playing!\n";

    return 0;
}
