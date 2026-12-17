#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer;
    string errorMsg;

    void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    void drawBoard() {
        clearScreen();

        cout << "-- Tic Tac Toe --" << endl;
        cout << "Player 1 (X) - Player 2 (O)" << endl << endl;

        for (int row = 0; row < 3; ++row) {
            cout << "   |   |   " << endl;

            int index = row * 3;

            cout << " " << board[index]
                 << " | " << board[index + 1]
                 << " | " << board[index + 2] << endl;

            cout << "   |   |   " << endl;

            if (row < 2) {
                cout << "---+---+---" << endl;
            }
        }

        cout << endl;
    }

    bool checkWin(char mark) {
        const int winLines[8][3] = {
            {0, 1, 2},
            {3, 4, 5},
            {6, 7, 8},
            {0, 3, 6},
            {1, 4, 7},
            {2, 5, 8},
            {0, 4, 8},
            {2, 4, 6}
        };

        for (int i = 0; i < 8; ++i) {
            if (board[winLines[i][0]] == mark &&
                board[winLines[i][1]] == mark &&
                board[winLines[i][2]] == mark) {
                return true;
            }
        }

        return false;
    }

    bool isDraw() {
        for (int i = 0; i < 9; ++i) {
            if (board[i] != 'X' && board[i] != 'O') {
                return false;
            }
        }

        return true;
    }

public:
    TicTacToe() {
        reset();
    }

    void reset() {
        for (int i = 0; i < 9; ++i) {
            board[i] = static_cast<char>('1' + i);
        }

        currentPlayer = 1;
        errorMsg = "";
    }

    void play() {
        reset();

        while (true) {
            drawBoard();

            if (!errorMsg.empty()) {
                cout << errorMsg << endl << endl;
                errorMsg = "";
            }

            char mark = currentPlayer == 1 ? 'X' : 'O';

            cout << "Player " << currentPlayer
                 << "，請輸入「1~9」的數字: ";

            int position;

            if (!(cin >> position)) {
                cin.clear();
                cin.ignore(10000, '\n');
                errorMsg = "輸入錯誤，請重新輸入 1~9 的數字！";
                continue;
            }

            if (position < 1 || position > 9) {
                errorMsg = "輸入超出範圍（1~9），請重新輸入！";
                continue;
            }

            if (board[position - 1] == 'X' ||
                board[position - 1] == 'O') {
                errorMsg = "該位置已有棋子，請重新輸入！";
                continue;
            }

            board[position - 1] = mark;

            if (checkWin(mark)) {
                drawBoard();
                cout << "--> Player " << currentPlayer << " win" << endl;
                break;
            }

            if (isDraw()) {
                drawBoard();
                cout << "--> Game draw" << endl;
                break;
            }

            currentPlayer = currentPlayer == 1 ? 2 : 1;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();

    return 0;
}
