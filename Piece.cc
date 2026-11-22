#include "Piece.h"

Piece::Piece(bool white): white{white}, moved{false} {}

Piece::~Piece() {}

bool Piece::getColour() const {
    return white;
}

bool Piece::hasMoved() const {
    return moved;
}

void Piece::setMoved(bool moved) {
    this->moved = moved;
}
