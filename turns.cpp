#include "turns.h"

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>

//Note for teacher: 
// Hey, ich benutze trotzdem namespace std weil ich weiß wie das geht und es einfacher ist als nur für cout zu benutzen.
using namespace std;

struct targetCoordinates validateInput(int board[MAX_ROWS][MAX_COLUMNS]) {
    struct targetCoordinates coordinates;
    bool is_input_valid = false;
    string input;
    char row_input;
    char column_input;
    unsigned short row_short;
    unsigned short column_short;
    
    do {
        cout << "Please input target coordinate:\n";
        cin >> input;

        //separating input coordinates
        row_input = input[1];
        column_input = tolower(input[0]); //making sure it's lower case just in case
        row_short = row_input - '0';
        column_short = column_input - 'a';

        //check for exit game input
        if (input == "Q" || input == "q") {
            cout << "Exiting game..." << std::endl;
            exit(0);
        }

        if (input.length() != 2) {
            cout << "Invalid input, please type a valid coordinate (e.g. b4).\n";
        }
        else if (row_input < '0' || row_input > '0' + MAX_ROWS - 1 || column_input < 'a' || column_input > 'a' + MAX_COLUMNS - 1) {
            cout << "Invalid input, coordinate out of bounds. Please make sure the coordinate exists in the playing field.\n";
        }
        else if (board[row_short][column_short] != EMPTY && board[row_short][column_short] != OCCUPIED) {
            cout << "You have targeted this field before, please type a new coordinate.\n";
        }
        else {
            coordinates.row_index = row_short;
            coordinates.column_index = column_short;
            is_input_valid = true;
        }
    } while (!is_input_valid);
    
    return coordinates;
}

bool isOnBoard(int row, int column) {
    return row >= 0 && row < MAX_ROWS && column >= 0 && column < MAX_COLUMNS;
}

bool directionIsSunk(int board[MAX_ROWS][MAX_COLUMNS], int row, int column, int row_step, int column_step) {
    row += row_step;
    column += column_step;
    //walks through the rows and columns to check if whole ship is hit
    while (isOnBoard(row, column)
           && (board[row][column] == HIT || board[row][column] == OCCUPIED)) {
        if (board[row][column] == OCCUPIED) {
            return false;
        }
        row += row_step;
        column += column_step;
    }
    return true;
}

void markDirectionSunk(int board[MAX_ROWS][MAX_COLUMNS], int row, int column, int row_step, int column_step) {
    row += row_step;
    column += column_step;
    while (isOnBoard(row, column) && board[row][column] == HIT) {
        board[row][column] = SUNK;
        row += row_step;
        column += column_step;
    }
}

void checkSunkShip(targetCoordinates coordinates, int board[MAX_ROWS][MAX_COLUMNS]) {
    int row = coordinates.row_index;
    int column = coordinates.column_index;
    bool sunk = directionIsSunk(board, row, column, 0, 1)
             && directionIsSunk(board, row, column, 0, -1)
             && directionIsSunk(board, row, column, 1, 0)
             && directionIsSunk(board, row, column, -1, 0);
    if (sunk) {
        board[row][column] = SUNK;
        markDirectionSunk(board, row, column, 0, 1);
        markDirectionSunk(board, row, column, 0, -1);
        markDirectionSunk(board, row, column, 1, 0);
        markDirectionSunk(board, row, column, -1, 0);
    }
}

void checkShotField(targetCoordinates coordinates, int board[MAX_ROWS][MAX_COLUMNS], bool is_player_turn) {
    int status = board[coordinates.row_index][coordinates.column_index];
    
    if (status == EMPTY) {
        board[coordinates.row_index][coordinates.column_index] = MISSED;
        if (is_player_turn) cout << "You hit water!\n";
        else cout << "The enemy hit water!\n";
    }
    else if (status == OCCUPIED) {
        board[coordinates.row_index][coordinates.column_index] = HIT;
        if (is_player_turn) cout << "You hit an enemy ship!\n";
        else cout << "The enemy hit your ship!\n";
        checkSunkShip(coordinates, board);
        if (board[coordinates.row_index][coordinates.column_index] == SUNK){
            if (is_player_turn) cout << "You sunk the ship!\n";
            else cout << "The enemy sunk your ship!\n";
        }
    }
    else {
        cout << "Invalid shot\n";
    }
}

//random shot for COM turn
targetCoordinates chooseRandomShot(int board[MAX_ROWS][MAX_COLUMNS]) {
    targetCoordinates coordinates;

    do {
        coordinates.row_index = rand() % MAX_ROWS;
        coordinates.column_index = rand() % MAX_COLUMNS;
    } while (board[coordinates.row_index][coordinates.column_index] != EMPTY
          && board[coordinates.row_index][coordinates.column_index] != OCCUPIED);

    return coordinates;
}

//checks if all ships are sunk and ends the game if so
void checkEndCondition(int board[MAX_ROWS][MAX_COLUMNS], bool is_player_turn) {
    bool all_ships_sunk = true;
    for (int x = 0; x < MAX_ROWS; x++){
        for (int y = 0; y < MAX_COLUMNS; y++){
            if (board[x][y] == OCCUPIED) {
                all_ships_sunk = false;
            }
            else {
                continue;
            }
        }
    }
    if (all_ships_sunk) {
        if (is_player_turn) cout << "You won! The enemy fleet has been destroyed!\n";
        else cout << "The enemy won! Your fleet has been destroyed!\n";
        exit(0);
    }
}


//turn functions
void playerTurn(int board[MAX_ROWS][MAX_COLUMNS]) {
    cout << "--------------------------------------------------------\n";
    //ask player input in coordinates "b4"
    cout << "PLAYER TURN\n";
    //make sure input coordinates have correct syntax, are inside the playing field, and haven't been hit before
    targetCoordinates coordinates = validateInput(board);
    //check if COM has a ship there & update field status
    checkShotField(coordinates, board, true);
    checkEndCondition(board, true);
}

void comTurn(int board[MAX_ROWS][MAX_COLUMNS]) {
    cout << "--------------------------------------------------------\n";
    cout << "ENEMY TURN\n";
    //random shot without player input
    targetCoordinates coordinates = chooseRandomShot(board);
    checkShotField(coordinates, board, false);
    checkEndCondition(board, false);
}
