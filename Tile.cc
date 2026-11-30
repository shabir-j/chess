#include "Tile.h"
#include "Piece.h"
#include <utility>
using namespace std;

Tile::Tile(): x{0}, y{0}, piece{nullptr} {}

Tile::Tile(const Tile& other) : 
    x(other.x),
    y(other.y),
    piece(other.piece ? other.piece->clone() : nullptr)
{}

Tile& Tile::operator=(const Tile& other) {
    if (this != &other) {
        this->x = other.x;
        this->y = other.y;
        this->piece = other.piece ? other.piece->clone() : nullptr;
    }
    return *this;
}

Tile::~Tile() {}

void Tile::setPosition(int x, int y) {
    this->x = x;
    this->y = y;
}

int Tile::getPositionX() const {
    return x;
}

int Tile::getPositionY() const {
    return y;
}

bool Tile::getColour() const {
    return (x + y) % 2 == 0;
}

bool Tile::hasPiece() const {
    return piece != nullptr;
}

Piece* Tile::getPiece() const {
    return piece.get();
}

void Tile::setPiece(unique_ptr<Piece> p) {
    piece = move(p);
}

unique_ptr<Piece> Tile::removePiece() {
    return move(piece);
}
