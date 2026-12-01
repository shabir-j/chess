#include "Rook.h"

#include "Board.h"

Rook::Rook(bool white) : Piece{white} {}

std::unique_ptr<Piece> Rook::clone() const {
    return std::make_unique<Rook>(*this);
}

bool Rook::validateMove(const Board& board, int startX, int startY, int endX, int endY) const {
    return canAttack(board, startX, startY, endX, endY);  // movement and attack are same for rook
}

bool Rook::canAttack(const Board& board, int startX, int startY, int endX, int endY) const {
    // check if coord is outside board coords (0-7)

    if (startX < 0 || startX >= 8 ||
        startY < 0 || startY >= 8 ||
        endX < 0 || endX >= 8 ||
        endY < 0 || endY >= 8) {
        return false;
    }
    // no moving to same square
    if (startX == endX && startY == endY) {
        return false;
    }

    // rook must move horizontally or vertically
    if (startX != endX && startY != endY) {
        return false;
    }

    // check which dir to move
    int xdir = 0;
    int ydir = 0;

    if (endX > startX) {
        xdir = 1;
    } else if (endX < startX) {
        xdir = -1;
    }

    if (endY > startY) {
        ydir = 1;
    } else if (endY < startY) {
        ydir = -1;
    }

    // start at next square
    int x = startX + xdir;
    int y = startY + ydir;

    // check each square before the destination for blocking pieces
    while (x != endX || y != endY) {
        if (board.getTile(x, y).hasPiece()) {
            return false;
        }

        x += xdir;
        y += ydir;
    }

    return true;
}

char Rook::getSymbol() const {
    return getColour() ? 'R' : 'r';
}
