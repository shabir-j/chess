#ifndef BISHOP_H
#define BISHOP_H

#include "Piece.h"

class Bishop : public Piece {
public:
    Bishop(bool white);

    std::unique_ptr<Piece> clone() const override;

    bool validateMove(const Board &board, int startX, int startY, int endX, int endY) const override;

    bool canAttack(const Board &board, int startX, int startY, int endX, int endY) const override;

    char getSymbol() const override;
};

#endif
