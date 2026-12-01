#ifndef BOARD_H
#define BOARD_H

#include "game_types.h"

void initBoard(int board[MAX_ROWS][MAX_COLUMNS]);
void printBoard(int board[MAX_ROWS][MAX_COLUMNS], bool is_player_field);
void showBoards(int enemy[MAX_ROWS][MAX_COLUMNS], int player[MAX_ROWS][MAX_COLUMNS]);

#endif
