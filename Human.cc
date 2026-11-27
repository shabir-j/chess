#include "Human.h"
#include "Board.h"
Human::Human(bool white) : Player{white} {}
bool Human::isComputer() const {
    return false;
}
// human moves are handled by the command interpreter
// this function is only here because Player requires it
Move Human::chooseMove(Board&) {
    return {-1, -1, -1, -1};
}
