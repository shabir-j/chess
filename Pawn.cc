#include "Pawn.h"
#include "Board.h"

Pawn::Pawn(bool white): Piece{white} {}

bool Pawn::validateMove(const Board &board, int startX, int startY, int endX, int endY) const {
    // movement and attack are NOT the same for pawn

    // check if coord is outside board coords (0-7)
    if (startX < 0 || startX >= 8 ||
        startY < 0 || startY >= 8 ||
        endX < 0 || endX >= 8 ||
        endY < 0 || endY >= 8) {
        return false;
    }

    // white moves up, black moves down
    int direction = getColour() ? 1 : -1;
    int startingRow = getColour() ? 1 : 6;

    int xdist = endX - startX;
    int ydist = endY - startY;

    // moving forward one square if destination is empty
    if (xdist == 0 && ydist == direction) {
        return !board.getTile(endX, endY).hasPiece();
    }

    // moving forward two squares on first move if both squares are empty
    if (xdist == 0 && ydist == 2 * direction && startY == startingRow && !hasMoved()) {
        return !board.getTile(startX, startY + direction).hasPiece() && !board.getTile(endX, endY).hasPiece();
    }

    // capturing diagonally if theres an enemy piece
    if ((xdist == 1 || xdist == -1) && ydist == direction) {
        const Tile &destination = board.getTile(endX, endY);

        if (!destination.hasPiece()) {
            return false;
        }

        return destination.getPiece()->getColour() != getColour();
    }

    return false;
}

bool Pawn::canAttack(const Board &board, int startX, int startY, int endX, int endY) const {
    // check if coord is outside board coords (0-7)
    if (startX < 0 || startX >= 8 ||
        startY < 0 || startY >= 8 ||
        endX < 0 || endX >= 8 ||
        endY < 0 || endY >= 8) {
        return false;
    }

    int direction = getColour() ? 1 : -1;

    // pawn attacks one square diagonally forward
    int xdist = endX - startX;
    int ydist = endY - startY;

    return (xdist == 1 || xdist == -1) && ydist == direction;
}

char Pawn::getSymbol() const {
    return getColour() ? 'P' : 'p';
}
