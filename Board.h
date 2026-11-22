
#ifndef BOARD_H
#define BOARD_H

#include "Tile.h"

// manages the chessboard and its pieces
class Board {
    Tile tiles[8][8];

public:
    Board();
    ~Board();

    // prevent copying since the board owns its pieces
    Board(const Board &) = delete;
    Board &operator=(const Board &) = delete;

    Tile &getTile(int x, int y);
    const Tile &getTile(int x, int y) const;

    void setup();

    void clearBoard();

    void displayBoard() const;
};

#endif
