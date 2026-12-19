// === CrosswordGrid.h ===
#pragma once
#include "Config.h"
#include <iostream>

class CrosswordGrid {
private:
    char board[GRID_SIZE][GRID_SIZE];

public:
    CrosswordGrid();
    void clearCell(int r, int c);
    void setCell(int r, int c, char ch);
    char getCell(int r, int c) const;
    void displayGrid() const;
};
