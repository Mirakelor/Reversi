#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#include "game.h"
#include "board.h"
#include "player.h"
#include "io.h"

// 全局变量定义
int validPositionX[3][129];
int validPositionY[3][129];
int numBlack[129] = {0}, numWhite[129] = {0}, redoBlack[129] = {0}, redoWhite[129] = {0};
int zindex = 1, cheat = 0, constantCheat = 0, redo = 0, reverseNumFinal = 0; 
int xChessFinal[129] = {0};
int yChessFinal[129] = {0};
int chessReverseNum[129][9][9] = {0};
int chessBoard[129][9][9] = {0};
int undoStack[129][9][9] = {0};
int tempBoard[9][9] = {0};
int totalUndo[3] = {0, 8, 8};
bool hintOn = false;
char commandStr[129], robot, mode;

void initialize_game() {
    printf("=== ⿊⽩棋 (Reversi) ===\n\n");
    printf("输⼊示例: d3 (落子)/ pass (跳过)/ undo (悔棋)/ redo(重做) / save file.txt (存档)/ load file.txt (读档)/ showhint on/off(开启/关闭提示)\n\n");
    printf("若在`IDE`集成终端中运行本程序，清屏效果将以奇怪的方式实现！\n\n");
    printf("选择模式: 1=双⼈, 2=⼈机对战: ");
    robot = getchar();
    // 读掉回车
    getchar();
    printf("\n");
    // 处理非法输入
    while (robot != '1' && robot != '2') {
        printf("请输入 1 或 2 !\n");
        printf("\n");
        robot = getchar();
        getchar();
    }
    if (robot == '2') {
        printf("注意⚠️ : 如果您选择噩梦模式, AI落子的速度可能会稍慢, 请耐心等待\n\n");
        printf("请选择人机对战的难度: 1=简单, 2=中等, 3=困难, 4=噩梦 : ");
        mode = getchar();
        getchar();
        while (mode != '1' && mode != '2' && mode != '3' && mode != '4') {
            printf("请输入 1 或 2 或 3 或 4!\n");
            mode = getchar();
            getchar();
        }
        printf("\n");
        printf("已开启人机对战模式, 您执黑, AI 执白\n\n");
    }
    numBlack[zindex] = numWhite[zindex] = 2;
    chessBoard[zindex][4][4] = chessBoard[zindex][5][5] = 2;
    chessBoard[zindex][4][5] = chessBoard[zindex][5][4] = 1;
    // chessBoard[][0][0]存储的是这一回合下完以后的落子一方，用于悔棋功能
    chessBoard[zindex][0][0] = 2;
    // chessBoard[0][][]存储初始状态，用于悔棋功能
    chessBoard[0][4][4] = chessBoard[0][5][5] = 2;
    chessBoard[0][4][5] = chessBoard[0][5][4] = 1;
    chessBoard[0][0][0] = 1;
    numBlack[0] = numWhite[0] = 2;
}

bool no_end_game(int k) { 
    // 棋盘已经填满则游戏结束
    bool t = false;
    for (int i = 1; i <= 8; i++) {
        for (int j = 1; j <= 8; j++) {
            if (chessBoard[zindex][i][j] == 0) {
                t = true;
                break;
            }
        }
        if (t) break;
    }
    if (!t) return false;
    if ((k % 2 == 1 && no_current_turn(1)) || no_current_turn(2)) return true;
    if ((k % 2 == 0 && no_current_turn(2)) || no_current_turn(1)) return true;
    depict_chess_board(0);
    printf("双方均无合法走子，游戏结束\n");
    return false;
}

bool no_current_turn(int k) {
    // 清空数组
    if (k == 1) {
        memset(validPositionX[1], 0, sizeof(validPositionX[1]));
        memset(validPositionY[1], 0, sizeof(validPositionX[1]));
    }
    if (k == 2) {
        memset(validPositionX[2], 0, sizeof(validPositionY[2]));
        memset(validPositionY[2], 0, sizeof(validPositionY[2]));
    }
    for (int i = 1; i <= 8; i++)
        for (int j = 1; j <= 8; j++) {
            if (validate_chess_position(k, i, j) == 0) {
                // 存入合法落子位置
                validPositionX[k][++validPositionX[k][0]] = i;
                validPositionY[k][++validPositionY[k][0]] = j;
            }
        }
    // validPositionX[][0]记录合法落子的数目
    if (validPositionX[k][0]) return true;
    return false;
}

