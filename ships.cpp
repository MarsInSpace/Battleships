#include <iostream>
#include "ships.h"

using std::cout, std::cin, std::endl, std::string;

void initShips(ship ships[TOTAL_SHIPS]) {
    for (int i = 0; i < TOTAL_SHIPS; i++) {
        ships[i].isAlive = true;
    }
    ships[0].shipLength = 5;
    ships[1].shipLength = 4;
    ships[2].shipLength = 3;
    ships[3].shipLength = 3;
    ships[4].shipLength = 2;
}

//get random number, passing argument of max rows or max columns in function placeShipRandom
int getRandom(int upper_bound){
    return rand() % upper_bound;
}

//determine hitbox of ship --> ship body + one square around
struct hitbox getHitbox(ship ship, int board[MAX_ROWS][MAX_COLUMNS], unsigned short row, unsigned short column, unsigned short orientation) {
    struct hitbox bounds;
    bounds.starting_row = (row == 0) ? 0 : row - 1;
    bounds.starting_column = (column == 0) ? 0 : column - 1;

    if (orientation == HORIZONTAL) {
        bounds.ending_row = (row == MAX_ROWS - 1) ? row : row + 1;
        bounds.ending_column = (column + ship.shipLength - 1 == MAX_COLUMNS - 1) ? column + ship.shipLength - 1 : column + ship.shipLength;
    }
    else if (orientation == VERTICAL) {    
        bounds.ending_column = (column == MAX_COLUMNS - 1) ? column : column + 1;
        bounds.ending_row = (row + ship.shipLength - 1 == MAX_ROWS - 1) ? row + ship.shipLength - 1 : row + ship.shipLength;
    }

    return bounds;
}

bool isShipPlaceable(const ship* ship, int board[MAX_ROWS][MAX_COLUMNS], unsigned short row, unsigned short column, unsigned short orientation) {
    //check if starting coordinate is out of bounds
    if (row < 0 || row >= MAX_ROWS || column < 0 || column >= MAX_COLUMNS) return false;

    //check if right most position of vertical ship is within bounds
    if (orientation == VERTICAL && row + ship->shipLength - 1 >= MAX_ROWS) return false;

    //check if right most position of horizontal ship is within bounds
    else if (orientation == HORIZONTAL && column + ship->shipLength - 1 >= MAX_COLUMNS) return false;

    hitbox ship_hitbox = getHitbox(*ship, board, row, column, orientation);

    //check if area of and around ship is clear
    for (int i = ship_hitbox.starting_row; i <= ship_hitbox.ending_row; i++) {
        for (int j = ship_hitbox.starting_column; j <= ship_hitbox.ending_column; j++) {
            if (board[i][j] != EMPTY) {
                return false;
            }
        }
    }

    return true;
}

//places ships on player board and enemy board
void placeShip(const ship* ship, int board[MAX_ROWS][MAX_COLUMNS], unsigned short row, unsigned short column, unsigned short orientation) {
    if (orientation == VERTICAL) {
        for (int i = row; i < row + ship->shipLength; i++) {
            board[i][column] = OCCUPIED;
        }
    }
    else if (orientation == HORIZONTAL) {
        for (int i = column; i < column + ship->shipLength; i++) {
            board[row][i] = OCCUPIED;
        }
    }
}

//gives random coordinates to placeShip
void placeShipRandom(ship ship, int board[MAX_ROWS][MAX_COLUMNS]) {
    unsigned short rand_row;
    unsigned short rand_column;
    unsigned short rand_orientation;

    do {
        //choose random coordinates
        rand_row = getRandom(MAX_ROWS); //setting range via Modulo
        rand_column = getRandom(MAX_COLUMNS);
    
        //choose random orientation
        rand_orientation = getRandom(2);
        
    } while (!isShipPlaceable(&ship, board, rand_row, rand_column, rand_orientation));

    placeShip(&ship, board, rand_row, rand_column, rand_orientation);
}
