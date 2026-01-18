#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include "mcts.h"

// 自定义结构体
typedef struct Node {
    // 存储当前节点棋盘
    int board[9][9];
    // 当前黑方和白方比分
    int black, white;
    // 当前是谁落子
    int player;
    // 节点经过了几次
    int visits;
    // 赢了几次
    int wins;
    // 指向父节点的指针
    struct Node* parent;
    // 指向子节点的指针数组
    struct Node* children[64];
    // 子节点数
    int num_children;
    // 没走过的子节点的坐标
    int untried_x[64], untried_y[64];
    // 没走过的子节点数
    int num_untried;
    // 走哪步走到了这个节点
    int move_x, move_y;
} Node;

// 验证是否是合法落子
// static函数保证该函数只会在这个文件内部用，防止名称冲突
static int is_valid_move(const int board[9][9], int x, int y, int player) {
    if (board[x][y] != 0) return 0;
    const int dx[8] = {-1,-1,-1,0,0,1,1,1};
    const int dy[8] = {-1,0,1,-1,1,-1,0,1};
    for (int d = 0; d < 8; d++) {
        int i = x + dx[d];
        int j = y + dy[d];
        int cnt = 0;
        while (i >= 1 && i <= 8 && j >= 1 && j <= 8 && board[i][j] == 3 - player) {
            cnt++;
            i += dx[d];
            j += dy[d];
        }
        if (cnt != 0 && i >= 1 && i <= 8 && j >= 1 && j <= 8 && board[i][j] == player)
            return 1;
    }
    return 0;
} 

// 获取合法落子位置
static int get_moves(const int board[9][9], int player, int x[], int y[]) {
    int n = 0;
    for (int i = 1; i <= 8; i++) {
        for (int j = 1; j <= 8; j++) {
            if (is_valid_move(board, i, j, player)) {
                x[n] = i;
                y[n++] = j;
            }
        }
    }
    return n;
}

// 落子
static int do_move(int board[9][9], int *b, int *w, int x, int y, int player) {
    const int dx[8] = {-1,-1,-1,0,0,1,1,1};
    const int dy[8] = {-1,0,1,-1,1,-1,0,1};
    int flipped = 0;
    for (int d = 0; d < 8; d++) {
        int i = x + dx[d];
        int j = y + dy[d];
        int cnt = 0;
        while (i >= 1 && i <= 8 && j >= 1 && j <= 8 && board[i][j] == 3 - player) {
            cnt++;
            i += dx[d];
            j += dy[d];
        }
        if (cnt != 0 && i >= 1 && i <= 8 && j >= 1 && j <= 8 && board[i][j] == player) {
            i = dx[d] + x;
            j = dy[d] + y;
            for (int k = 0; k < cnt; k++) {
                board[i][j] = player;
                i += dx[d];
                j += dy[d];
            }
            flipped += cnt;
        }
    }
    board[x][y] = player;
    if (player == 1) {
        *b += flipped + 1;
        *w -= flipped;
    } else {
        *w += flipped + 1;
        *b -= flipped;
    }
    return flipped;
}

// 随机往下模拟直到本局结束
static int rollout(int board[9][9], int b, int w, int player) {
    int bd[9][9];
    memcpy(bd, board, sizeof(bd));
    int black = b, white = w, p = player;
    while (1) {
        int x[64], y[64];
        int n = get_moves(bd, p, x, y);
        if (n == 0) {
            n = get_moves(bd, 3 - p, x, y);
            if (n == 0) break;
            p = 3 - p;
            continue;
        }
        // 随机走
        int idx = rand() % n;
        do_move(bd, &black, &white, x[idx], y[idx], p);
        p = 3 - p;
    }
    return white > black;
}

// 创建新节点
static Node* new_node(const int board[9][9], int b, int w, int player, Node* parent, int mx, int my) {
    // 分配 1 个元素的 Node 的长度, calloc 分配的内存会初始化为 0 
    Node *n = calloc(1, sizeof(Node));
    if (!n) return NULL;
    memcpy(n->board, board, sizeof(n->board));
    n->black = b;
    n->white = w;
    n->player = player;
    n->parent = parent;
    n->move_x = mx;
    n->move_y = my;
    n->num_untried = get_moves(board, player, n->untried_x, n->untried_y);
    return n;
}

// 释放内存
static void free_tree(Node* n) {
    if (!n) return;
    // 递归释放子节点
    for (int i = 0; i < n->num_children; i++) {
        free_tree(n->children[i]);
    }
    free(n);
}

// 根据UCB1公式选择最佳子节点
static Node* select_child(Node* n) {
    double best = -1e9;
    Node* best_child = NULL;
    for (int i = 0; i < n->num_children; i++) {
        Node* c = n->children[i];
        // 考虑胜率和探索次数
        double ucb = (double)c->wins / c->visits + sqrt(2 * log(n->visits) / c->visits);
        if (ucb > best) {
            best = ucb;
            best_child = c;
        }
    }
    return best_child;
}

// 主函数
char* mcts_get_best_move(int board[9][9], int black, int white) {
    // res 存储最终返回的命令
    static char res[8];
    int x[64], y[64], n = get_moves(board, 2, x, y);
    if (n == 0) {
        strcpy(res, "pass");
        return res;
    }
    // 根节点的父节点设为 NULL , -1 ， -1
    Node* root = new_node(board, black, white, 2, NULL, -1, -1);
    // 如果出错，直接返回第一个
    if (!root) {
        sprintf(res, "%c%d", 'a' + y[0] - 1, x[0]);
        return res;
    }
    // 模拟两万次
    const int ITER = 20000;
    for (int i = 0; i < ITER; i++) {
        Node* node = root;
        // 如果所有子节点都已经遍历过了，选择最佳子节点，直到选到一个有没有走过的子节点的
        while (node->num_untried == 0 && node->num_children > 0)
            node = select_child(node);
        if (node->num_untried > 0) {
            // 在没有走过的子节点里随机选一个子节点走
            int idx = rand() % node->num_untried;
            int mx = node->untried_x[idx];
            int my = node->untried_y[idx];
            int new_board[9][9];
            memcpy(new_board, node->board, sizeof(new_board));
            int new_b = node->black;
            int new_w = node->white;
            do_move(new_board, &new_b, &new_w, mx, my, node->player);
            Node* child = new_node(new_board, new_b, new_w, 3 - node->player, node, mx, my);
            if (child) {
                node->children[node->num_children++] = child;
                // 把最后一位存储的填充到这一位来
                node->untried_x[idx] = node->untried_x[--node->num_untried];
                node->untried_y[idx] = node->untried_y[node->num_untried];
            }
            // 以这个子节点作为起点随机往下roll
            node = child;
        }
        int reward = 0;
        if (node) {
            // 如果赢了，reward是 1
            reward = rollout(node->board, node->black, node->white, node->player);
        }
        // 递归改变所有经过的节点的visits和wins
        while (node) {
            node->visits++;
            node->wins += reward;
            node = node->parent;
        }
    }
    // 模拟完之后选择最佳走法
    Node* best = root->children[0];
    for (int i = 1; i < root->num_children; i++) {
        if (root->children[i]->visits > best->visits) {
            best = root->children[i];
        }
    }
    if (best) {
        sprintf(res, "%c%d", 'a' + best->move_y - 1, best->move_x);
    }
    else {
        sprintf(res, "%c%d", 'a' + y[0] - 1, x[0]);
    }
    free_tree(root);
    return res;
}