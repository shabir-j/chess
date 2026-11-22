#include "Knight.h"
#include "Board.h"

Knight::Knight(bool white): Piece{white} {}

bool Knight::validateMove(const Board &board, int startX, int startY, int endX, int endY) const {
    return canAttack(board, startX, startY, endX, endY); // movement and attack are same for knight
}

bool Knight::canAttack(const Board &board, int startX, int startY, int endX, int endY) const {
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

    // knight moves 2 squares in one direction and 1 in the other
    return ((xdist == 2 || xdist == -2) && (ydist == 1 || ydist == -1)) || ((xdist == 1 || xdist == -1) && (ydist == 2 || ydist == -2));
}

char Knight::getSymbol() const {
    return getColour() ? 'N' : 'n';
}