int validate_chess_position(int tNow, int x, int y) {
    if (chessBoard[zindex][x][y] != 0) return -1;
    int i = x, j = y, t = 0; 
    int stepX[9] = {0, -1, -1, -1, 0, 0, 1, 1, 1};
    int stepY[9] = {0, -1, 0, 1, -1, 1, -1, 0, 1};
    // xChess/yChess 临时记录各个方向上连续的与本棋子颜色不一样的棋子坐标
    int xChess[129] = {0};
    int yChess[129] = {0};
    // reverseNumFinal 记录总翻转数
    reverseNumFinal = 0;
    for (int item = 1; item <= 8; item++) {
        i = x, j = y, t = 0; 
        int reverseNum = 0; 
        while (i+stepX[item] >= 1 && j+stepY[item] >= 1 && i+stepX[item] <= 8 && j+stepY[item] <= 8) {
            i += stepX[item];
            j += stepY[item];
            if (chessBoard[zindex][i][j] != 0 && chessBoard[zindex][i][j] != tNow) {
                reverseNum++;
                xChess[reverseNum] = i;
                yChess[reverseNum] = j;
            }
            else if (chessBoard[zindex][i][j] == 0) {
                break;
            }
            else if (chessBoard[zindex][i][j] == tNow) {
                // t = 1 标记着出现了我方棋子，说明这个位置可以走
                t = 1;
                break;
            }
        }
        if (t != 0 && reverseNum != 0) {
            // 合法位置的应该翻转坐标存储到全局变量中，便于函数间通信
            for (int k = 1; k <= reverseNum; k++) {
                xChessFinal[++reverseNumFinal] = xChess[k];
                yChessFinal[reverseNumFinal] = yChess[k];
            }
        }
    }
    chessReverseNum[zindex][x][y] = reverseNumFinal;
    if (reverseNumFinal == 0) return -1;
    return 0;
}

