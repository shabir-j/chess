#ifndef HUMAN_H
#define HUMAN_H
#include "Player.h"
class Human : public Player {
public:
    explicit Human(bool white);
    bool isComputer() const override;
    Move chooseMove(Board &board) override;
};
#endif
