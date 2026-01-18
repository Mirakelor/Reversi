#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

extern int validPositionX[3][129];
extern int validPositionY[3][129];
extern int numBlack[129];
extern int numWhite[129];
extern int redoBlack[129];
extern int redoWhite[129];
extern int zindex;
extern int cheat;
extern int constantCheat;
extern int redo;
extern int reverseNumFinal;
extern int xChessFinal[129];
extern int yChessFinal[129];
extern int chessReverseNum[129][9][9];
extern int chessBoard[129][9][9];
extern int undoStack[129][9][9];
extern int tempBoard[9][9];
extern int totalUndo[3];
extern bool hintOn;
extern char commandStr[129];
extern char robot;
extern char mode;

void initialize_game();
int game_process();
bool no_current_turn(int k);
bool no_end_game(int k);
int switch_command(int t, int* turn);
int validate_chess_position(int tNow, int x, int y);

#endif