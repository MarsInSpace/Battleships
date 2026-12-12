#include "board.h"

#include <iostream>
#include <iomanip>

using std::cout, std::cin, std::endl, std::setw;

void initBoard(int board[MAX_ROWS][MAX_COLUMNS]) {
    for (int x = 0; x < MAX_ROWS; x++){
        for (int y = 0; y < MAX_COLUMNS; y++){
            board[x][y] = EMPTY;
        }
    }
}

void printBoard(int board[MAX_ROWS][MAX_COLUMNS], bool is_player_field) {
    for (char a = 'A'; a <= 'J'; a++){
        cout << setw(5) << a;
    }
    cout << endl;
    for (int x = 0; x < MAX_ROWS; x++){
        cout << " " << x;
        
        for(int y = 0; y < MAX_COLUMNS; y++) {
            if(board[x][y] == EMPTY || (board[x][y] == OCCUPIED && !is_player_field)) {
                cout << setw(5) << "~|";
            }
            else if (board[x][y] == OCCUPIED && is_player_field) {
                cout << setw(5) << "S|";
            }
            else if(board[x][y] == MISSED ) {
                cout << setw(5) << "O|";
            }
            else if(board[x][y] == HIT ) {
                cout << setw(5) << "/|";
            }
            else if(board[x][y] == SUNK ) {
                cout << setw(5) << "X|";
            }
	    }
        cout << "\n";
    }
}

void showBoards(int enemy[MAX_ROWS][MAX_COLUMNS], int player[MAX_ROWS][MAX_COLUMNS]) {
    cout << "--------------------------------------------------------\n";
    cout << "ENEMY BOARD\n";
    printBoard(enemy, false);
    cout << "--------------------------------------------------------\n";
    cout << "PLAYER BOARD\n";
    printBoard(player, true);
}