int switch_command(int t, int* turn) {
    char cmd[64];
    char param[129] = {0};
    // sscanf命令分词，将空格左右的命令分别存储
    int tokenCount = sscanf(commandStr, "%63s %128[^\r\n]", cmd, param);

    // === 情况1：坐标输入（如 "d3"）
    if (strlen(cmd) == 2 && cmd[0] >= 'a' && cmd[0] <= 'h' && cmd[1] >= '1' && cmd[1] <= '8') {
        int statusCode = validate_chess_position(t, cmd[1] - '0', cmd[0] - 'a' + 1);
        if (statusCode == -1) {
            printf("该位置不是合法落子\n请重新输入: ");
            return -1;
        }
        chessBoard[zindex][cmd[1] - '0'][cmd[0] - 'a' + 1] = t;
        // 翻转
        for (int i = 1; i <= reverseNumFinal; i++) {
            chessBoard[zindex][xChessFinal[i]][yChessFinal[i]] = t;
        }
        if (t == 1) {
            numBlack[zindex] += reverseNumFinal + 1;
            numWhite[zindex] -= reverseNumFinal;
        } else {
            numWhite[zindex] += reverseNumFinal + 1;
            numBlack[zindex] -= reverseNumFinal;
        }
        return 0;
    }

    // === 情况2：pass
    if (strcmp(cmd, "pass") == 0) {
        printf("玩家选择跳过该回合\n");
        return 0;
    }

    // === 情况3：undo
    if (strcmp(cmd, "undo") == 0) {
        if (zindex - 1 > 0 && totalUndo[t] > 0) {
            totalUndo[t]--;
            // 将当前状态加入栈中
            // 由于每回合会开启一层新的zindex，要存储的反而是zindex-1的状态
            redo++;
            redoBlack[redo] = numBlack[zindex - 1];
            redoWhite[redo] = numWhite[zindex - 1];
            memcpy(undoStack[redo], chessBoard[zindex - 1], sizeof(chessBoard[zindex]));
            // 把zindex-2的状态复制到zindex-1的状态，并让zindex自减
            numBlack[zindex - 1] = numBlack[zindex - 2];
            numWhite[zindex - 1] = numWhite[zindex - 2];
            zindex--;
            memcpy(chessBoard[zindex], chessBoard[zindex - 1], sizeof(chessBoard[zindex]));
            // 如果人机对战模式开启的话，一次悔棋实际上要undo两次，把AI下的那一步也undo掉
            if (robot == '2') {
                redo++;
                redoBlack[redo] = numBlack[zindex - 1];
                redoWhite[redo] = numWhite[zindex - 1];
                numBlack[zindex - 1] = numBlack[zindex - 2];
                numWhite[zindex - 1] = numWhite[zindex - 2];
                memcpy(undoStack[redo], chessBoard[zindex - 1], sizeof(chessBoard[zindex-1]));
                zindex--;
                memcpy(chessBoard[zindex], chessBoard[zindex - 1], sizeof(chessBoard[zindex]));
            }
            // cheat记录这一步是悔棋的，用于调控落子方和zindex
            cheat = 1;
            printf("玩家选择悔棋一步\n");
            // 连续悔棋的第一次，输出提示语
            if (constantCheat == 0) {
                printf("注意⚠️ : 悔棋失信，胜之不武！\n您最多能够悔棋 8 步\n");
            }
            return 0;
        } else {
            if (totalUndo[t] == 0) {
                printf("您的悔棋次数已达到限制！\n请重新输入:");
            } else {
                printf("该回合中无法悔棋！\n请重新输入:");
            }
            return -1;
        }
    }

    // === 情况4：redo
    if (strcmp(cmd, "redo") == 0) {
        if (redo > 0) {
            // 从栈中取出元素
            memcpy(chessBoard[zindex], undoStack[redo], sizeof(chessBoard[zindex]));
            numBlack[zindex] = redoBlack[redo];
            numWhite[zindex] = redoWhite[redo];
            // zindex要复制两层，恢复当前状态的同时开启新的状态
            // 这一操作用于防止再一次undo到相同位置时发生状态丢失
            zindex++;
            memcpy(chessBoard[zindex], undoStack[redo], sizeof(chessBoard[zindex]));
            numBlack[zindex] = redoBlack[redo];
            numWhite[zindex] = redoWhite[redo];
            redo--;
            // 人机对战模式连续两次redo
            if (robot == '2') {
                memcpy(chessBoard[zindex], undoStack[redo], sizeof(chessBoard[zindex]));
                numBlack[zindex] = redoBlack[redo];
                numWhite[zindex] = redoWhite[redo];
                zindex++;
                memcpy(chessBoard[zindex], undoStack[redo], sizeof(chessBoard[zindex]));
                numBlack[zindex] = redoBlack[redo];
                numWhite[zindex] = redoWhite[redo];
                redo--;
            }
            cheat = 1;
            printf("玩家选择重做一步\n");
            return 0;
        } else {
            printf("该回合中无法重做！\n请重新输入:");
            return -1;
        }
    }

    // === 情况5：showhint
    if (strcmp(cmd, "showhint") == 0) {
        if (tokenCount < 2) {
            printf("缺少参数！用法: showhint on 或 showhint off\n");
            return -1;
        }
        if (strcmp(param, "on") == 0) {
            if (hintOn) {
                printf("提示模式已经开启！\n");
            } else {
                hintOn = true;
                printf("提示模式开启成功！\n");
            }
        } else if (strcmp(param, "off") == 0) {
            if (!hintOn) {
                printf("提示模式已经关闭！\n");
            } else {
                hintOn = false;
                printf("提示模式关闭成功！\n");
            }
        } else {
            printf("参数错误！请输入 'on' 或 'off'\n");
            return -1;
        }
        return 1;
    }

    // === 情况6：save
    if (strcmp(cmd, "save") == 0) {
        if (tokenCount < 2) {
            printf("缺少文件名！用法: save filename.txt\n");
            return -1;
        }
        // 写入存档
        FILE *fp = fopen(param, "w");
        if (!fp) {
            printf("无法创建文件 %s!请检查文件名和权限!\n", param);
            return -1;
        }
        fprintf(fp, "%d\n", t);
        for (int i = 1; i <= 8; i++) {
            for (int j = 1; j <= 8; j++) {
                fprintf(fp, "%d ", chessBoard[zindex][i][j]);
            }
            fprintf(fp, "\n");
        }
        fclose(fp);
        printf("已将存档保存到 %s\n", param);
        return 1;
    }

    // === 情况7：load
    if (strcmp(cmd, "load") == 0) {
        if (tokenCount < 2) {
            printf("缺少文件名！用法: load filename.txt\n");
            return -1;
        }
        printf("注意⚠️ : 读取存档后您的落子历史记录将被覆盖!\n");
        FILE *fp = fopen(param, "r");
        if (!fp) {
            printf("无法打开 %s!请检查文件是否存在以及您是否有权限！\n", param);
            return -1;
        }
        int loadTurn;
        fscanf(fp, "%d", &loadTurn);
        // 更改记录当前落子方的变量
        *turn = loadTurn;
        redo = 0;
        zindex = 1;
        numBlack[zindex] = 0;
        numWhite[zindex] = 0;
        chessBoard[zindex][0][0] = *turn;
        for (int i = 1; i <= 8; i++) {
            for (int j = 1; j <= 8; j++) {
                fscanf(fp, "%d", &chessBoard[zindex][i][j]);
                if (chessBoard[zindex][i][j] == 1) numBlack[zindex]++;
                if (chessBoard[zindex][i][j] == 2) numWhite[zindex]++;
            }
        }
        // 同步初始状态，用于悔棋
        numBlack[0] = numBlack[zindex];
        numWhite[0] = numWhite[zindex];
        memcpy(chessBoard[0], chessBoard[1], sizeof(chessBoard[zindex]));
        fclose(fp);
        printf("已从 %s 中读取存档\n" , param);
        return 1;
    }

    // === 未知命令
    printf("您的输入不是合法的指令\n请重新输入: ");
    return -1;
}

