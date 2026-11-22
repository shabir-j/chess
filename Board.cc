#include "Board.h"
#include "Piece.h"
#include "King.h"
#include "Queen.h"
#include "Rook.h"
#include "Bishop.h"
#include "Knight.h"
#include "Pawn.h"
#include <iostream>

Board::Board() {
    // initialize all 64 tiles with their coordinates
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            tiles[y][x] = Tile{x, y};
        }
    }
}

Board::~Board() {
    clearBoard(); // delete all pieces when board is destroyed
}

Tile &Board::getTile(int x, int y) {
    return tiles[y][x];
}

const Tile &Board::getTile(int x, int y) const {
    return tiles[y][x];
}

void Board::clearBoard() {
    // remove and delete every piece on the board
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            delete tiles[y][x].removePiece();
        }
    }
}

void Board::setup() {
    clearBoard(); // remove any existing pieces before setting up

    // pawns
    for (int x = 0; x < 8; ++x) {
        tiles[1][x].setPiece(new Pawn{true});
        tiles[6][x].setPiece(new Pawn{false});
    }

    // white pieces
    tiles[0][0].setPiece(new Rook{true});
    tiles[0][1].setPiece(new Knight{true});
    tiles[0][2].setPiece(new Bishop{true});
    tiles[0][3].setPiece(new Queen{true});
    tiles[0][4].setPiece(new King{true});
    tiles[0][5].setPiece(new Bishop{true});
    tiles[0][6].setPiece(new Knight{true});
    tiles[0][7].setPiece(new Rook{true});

    // black pieces
    tiles[7][0].setPiece(new Rook{false});
    tiles[7][1].setPiece(new Knight{false});
    tiles[7][2].setPiece(new Bishop{false});
    tiles[7][3].setPiece(new Queen{false});
    tiles[7][4].setPiece(new King{false});
    tiles[7][5].setPiece(new Bishop{false});
    tiles[7][6].setPiece(new Knight{false});
    tiles[7][7].setPiece(new Rook{false});
}

void Board::displayBoard() const {
    // print rows from rank 8 down to rank 1
    for (int y = 7; y >= 0; --y) {
        std::cout << y + 1 << " ";

        for (int x = 0; x < 8; ++x) {
            const Tile &tile = tiles[y][x];

            // print piece symbol if occupied, otherwise print square colour
            if (tile.hasPiece()) {
                std::cout << tile.getPiece()->getSymbol();
            } else if (tile.getColour()) {
                std::cout << '_';
            } else {
                std::cout << ' ';
            }
        }

        std::cout << '\n';
    }

    std::cout << "\n  abcdefgh\n";
}
