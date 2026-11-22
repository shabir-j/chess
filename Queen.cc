#include "Queen.h"
#include "Board.h"

Queen::Queen(bool white): Piece{white} {}

bool Queen::validateMove(const Board &board, int startX, int startY, int endX, int endY) const {
    return canAttack(board, startX, startY, endX, endY); // movement and attack are same for queen
}

bool Queen::canAttack(const Board &board, int startX, int startY, int endX, int endY) const {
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

    // queen must move horizontally, vertically, or diagonally
    int xdist = endX - startX;
    int ydist = endY - startY;

    if (xdist != 0 && ydist != 0 && xdist * xdist != ydist * ydist) {
        return false;
    }

    // check which dir to move
    int xdir = (xdist > 0) ? 1 : (xdist < 0 ? -1 : 0);
    int ydir = (ydist > 0) ? 1 : (ydist < 0 ? -1 : 0);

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

char Queen::getSymbol() const {
    return getColour() ? 'Q' : 'q';
}
