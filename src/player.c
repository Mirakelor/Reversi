#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "player.h"
#include "board.h"
#include "mcts.h"

// 判断是否是角落位置
bool is_corner(int x, int y) {
    return (x == 1 && y == 1) ||
           (x == 1 && y == 8) ||
           (x == 8 && y == 1) ||
           (x == 8 && y == 8);
}

// 判断是否是X位置
bool is_x_square(int x, int y) {
    return (x == 2 && y == 2) ||
           (x == 2 && y == 7) ||
           (x == 7 && y == 2) ||
           (x == 7 && y == 7);
}

// 判断是否是C位置
bool is_c_square(int x, int y) {
    return (x == 1 && y == 2) || (x == 2 && y == 1) ||
           (x == 1 && y == 7) || (x == 2 && y == 8) ||
           (x == 8 && y == 2) || (x == 7 && y == 1) ||
           (x == 8 && y == 7) || (x == 7 && y == 8);
}

// AI执白
char* get_robot_white_move() {
    // 以与用户输入相同的方式返回，便于后续处理
    char* xAxis[] = {"", "a", "b", "c", "d", "e", "f", "g", "h"}; 
    char* yAxis[] = {"", "1", "2", "3", "4", "5", "6", "7", "8"}; 
    static char tempStr[8];
    // 策略一：随机返回合法位置
    if (mode == '1') {
        int t = rand() % validPositionX[2][0] + 1;
        strcpy(tempStr, xAxis[validPositionY[2][t]]);
        strcat(tempStr, yAxis[validPositionX[2][t]]);
        return tempStr;
    }
    // 策略二：贪心
    if (mode == '2') {
        int x = 0, y = 0, maxReverse = 0;
        for (int i = 1; i <= validPositionX[2][0]; i++) {
            if (chessReverseNum[zindex][validPositionX[2][i]][validPositionY[2][i]] > maxReverse || 
                (chessReverseNum[zindex][validPositionX[2][i]][validPositionY[2][i]] == maxReverse && rand() % 2 == 0)) {
                x = validPositionX[2][i];
                y = validPositionY[2][i];
                maxReverse = chessReverseNum[zindex][validPositionX[2][i]][validPositionY[2][i]];
            }
        }
        strcpy(tempStr, xAxis[y]);
        strcat(tempStr, yAxis[x]);
        return tempStr;
    }
    // 策略三：角落优先，避开X，C位置，在此基础上贪心
    if (mode == '3') {
        int best_x = 0, best_y = 0, best_score = 0;
        for (int i = 1; i <= validPositionX[2][0]; i++) {
            if (is_corner(validPositionX[2][i], validPositionY[2][i]))
                if (chessReverseNum[zindex][validPositionX[2][i]][validPositionY[2][i]] > best_score || 
                    (chessReverseNum[zindex][validPositionX[2][i]][validPositionY[2][i]] == best_score && rand() % 2 == 0)) {
                    best_x = validPositionX[2][i];
                    best_y = validPositionY[2][i];
                    best_score = chessReverseNum[zindex][validPositionX[2][i]][validPositionY[2][i]];
                }
        }
        if (best_x != 0) {
            strcpy(tempStr, xAxis[best_y]);
            strcat(tempStr, yAxis[best_x]);
            return tempStr;
        }
        for (int i = 1; i <= validPositionX[2][0]; i++) {
            int x = validPositionX[2][i];
            int y = validPositionY[2][i];
            if (is_x_square(x, y)) {
                continue;
            }
            if (is_c_square(x, y)) {
                continue;
            }
            int rev = chessReverseNum[zindex][x][y];
            if (rev > best_score) {
                best_score = rev;
                best_x = x;
                best_y = y;
            }
        }
        if (best_x == 0) {
            for (int i = 1; i <= validPositionX[2][0]; i++) {
                int x = validPositionX[2][i];
                int y = validPositionY[2][i];
                int rev = chessReverseNum[zindex][x][y];
                if (rev > best_score) {
                    best_score = rev;
                    best_x = x;
                    best_y = y;
                }
            }
        }
        strcpy(tempStr, xAxis[best_y]);
        strcat(tempStr, yAxis[best_x]);
        return tempStr;
    }
    // 策略四：MCTS算法
    if (mode == '4') {
        char* best_move = mcts_get_best_move(
            chessBoard[zindex],
            numBlack[zindex],
            numWhite[zindex]
        );
        strcpy(tempStr, best_move);
        return tempStr;
    }
    strcpy(tempStr, "pass");
    return tempStr;
}