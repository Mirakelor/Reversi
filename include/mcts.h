#ifndef MCTS_H
#define MCTS_H

char* mcts_get_best_move(
    int current_board[9][9],
    int num_black,
    int num_white
);

#endif