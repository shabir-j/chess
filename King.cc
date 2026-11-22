#include "King.h"
#include "Board.h"

King::King(bool white): Piece{white} {}

bool King::validateMove(const Board &board, int startX, int startY, int endX, int endY) const {
    return canAttack(board, startX, startY, endX, endY); // movement and attack are same for king
}

bool King::canAttack(const Board &board, int startX, int startY, int endX, int endY) const {
    // check if coord is outside board coords (0-7)
    if (startX < 0 || startX >= 8 ||
        startY < 0 || startY >= 8 ||
        endX < 0 || endX >= 8 ||
        endY < 0 || endY >= 8) {
        return false;
    }

    // calculate horizontal and vertical distance
    int xdist = endX - startX;
    int ydist = endY - startY;

    // king can only move 1 square in any direction and cannot stay at same square
    return (xdist >= -1 && xdist <= 1 && ydist >= -1 && ydist <= 1) && (xdist != 0 || ydist != 0);
}

char King::getSymbol() const {
    return getColour() ? 'K' : 'k';
}
