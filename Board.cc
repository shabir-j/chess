#include "Board.h"
#include <iostream>

Board::Board() {
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            tiles[y][x] = Tile{x, y};
        }
    }
}

Tile &Board::getTile(int x, int y) {
    return tiles[y][x];
}

void Board::displayBoard() const {
    for (int y = 7; y >= 0; --y) {
        std::cout << y + 1 << " ";

        for (int x = 0; x < 8; ++x) {
            if (tiles[y][x].getColour()) {
                std::cout << '_';
            } else {
                std::cout << ' ';
            }
        }

        std::cout << '\n';
    }

    std::cout << "\n  abcdefgh\n";
}