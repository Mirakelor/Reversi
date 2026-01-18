#ifndef IO_H
#define IO_H

#include <stdbool.h>
#include <stdlib.h>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <sys/select.h>
    #include <unistd.h>
#endif

char* timed_scanf(char* buffer, int timeout_sec);
void clear_screen();

#endif