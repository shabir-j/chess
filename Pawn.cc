#include "Pawn.h"
#include <cstdlib>
#include "Board.h"
using namespace std;

Pawn::Pawn(bool white) : Piece{white} {}

std::unique_ptr<Piece> Pawn::clone() const {
    return std::make_unique<Pawn>(*this);
}

bool Pawn::validateMove(const Board& board, int startX, int startY, int endX, int endY) const {
    // pawns move forward but attack diagonally
    
    // check if coord is outside board coords (0-7)
    if (startX < 0 || startX >= 8 ||
        startY < 0 || startY >= 8 ||
        endX < 0 || endX >= 8 ||
        endY < 0 || endY >= 8) {
        return false;
    }

    // white moves up, black moves down
    int direction = 1;
    int startingRow = 1;

    if (!getColour()) {
        direction = -1;
        startingRow = 6;
    }

    int xdist = endX - startX;
    int ydist = endY - startY;

    // move forward one square
    if (xdist == 0 && ydist == direction) {
        return !board.getTile(endX, endY).hasPiece();
    }

    // move forward two squares on the first move
    if (xdist == 0 && ydist == 2 * direction && startY == startingRow && !hasMoved()) {
        if (board.getTile(startX, startY + direction).hasPiece()) {
            return false;
        }

        if (board.getTile(endX, endY).hasPiece()) {
            return false;
        }

        return true;
    }

    // diagonal captures
    if (abs(xdist) == 1 && ydist == direction) {
        const Tile& destination = board.getTile(endX, endY);

        // ordinary capture
        if (destination.hasPiece()) {
            Piece* target = destination.getPiece();

            return target->getColour() != getColour();
        }

        // empty destination might be en passant
        return canEnPassant(board, startX, startY, endX, endY);
    }

    return false;
}

bool Pawn::canEnPassant(const Board& board, int startX, int startY, int endX, int endY) const {
    // must move to the en passant target
    if (endX != board.getEpX() || endY != board.getEpY()) {
        return false;
    }

    // must move diagonally one square
    if (abs(endX - startX) != 1) {
        return false;
    }

    if (getColour() && endY != startY + 1) {
        return false;
    }

    if (!getColour() && endY != startY - 1) {
        return false;
    }

    // there must be an enemy pawn beside this pawn
    Piece* other = board.getTile(endX, startY).getPiece();

    if (other == nullptr) {
        return false;
    }

    char enemyPawn = 'p';

    if (!getColour()) {
        enemyPawn = 'P';
    }

    if (other->getSymbol() != enemyPawn) {
        return false;
    }

    return true;
}

bool Pawn::canAttack(const Board& board, int startX, int startY, int endX, int endY) const {
    if (startX < 0 || startX >= 8 ||
        startY < 0 || startY >= 8 ||
        endX < 0 || endX >= 8 ||
        endY < 0 || endY >= 8) {
        return false;
    }

    int direction = getColour() ? 1 : -1;

    int xdist = endX - startX;
    int ydist = endY - startY;

    // pawn attacks one square diagonally forward
    return abs(xdist) == 1 && ydist == direction;
}

char Pawn::getSymbol() const {
    return getColour() ? 'P' : 'p';
}
