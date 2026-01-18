#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "board.h"
#include "io.h"

void replay_game() {
    // 记录时间，用于存档的文件名
    time_t now;
    struct tm *tm_info;
    char timestamp[50];
    // 把当前事件写入 now
    time(&now);
    // 本地时间而非 UTC 时间
    tm_info = localtime(&now);
    strftime(timestamp, sizeof(timestamp), "replay_%Y%m%d%H%M%S.txt", tm_info);
    FILE *fp = fopen(timestamp, "w");
    for (int i = 0; i <= zindex; i++) {
        chessBoard[i][0][0] = (chessBoard[i][0][0] % 2 == 1) ? 1 : 2;
        fprintf(fp, "%d\n", chessBoard[i][0][0]);
        for (int x = 1; x <= 8; x++) {
            for (int y = 1; y <= 8; y++) {
                fprintf(fp, "%d ", chessBoard[i][x][y]);
            }
            fprintf(fp, "\n");
        }
    }
    fclose(fp);
    printf("您的对局历史记录已被保存到文件`%s`中\n", timestamp);
    printf("若想进行复盘操作, 请输入 `replay` : ");
    scanf("%s", commandStr);
    if (strcmp(commandStr, "replay") == 0) {
        int tempZindex = zindex;
        hintOn = false;
        // 用zindex做循环变量是因为打印棋盘中有需要用zindex，不打印最后一层是因为那是一个没有落子的新层
        for (zindex = 0; zindex <= tempZindex-1; zindex++) {
            // 0 保证不会打印出提示
            depict_chess_board(0); 
            printf("⽬前⽐分 -> ⿊(\u25CF): %d ⽩(\u25CB): %d\n", numBlack[zindex], numWhite[zindex]);
            #ifdef _WIN32
                // Sleep 的单位是毫秒
                Sleep(2000);
            #else
                // usleep 用微秒
                usleep(2000 * 1000);
            #endif
        }
        printf("复盘结束, 祝您游玩愉快!\n");
    }
    else {
        printf("没有检测到`replay`命令, 退出程序, 期待下次与您的相遇!\n");
    }
}