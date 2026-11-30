#include "Bishop.h"
#include "Board.h"
#include <cstdlib>

Bishop::Bishop(bool white): Piece{white} {}

std::unique_ptr<Piece> Bishop::clone() const {
    return std::make_unique<Bishop>(*this);
}

bool Bishop::validateMove(const Board &board, int startX, int startY, int endX, int endY) const {
    return canAttack(board, startX, startY, endX, endY); // movement and attack are same for bishop
}

bool Bishop::canAttack(const Board &board, int startX, int startY, int endX, int endY) const {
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

    // bishop must move the same distance horizontally and vertically
    int xdist = endX - startX;
    int ydist = endY - startY;

    if (abs(xdist) != abs(ydist)) {
        return false;
    }

    // check for pieces in bishop's path

    // check which dir to move
    int xdir = (endX > startX) ? 1 : -1; // move right or left one column
    int ydir = (endY > startY) ? 1 : -1; // move up or down 1 row

    // start at next square
    int x = startX + xdir;
    int y = startY + ydir;

    // keep checking if theres a piece until the destination
    while (x != endX && y != endY) {
        if (board.getTile(x, y).hasPiece()) {
            return false;
        }

        x += xdir;
        y += ydir;
    }

    return true;
}

char Bishop::getSymbol() const {
    return getColour() ? 'B' : 'b';
}
