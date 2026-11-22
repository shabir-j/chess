#ifndef BOARD_H
#define BOARD_H

#include "Tile.h"

class Board {
    Tile tiles[8][8];

public:
    Board();

    Tile &getTile(int x, int y);
    void displayBoard() const;
};

#endif