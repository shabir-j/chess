#ifndef BOARD_H
#define BOARD_H
#include <iostream>
#include <memory>
#include <vector>
#include "Move.h"
#include "Tile.h"

class Board {
    Tile tiles[8][8];
    int epX = -1, epY = -1;

    bool inBounds(int x, int y) const;
    bool basicMove(const Move& move, bool white) const;
    bool kingSafeAfter(const Move& move, bool white);
    std::unique_ptr<Piece> createPiece(char symbol) const;

public:
    Board();
    Tile& getTile(int x, int y);
    const Tile& getTile(int x, int y) const;
    int getEpX() const;
    int getEpY() const;
    void setup();
    void clearBoard();
    bool placePiece(char symbol, int x, int y);
    bool removeAt(int x, int y);
    bool validSetup() const;
    bool isAttacked(int x, int y, bool byWhite) const;
    bool isInCheck(bool white) const;
    bool isLegalMove(const Move& move, bool white);
    bool movePiece(const Move& move, bool white);
    std::vector<Move> getLegalMoves(bool white);
};

std::ostream& operator<<(std::ostream& out, const Board& board);

#endif
