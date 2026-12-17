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

        // 使用 ANSI 白色背景來畫出實心方塊，避免編碼亂碼
        const string WHITE_BLOCK = "\033[47m \033[0m";
        const string WHITE_LINE  = "\033[47m           \033[0m"; // 11格寬

        cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
        cout << "Player 1 (X) - Player 2 (O)" << endl << endl;

        for (int row = 0; row < 3; ++row) {
            int index = row * 3;

            cout << "   " << WHITE_BLOCK << "   " << WHITE_BLOCK << "   " << endl;

            cout << " " << board[index] << " " << WHITE_BLOCK
                 << " " << board[index + 1] << " " << WHITE_BLOCK
                 << " " << board[index + 2] << " " << endl;

            cout << "   " << WHITE_BLOCK << "   " << WHITE_BLOCK << "   " << endl;

            if (row < 2) {
                cout << WHITE_LINE << endl;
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
                cout << "==>Player " << currentPlayer << " win" << endl;
                break;
            }

            if (isDraw()) {
                drawBoard();
                cout << "==>Game draw" << endl;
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
