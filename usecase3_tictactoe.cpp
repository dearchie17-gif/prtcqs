// USE CASE 3: Tic-Tac-Toe Game with OOP

#include <iostream>
#include <string>
using namespace std;

class Game {
private:
    char board[3][3];
    char currentPlayer;
    char winner;

    bool isBoardFull() const {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] == ' ') return false;
        return true;
    }

public:
    Game() { resetGame(); }

    void resetGame() {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                board[i][j] = ' ';
        currentPlayer = 'X';
        winner = ' ';
    }

    void printBoard() const {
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

    bool makeMove(int row, int col) {
        if (row < 0 || row > 2 || col < 0 || col > 2) {
            cout << "Invalid position! Row and col must be 0-2." << endl;
            return false;
        }
        if (board[row][col] != ' ') {
            cout << "Cell already taken! Try again." << endl;
            return false;
        }
        board[row][col] = currentPlayer;
        return true;
    }

    char checkWinner() {
        // Check rows and columns
        for (int i = 0; i < 3; i++) {
            if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2])
                return board[i][0];
            if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i])
                return board[0][i];
        }
        // Diagonals
        if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2])
            return board[0][0];
        if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0])
            return board[0][2];
        if (isBoardFull()) return 'D';  // Draw
        return ' ';  // No winner yet
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    char getCurrentPlayer() const { return currentPlayer; }

    void play() {
        cout << "=== TIC-TAC-TOE ===" << endl;
        cout << "Player X vs Player O" << endl;
        cout << "Enter row and col (0-2) to make a move." << endl;

        while (true) {
            printBoard();
            cout << "Player " << currentPlayer << "'s turn. Enter row col: ";

            int row, col;
            cin >> row >> col;

            if (!makeMove(row, col)) continue;

            char result = checkWinner();
            if (result == 'D') {
                printBoard();
                cout << "It's a DRAW!" << endl;
                break;
            } else if (result != ' ') {
                printBoard();
                cout << "Player " << result << " WINS!" << endl;
                break;
            }

            switchPlayer();
        }

        cout << "\nPlay again? (y/n): ";
        char again;
        cin >> again;
        if (again == 'y' || again == 'Y') {
            resetGame();
            play();
        }
    }
};

int main() {
    Game g;
    g.play();
    return 0;
}
