#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <string>

const unsigned short MAX_ROWS = 10;
const unsigned short MAX_COLUMNS = 10;

const unsigned short TOTAL_SHIPS = 5;
const unsigned short HORIZONTAL = 0;
const unsigned short VERTICAL = 1;

//status: 0 = empty, 1 = has ship, 2 = shot MISSED, 3 = hit ship, 4 = sunk
const int EMPTY = 0;
const int OCCUPIED = 1;
const int MISSED = 2;
const int HIT = 3;
const int SUNK = 4;

struct ship {
    unsigned short shipLength; //5, 4, 3, 3, 2
    unsigned short shipOrientation; //0 vertical, 1 horizontal --> see constants
    std::string position;
    bool isAlive;
};

struct hitbox {
    int starting_row;
    int starting_column;
    int ending_row;
    int ending_column;
};

struct targetCoordinates {
    unsigned short row_index;
    unsigned short column_index;
};

#endif
