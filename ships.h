#ifndef SHIPS_H
#define SHIPS_H

#include "game_types.h"

void initShips(ship ships[TOTAL_SHIPS]);
void placeShipRandom(ship ship, int board[MAX_ROWS][MAX_COLUMNS]);

#endif
