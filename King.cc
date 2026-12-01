#include "King.h"
#include <cstdlib>
#include "Board.h"
using namespace std;

King::King(bool white): Piece{white} {}

std::unique_ptr<Piece> King::clone() const {
    return std::make_unique<King>(*this);
}

bool King::validateMove(const Board& board, int startX, int startY, int endX, int endY) const {
    // castling is a special king move
    if (startY == endY && abs(endX - startX) == 2) {
        return canCastle(board, startX, startY, endX, endY);
    }

    // otherwise the king moves normally
    return canAttack(board, startX, startY, endX, endY);
}

bool King::canCastle(const Board& board, int startX, int startY, int endX, int endY) const {
    int row = 0;

    if (!getColour()) {
        row = 7;
    }

    // king must be on its original square
    if (startX != 4 || startY != row || endY != row) {
        return false;
    }

    // king cannot have moved before
    if (hasMoved()) {
        return false;
    }

    // king cannot castle while in check
    if (board.isInCheck(getColour())) {
        return false;
    }

    int rookX;

    if (endX == 6) {
        // kingside castling
        rookX = 7;

        // squares between king and rook must be empty
        if (board.getTile(5, row).hasPiece() ||
            board.getTile(6, row).hasPiece()) {
            return false;
        }

        // king cannot pass through or land in check
        if (board.isAttacked(5, row, !getColour()) ||
            board.isAttacked(6, row, !getColour())) {
            return false;
        }
    } else if (endX == 2) {
        // queenside castling
        rookX = 0;

        if (board.getTile(1, row).hasPiece() ||
            board.getTile(2, row).hasPiece() ||
            board.getTile(3, row).hasPiece()) {
            return false;
        }

        if (board.isAttacked(3, row, !getColour()) ||
            board.isAttacked(2, row, !getColour())) {
            return false;
        }
    } else {
        return false;
    }

    // check the rook
    Piece* rook = board.getTile(rookX, row).getPiece();

    if (rook == nullptr) {
        return false;
    }

    if (rook->getSymbol() != (getColour() ? 'R' : 'r')) {
        return false;
    }

    if (rook->hasMoved()) {
        return false;
    }

    return true;
}

bool King::canAttack(const Board& board, int startX, int startY, int endX, int endY) const {
    if (startX < 0 || startX >= 8 ||
        startY < 0 || startY >= 8 ||
        endX < 0 || endX >= 8 ||
        endY < 0 || endY >= 8) {
        return false;
    }

    int xdist = endX - startX;
    int ydist = endY - startY;

    // king can only move 1 square in any direction and cannot stay at same square
    return abs(xdist) <= 1 && abs(ydist) <= 1 && (xdist != 0 || ydist != 0);
}

char King::getSymbol() const {
    return getColour() ? 'K' : 'k';
}
