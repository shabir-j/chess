#ifndef TILE_H
#define TILE_H
#include <memory>

class Piece;

class Tile {
    int x;
    int y;
    std::unique_ptr<Piece> piece;

   public:
    Tile();
    Tile(const Tile& other);
    Tile& operator=(const Tile& other);
    ~Tile();

    void setPosition(int x, int y);

    int getPositionX() const;
    int getPositionY() const;
    bool getColour() const;

    bool hasPiece() const;
    Piece* getPiece() const;
    void setPiece(std::unique_ptr<Piece> p);
    std::unique_ptr<Piece> removePiece();
};

#endif
