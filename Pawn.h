#ifndef PAWN_H
#define PAWN_H
#include "Piece.h"

class Pawn : public Piece {
    bool canEnPassant(const Board& board, int startX, int startY, int endX, int endY) const;

public:
    Pawn(bool white);

    std::unique_ptr<Piece> clone() const override;

    bool validateMove(const Board& board, int startX, int startY, int endX, int endY) const override;

    bool canAttack(const Board& board, int startX, int startY, int endX, int endY) const override;

    char getSymbol() const override;
};

#endif
