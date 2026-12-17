
#include <iostream>
#include <limits>
using namespace std;

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

// 顯示棋盤


void displayBoard() {
    cout << "\n";

    // 第一列
    cout << "       █       █       \n";
    cout << "   " << board[0][0] << "   █   "
         << board[0][1] << "   █   "
         << board[0][2] << "\n";
    cout << "       █       █       \n";

    // 橫線
    cout << "███████████████████████\n";

    // 第二列
    cout << "       █       █       \n";
    cout << "   " << board[1][0] << "   █   "
         << board[1][1] << "   █   "
         << board[1][2] << "\n";
    cout << "       █       █       \n";

    // 橫線
    cout << "███████████████████████\n";

    // 第三列
    cout << "       █       █       \n";
    cout << "   " << board[2][0] << "   █   "
         << board[2][1] << "   █   "
         << board[2][2] << "\n";
    cout << "       █       █       \n\n";
}


// 判斷是否有人獲勝
bool checkWin(char player) {

    // 檢查橫列
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player) {
            return true;
        }
    }

    // 檢查直行
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player) {
            return true;
        }
    }

    // 檢查對角線
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player) {
        return true;
    }

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player) {
        return true;
    }

    return false;
}

// 判斷是否平手
bool checkDraw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' &&
                board[i][j] != 'O') {
                return false;
            }
        }
    }
    return true;
}

// 玩家下棋
bool makeMove(int position, char player) {

    if (position < 1 || position > 9) {
        return false;
    }

    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    // 檢查位置是否已經被使用
    if (board[row][col] == 'X' ||
        board[row][col] == 'O') {
        return false;
    }

    board[row][col] = player;
    return true;
}

int main() {

    char currentPlayer = 'X';
    int position;

    cout << " --  TIC TAC TOE -- CSIE@CGU\n";

    cout << "Player 1 (X) - Player 2 (O) \n";

    while (true) {

        displayBoard();

        if (currentPlayer == 'X') {
            cout << "Player 1，請輸入『1-9』的數字：";
        } else {
            cout << "Player 2，請輸入『1-9』的數字：";
        }

        // 防止輸入非整數
        if (!(cin >> position)) {
            cout << "Invalid input! Please enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // 嘗試下棋
        if (!makeMove(position, currentPlayer)) {
            cout << "\n請重新輸入下一步\n";
            continue;
        }

        // 判斷勝利
        if (checkWin(currentPlayer)) {
            displayBoard();
            cout << "==>Player " << currentPlayer
                 << " WINS!\n";
            break;
        }

        // 判斷平手
        if (checkDraw()) {
            displayBoard();
            cout << "==>Game draw\n";
            break;
        }

        // 切換玩家
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    cout << "Game Over!\n";

    return 0;
}
