#ifndef PIECE_H
#define PIECE_H
#include <memory>

class Board;

// superclass for all chess pieces
class Piece {
    bool white;
    bool moved;

public:
    Piece(bool white);
    virtual ~Piece();

    bool getColour() const;
    bool hasMoved() const;
    void setMoved(bool moved);

    // retun a unique_ptr of our piece
    virtual std::unique_ptr<Piece> clone() const = 0;

    // check if a move follows the piece's movement rules
    virtual bool validateMove(const Board &board, int startX, int startY, int endX, int endY) const = 0;

    // check if a piece attacks a square
    virtual bool canAttack(const Board &board, int startX, int startY, int endX, int endY) const = 0;

    // return uppercase for white and lowercase for black
    virtual char getSymbol() const = 0;
};

#endif
