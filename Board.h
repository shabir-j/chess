#ifndef BOARD_H
#define BOARD_H
#include "Tile.h"
#include "Move.h"
#include <vector>

class Board {
    Tile tiles[8][8];
    int epX = -1, epY = -1; // en passant target, valid for the next move only

    bool inBounds(int x, int y) const;
    bool isAttacked(int x, int y, bool byWhite) const;
    bool basicMove(const Move &m, bool white) const;
    bool kingSafeAfter(const Move &m, bool white);
    Piece *createPiece(char symbol) const;
public:
    Board();
    ~Board();

    Board(const Board &other); // copy ctor
    Board &operator=(const Board &other); // copy assn

    Board(Board &&other); // move ctor
    Board &operator=(Board &&other); // move assn

    Tile &getTile(int x, int y);
    const Tile &getTile(int x, int y) const;

    void setup();
    void clearBoard();
    void displayBoard() const;
    bool placePiece(char symbol, int x, int y);
    bool removeAt(int x, int y);
    bool validSetup() const;
    bool isInCheck(bool white) const;
    bool isLegalMove(const Move &m, bool white);
    bool movePiece(const Move &m, bool white);
    std::vector<Move> getLegalMoves(bool white);
    bool wouldGiveCheck(const Move &m, bool white);
    bool wouldBeAttacked(const Move &m, bool white);
};

#endif
