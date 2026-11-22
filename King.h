#ifndef KING_H
#define KING_H

#include "Piece.h"

class King : public Piece {
public:
    King(bool white);

    bool validateMove(const Board &board, int startX, int startY, int endX, int endY) const override;

    bool canAttack(const Board &board, int startX, int startY, int endX, int endY) const override;

    char getSymbol() const override;
};

#endif
