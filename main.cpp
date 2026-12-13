#include "board.h"
#include "ships.h"
#include "turns.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

using std::cout, std::cin, std::endl;

int main() {
    bool isRunning = true;
    int player_board[MAX_ROWS][MAX_COLUMNS];
    int enemy_board[MAX_ROWS][MAX_COLUMNS];

    srand(time(0));

    char maxColLetter = 'A' + MAX_COLUMNS - 1;
    char randomInput;

    cout << "Welcome to Battleships!\n";
    cout << "Sink the enemy fleet!\n";
    cout << "Enter a column (A-" << maxColLetter << ") and row (1-" << MAX_ROWS << ") to fire (e.g., B4).\n";
    cout << "Enter 'Q' instead of a coordinate to exit the game.\n";
    cout << "The enemy fires back at random.\n";
    cout << "First to destroy all enemy ships wins!\n";
    cout << endl;
    cout << "Press 'Enter' to get started!\n";
    cin.get();
    cout << endl;

    initBoard(player_board);
    initBoard(enemy_board);

    ship player_ships[TOTAL_SHIPS];
    ship enemy_ships[TOTAL_SHIPS];
    initShips(player_ships);
    initShips(enemy_ships);

    for (ship& s : player_ships){
        placeShipRandom(s, player_board);
    }
    for (ship& s : enemy_ships){
        placeShipRandom(s, enemy_board);
    }

    while(isRunning == true) {
        //game loop
        showBoards(enemy_board, player_board);
        playerTurn(enemy_board);
        comTurn(player_board);
    }

    return 0;
}