int game_process() {
    int i = 1, statueCode = 0;
    while (no_end_game(i)) {
        // AI落子后停一会儿让人能看清
        if (robot == '2' && i % 2 == 1) {
            #ifdef _WIN32
                Sleep(2000);
            #else
                // usleep 用微秒
                usleep(2000 * 1000); 
            #endif
        }
        // 清屏
        if (i > 1) {
            clear_screen();
        }
        if (i % 2 == 1) depict_chess_board(1);
        else depict_chess_board(2);
        printf("⽬前⽐分 -> ⿊(\u25CF): %d ⽩(\u25CB): %d\n", numBlack[zindex], numWhite[zindex]);
        cheat = 0; 
        if (i % 2 == 1) {
            if (validPositionX[1][0] == 0) {
                printf("⿊ (\u25CF) 无合法走子，自动跳过\n");
                i++;
                continue;
            }
            printf("当前是⿊ (\u25CF) 的回合\n");
            do {
                char* input = timed_scanf(commandStr, 30);
                if (input == NULL) {
                    strcpy(commandStr, "pass");
                    printf("\n⏰ 超时！自动跳过本回合。\n");
                }
                statueCode = switch_command(1, &i);
            } while (statueCode == -1);
            if (statueCode == 1) continue;
        }
        else if (robot == '1') {
            if (validPositionX[2][0] == 0) {
                printf("白 (\u25CB) 无合法走子，自动跳过\n");
                i++;
                continue;
            }
            printf("当前是白 (\u25CB) 的回合\n");
            do {
                char* input = timed_scanf(commandStr, 30);
                if (input == NULL) {
                    strcpy(commandStr, "pass");
                    printf("\n⏰ 超时！自动跳过本回合。\n");
                }
                statueCode = switch_command(2, &i);
            } while (statueCode == -1);
            if (statueCode == 1) continue;
        }
        else {
            if (validPositionX[2][0] == 0) {
                printf("白 (\u25CB) 无合法走子，自动跳过\n");
                i++;
                continue;
            }
            printf("当前是白 (\u25CB) 的回合\n");
            do {
                strcpy(commandStr, get_robot_white_move());
                if(strcmp(commandStr, "pass") != 0) printf("白方在%s处落子\n", commandStr);
                statueCode = switch_command(2, &i);
            } while (statueCode == -1);
        }
        if (cheat == 0) {
            constantCheat = 0;
            redo = 0;
            // 复制状态到下一层zindex
            zindex++;
            numBlack[zindex] = numBlack[zindex-1];
            numWhite[zindex] = numWhite[zindex-1];
            memcpy(chessBoard[zindex], chessBoard[zindex - 1], sizeof(chessBoard[zindex]));
            chessBoard[zindex-1][0][0] = ++i;
        }
        else {
            // 如果悔棋，控制当前落子方
            i = chessBoard[zindex][0][0];
            constantCheat++;
        }
        if (zindex == 128) {
            printf("您跳过了太多回合数！本局比赛终止！\n");
            exit(0);
        }
    }
    printf("最终⽐分 -> ⿊(\u25CF): %d ⽩(\u25CB): %d\n", numBlack[zindex], numWhite[zindex]);
    if (numBlack[zindex] > numWhite[zindex]) printf("黑方获胜!\n");
    else if (numBlack[zindex] < numWhite[zindex]) printf("白方获胜!\n");
         else printf("平局！\n");
    return 0;
}