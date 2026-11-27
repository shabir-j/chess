#include "Board.h"
#include <iostream>
#include "Bishop.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Piece.h"
#include "Queen.h"
#include "Rook.h"
using namespace std;

// helpers
// isUpper
bool isUpperPiece(char symbol) {
    return symbol >= 'A' && symbol <= 'Z';
}

// toUpper
char toUpperPiece(char symbol) {
    if (symbol >= 'a' && symbol <= 'z') {
        return symbol - 'a' + 'A';
    }
    return symbol;
}

Board::Board() {
    // initialize all 64 tiles
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            tiles[y][x] = Tile{x, y};
        }
    }
}

Board::~Board() {
    clearBoard();
}

// copy ctor
Board::Board(const Board& other) : Board() {
    try {
        for (int y = 0; y < 8; ++y) {
            for (int x = 0; x < 8; ++x) {
                Piece* piece = other.tiles[y][x].getPiece();

                if (piece != nullptr) {
                    Piece* copy = createPiece(piece->getSymbol());
                    copy->setMoved(piece->hasMoved());
                    tiles[y][x].setPiece(copy);
                }
            }
        }

        epX = other.epX;
        epY = other.epY;
    } catch (...) {
        clearBoard();
        throw;
    }
}

// copy assn oper

Board& Board::operator=(const Board& other) {
    if (this == &other) {
        return *this;
    }

    Board temp{other};

    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece* old = tiles[y][x].removePiece();
            tiles[y][x].setPiece(temp.tiles[y][x].removePiece());
            temp.tiles[y][x].setPiece(old);
        }
    }

    epX = temp.epX;
    epY = temp.epY;

    return *this;
}

// move ctor
Board::Board(Board&& other) : Board() {
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece* piece = other.tiles[y][x].removePiece();
            tiles[y][x].setPiece(piece);
        }
    }

    epX = other.epX;
    epY = other.epY;

    other.epX = -1;
    other.epY = -1;
}

// move assn oper
Board& Board::operator=(Board&& other) {
    if (this == &other) {
        return *this;
    }

    clearBoard();

    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece* piece = other.tiles[y][x].removePiece();
            tiles[y][x].setPiece(piece);
        }
    }

    epX = other.epX;
    epY = other.epY;

    other.epX = -1;
    other.epY = -1;

    return *this;
}

bool Board::inBounds(int x, int y) const {
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

Tile& Board::getTile(int x, int y) {
    return tiles[y][x];
}

const Tile& Board::getTile(int x, int y) const {
    return tiles[y][x];
}

void Board::clearBoard() {
    // Board owns the pieces, so it is responsible for deleting them
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            delete tiles[y][x].removePiece();
        }
    }
    epX = -1;
    epY = -1;
}

void Board::setup() {
    clearBoard();  // remove any existing pieces before setting up

    // pawns
    for (int x = 0; x < 8; ++x) {
        tiles[1][x].setPiece(new Pawn{true});
        tiles[6][x].setPiece(new Pawn{false});
    }

    const string whitePieces = "RNBQKBNR";
    const string blackPieces = "rnbqkbnr";

    for (int x = 0; x < 8; ++x) {
        tiles[0][x].setPiece(createPiece(whitePieces[x]));
        tiles[7][x].setPiece(createPiece(blackPieces[x]));
    }
}

void Board::displayBoard() const {
    // print rows from rank 8 down to rank 1
    for (int y = 7; y >= 0; --y) {
        cout << y + 1 << " ";

        for (int x = 0; x < 8; ++x) {
            const Tile& tile = tiles[y][x];

            // print piece symbol if occupied, otherwise print square colour
            if (tile.hasPiece()) {
                cout << tile.getPiece()->getSymbol();
            } else if (tile.getColour()) {
                cout << '_';
            } else {
                cout << ' ';
            }
        }

        cout << endl;
    }

    cout << endl << "  abcdefgh" << endl;
}
