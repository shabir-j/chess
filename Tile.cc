#include "Tile.h"

Tile::Tile(): x{0}, y{0}, piece{nullptr} {}

Tile::Tile(int x, int y): x{x}, y{y}, piece{nullptr} {}

int Tile::getPositionX() const {
    return x;
}

int Tile::getPositionY() const {
    return y;
}

bool Tile::getColour() const { // bool for now
    return (x + y) % 2 == 0;
}

bool Tile::hasPiece() const {
    return piece != nullptr;
}

Piece *Tile::getPiece() const {
    return piece;
}

void Tile::setPiece(Piece *p) {
    piece = p;
}

Piece *Tile::removePiece() {
    Piece *temp = piece;
    piece = nullptr;
    return temp;
}
