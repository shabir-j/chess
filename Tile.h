#ifndef TILE_H
#define TILE_H

class Piece;

class Tile {
    int x;
    int y;
    Piece *piece;

public:
    Tile();
    Tile(int x, int y);

    int getPositionX() const;
    int getPositionY() const;
    bool getColour() const;

    bool hasPiece() const;
    Piece *getPiece() const;
    void setPiece(Piece *p);
    Piece *removePiece();
};

#endif
