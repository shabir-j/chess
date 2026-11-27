#ifndef COMPUTER_H
#define COMPUTER_H
#include "Player.h"
class Computer : public Player {
    int level;
public:
    Computer(bool white, int level);
    bool isComputer() const override;
    Move chooseMove(Board &board) override;
};
#endif
