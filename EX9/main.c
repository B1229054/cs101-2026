#include <iostream>
#include <cstdlib>

using namespace std;

class TicTacToe {
private:
    char board[9];     // 儲存 1~9 位置顯示字元（初始為 '1' ~ '9'，下棋後變為 'X' 或 'O'）
    int currentPlayer;   // 1 代表 Player 1 (X)，2 代表 Player 2 (O)
    string errorMsg;   // 儲存輸入錯誤時的提示訊息

    // 清空畫面（相容 Windows 與 Unix-like 環境）
    void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    // 繪製井字棋盤與標題資訊
    void drawBoard() {
        clearScreen();
        cout << "-- Tic Tac Toe --" << endl;
        cout << "Player 1 (X) - Player 2 (O)" << endl << endl;

        for (int row = 0; row < 3; ++row) {
            // 上方垂直線段
            cout << "   |   |   " << endl;

            // 中間數字或棋子列
            int idx = row * 3;
            cout << " " << board[idx] << " | " << board[idx + 1] << " | " << board[idx + 2] << " " << endl;

            // 下方垂直線段
            cout << "   |   |   " << endl;

            // 橫向分隔線（前兩列下方）
            if (row < 2) {
                cout << "---+---+---" << endl;
            }
        }
        cout << endl;
    }

    // 判斷目前玩家是否獲勝
    bool checkWin(char mark) {
        const int winLines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // 橫列
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // 直行
            {0, 4, 8}, {2, 4, 6}             // 斜線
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

    // 判斷是否已無空位（平手）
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

    // 初始化 / 重置棋盤
    void reset() {
        for (int i = 0; i < 9; ++i) {
            board[i] = static_cast<char>('1' + i);
        }
        currentPlayer = 1;
        errorMsg = "";
    }

    // 執行一局遊戲
    void play() {
        reset();

        while (true) {
            drawBoard();

            char mark = (currentPlayer == 1) ? 'X' : 'O';
            cout << "Player " << currentPlayer << "，請輸入「1~9」的數字: ";

            if (!errorMsg.empty()) {
                cout << endl << errorMsg << endl;
                errorMsg = "";
            }

            int pos;
            if (!(cin >> pos)) {
                // 處理非數字輸入，避免無窮迴圈
                cin.clear();
                cin.ignore(10000, '\n');
                errorMsg = "輸入錯誤，請重新輸入 1~9 的數字！";
                continue;
            }

            // 檢查範圍與是否已被佔用
            if (pos < 1 || pos > 9) {
                errorMsg = "輸入超出範圍（1~9），請重新輸入！";
                continue;
            }

            if (board[pos - 1] == 'X' || board[pos - 1] == 'O') {
                errorMsg = "該位置已有棋子，請重新輸入！";
                continue;
            }

            // 落子
            board[pos - 1] = mark;

            // 檢查勝負與和局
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

            // 切換玩家
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
