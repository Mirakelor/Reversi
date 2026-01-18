#include <stdio.h>
#include <string.h>
#include "game.h"
#include "board.h"
#include "io.h"

// 打印棋盘纵坐标和最上面一行边框
void upper_edge() { 
    printf("    a   b   c   d   e   f   g   h\n");
    printf("  \u250C");
    for (int i = 1; i <= 7; i++)
        printf("\u2500\u2500\u2500\u252C");
    printf("\u2500\u2500\u2500\u2510\n");
}

// 打印中间竖线和棋子
void column_bar_with_chess_pieces(int rowNumber) {
    printf("%d ", rowNumber);
    for (int i = 1; i <= 8; i++) {
        // 1 代表黑子
        if (tempBoard[rowNumber][i] == 1)
            printf("\u2502 \u25CF ");
        // 2 代表白子
        else if (tempBoard[rowNumber][i] == 2)
            printf("\u2502 \u25CB ");
        // 小于 0 代表提示模式打开了且这个位置可以落子
        else if (tempBoard[rowNumber][i] < 0)
            printf("\u2502[%d]", chessReverseNum[zindex][rowNumber][i]);
        else
            printf("\u2502   ");
    }
    printf("\u2502\n");
}

// 打印中间横线
void middle_bar() { 
    printf("  \u251C");
    for (int i = 1; i <= 7; i++)
        printf("\u2500\u2500\u2500\u253C");
    printf("\u2500\u2500\u2500\u2524\n");
}

// 打印最下面一行横线
void bottom_edge() { 
    printf("  \u2514");
    for (int i = 1; i <= 7; i++)
        printf("\u2500\u2500\u2500\u2534");
    printf("\u2500\u2500\u2500\u2518\n");
}

// 打印棋盘
void depict_chess_board(int k) {
    for (int i = 1; i <= 8; i++)
        for (int j = 1; j <= 8; j++) {
            tempBoard[i][j] = chessBoard[zindex][i][j];
        }
    if (hintOn) {
        // 如果提示模式打开了，那么把合法落子位置在临时棋盘上标记为负值
        for (int i = 1; i <= validPositionX[k][0]; i++) {
            tempBoard[validPositionX[k][i]][validPositionY[k][i]] = -k;
        }
    }
    upper_edge();
    for (int i = 1; i <= 7; i++) {
        column_bar_with_chess_pieces(i);
        middle_bar();
    }
    column_bar_with_chess_pieces(8);
    bottom_edge();
}