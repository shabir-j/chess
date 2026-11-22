#ifndef QUEEN_H
#define QUEEN_H

#include "Piece.h"

class Queen : public Piece {
public:
    Queen(bool white);

    bool validateMove(const Board &board, int startX, int startY, int endX, int endY) const override;

    bool canAttack(const Board &board, int startX, int startY, int endX, int endY) const override;

    char getSymbol() const override;
};

#endif
