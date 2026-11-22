#ifndef KNIGHT_H
#define KNIGHT_H

#include "Piece.h"

class Knight : public Piece {
public:
    Knight(bool white);

    bool validateMove(const Board &board, int startX, int startY, int endX, int endY) const override;

    bool canAttack(const Board &board, int startX, int startY, int endX, int endY) const override;

    char getSymbol() const override;
};

#endif
