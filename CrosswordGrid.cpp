// === CrosswordGrid.cpp ===
#include "CrosswordGrid.h"

using namespace std;

CrosswordGrid::CrosswordGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            board[i][j] = '#';
        }
    }
}

// set grid, putting . in the place
void CrosswordGrid::clearCell(int r, int c) {
    if (r >= 0 && r < GRID_SIZE && c >= 0 && c < GRID_SIZE) board[r][c] = '.';
}

// input letter in grid
void CrosswordGrid::setCell(int r, int c, char ch) {
    if (r >= 0 && r < GRID_SIZE && c >= 0 && c < GRID_SIZE) board[r][c] = ch;
}

// returns the character of the exact place from grid
char CrosswordGrid::getCell(int r, int c) const {
    if (r >= 0 && r < GRID_SIZE && c >= 0 && c < GRID_SIZE) return board[r][c];
    return '#';
}


// display or show the grid
void CrosswordGrid::displayGrid() const {
    cout << "\nCurrent Puzzle:\n";
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (board[i][j] == '#') {
                cout << GRAY << "# " << RESET; 
            } else if (board[i][j] == '.') {
                cout << CYAN << ". " << RESET; 
            } else {
                cout << GREEN << board[i][j] << " " << RESET; 
            }
        }
        cout << std::endl;
    }
}