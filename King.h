#ifndef KING_H
#define KING_H

#include "Piece.h"

class King : public Piece {
    bool canCastle(const Board& board, int startX, int startY, int endX, int endY) const;

public:
    King(bool white);

    std::unique_ptr<Piece> clone() const override;

    bool validateMove(const Board& board, int startX, int startY, int endX, int endY) const override;

    bool canAttack(const Board& board, int startX, int startY, int endX, int endY) const override;

    char getSymbol() const override;
};

#endif
