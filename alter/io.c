#include <stdio.h>
#include <string.h>
#include <time.h>
#include "io.h"

// 无阻塞输入
char* timed_scanf(char* buffer, int timeout_sec) {
    if (!buffer) return NULL;

#ifdef _WIN32
    // index 记录现在已经正确输入并记录的字符数
    int index = 0;
    // 记录初始时间, time()函数返回的单位为秒
    time_t start = time(NULL);
    // DWORD 相当于 unsigned long
    DWORD sleep_ms = 100;
    // last_remaining多加1用于确保倒计时从30秒开始
    int last_remaining = timeout_sec + 1;

    while (1) {
        // elapsed为初始时间到现在的时间间隔
        double elapsed = difftime(time(NULL), start);
        int remaining = (int)(timeout_sec - elapsed);
        if (remaining <= 0) {
            printf("\n");
            return NULL;
        }

        if (remaining != last_remaining) {
            printf("\r⏰剩余时间%d秒 , 请输⼊:", remaining); 
            last_remaining = remaining;
        }

        // 如果有按键被按下，那么处理用户输入
        if (_kbhit()) {
            char c = _getch();
            if (c == '\r') {
                buffer[index] = '\0';
                printf("\n");
                return buffer;
            } else if (c == '\b' && index > 0) {
                index--;
                // 输出空格覆盖掉原来输入的字符
                printf("\b \b"); 
            // 如果是可显示的字符，那么记录并显示
            } else if (c >= 32 && c <= 126 && index < 100) {
                buffer[index++] = c;
                putchar(c);       
            }
        }
        // sleep()的单位是毫秒(0.001秒)
        Sleep(sleep_ms);
    }

#else
    // 监控是否可读事件的文件描述符集合
    fd_set readfds;
    struct timeval tv;
    time_t start = time(NULL);
    int last_remaining = timeout_sec + 1;

    while (1) {
        double elapsed = difftime(time(NULL), start);
        int remaining = (int)(timeout_sec - elapsed);
        if (remaining <= 0) {
            printf("\n");
            return NULL;
        }

        if (remaining != last_remaining) {
            printf("\r⏰剩余时间%d秒 , 请输⼊:", remaining); 
            last_remaining = remaining;
        }

        // 清空 readfds, 清空所有文件描述符
        FD_ZERO(&readfds);
        // 监视 stdin 是否可读, STDIN_FILENO 的值为 0
        FD_SET(STDIN_FILENO, &readfds);
        // 设置超时事件, 0 秒 + 100000 微秒
        tv.tv_sec = 0;
        // 100000微秒为0.1秒
        tv.tv_usec = 100000;
        // select() 函数的第一个参数为不取到的上界, 所以取 0 + 1, 表示只关心 0
        // 第二个参数表示监控可读事件, 第三和第四个参数表示不关心可写和异常事件
        // 第五个参数设置超时事件为 0.1 秒
        int ret = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);
        if (ret > 0) {
            if (fgets(buffer, 129, stdin) != NULL) {
                // 返回 buffer 中第一个出现在 "\n" 中的字符
                buffer[strcspn(buffer, "\n")] = '\0';
                printf("\n");
                return buffer;
            }
        }
    }
#endif
}

// 清屏
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H"); 
#endif
}