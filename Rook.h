#ifndef ROOK_H
#define ROOK_H

#include "Piece.h"

class Rook : public Piece {
public:
    Rook(bool white);

    bool validateMove(const Board &board, int startX, int startY, int endX, int endY) const override;

    bool canAttack(const Board &board, int startX, int startY, int endX, int endY) const override;

    char getSymbol() const override;
};

#endif
