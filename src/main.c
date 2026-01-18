#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "game.h"
#include "board.h"
#include "player.h"
#include "io.h"
#include "replay.h"

int main() {
    // 初始化随机种子
    srand(time(NULL));
    // 关闭stdout缓冲区, 便于后续进行无阻塞输入
    setvbuf(stdout, NULL, _IONBF, 0); 
    initialize_game();
    game_process();
    replay_game();
    return 0;
}