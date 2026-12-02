#include "Computer.h"
#include "Player.h"
#include "Board.h"
#include "Move.h"
#include "ComputerUtil.h"
using namespace std;

Computer::Computer(bool white, int level): Player{white}, level{level} {}

int Computer::getLevel() const {
    return this->level;
}

void Computer::setLevel(int level) {
    this->level = level;
}

bool Computer::isComputer() const {
    return true;
}

Move Computer::chooseMove(Board &board) {
    Move nextMove;
    bool white = getColour();
    if (level == 1){
        nextMove = levelOneMove(board, white); 
    }else if (level == 2){
        nextMove = levelTwoMove(board, white);
    }else if (level == 3){
        nextMove = levelThreeMove(board, white);
    }
    else if (level == 3){
        nextMove = levelThreeMove(board, white);
    }
    else if (level == 4){
        nextMove = levelFourMove(board, white);
    }
    return nextMove;
}