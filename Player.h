#ifndef PLAYER_H
#define PLAYER_H
#include "Move.h"
class Board;

// base class for human and computer players
class Player {
    bool white;
public:
    explicit Player(bool white);
    // virtual destructor so derived players are deleted properly
    virtual ~Player();
    bool getColour() const;
    virtual bool isComputer() const = 0;
    virtual Move chooseMove(Board &board) = 0;
};
#endif
