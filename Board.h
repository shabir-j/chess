#ifndef BOARD_H
#define BOARD_H
#include <iostream>
#include <memory>
#include <vector>
#include <array>
#include "Move.h"
#include "Tile.h"

class Board {
    std::array<std::array<Tile, 8>, 8> tiles;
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
    bool givesCheck(const Move& move, bool white);
    bool isLegalMove(const Move& move, bool white);
    bool movePiece(const Move& move, bool white);
    std::vector<Move> getLegalMoves(bool white);
};

std::ostream& operator<<(std::ostream& out, const Board& board);

#endif
