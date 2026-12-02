#ifndef COMPUTER_UTIL_H
#define COMPUTER_UTIL_H
#include "Move.h"
#include "Board.h"
#include <iostream>
#include <vector>

// Provides the next move for the computer randomly out of the list of legal moves.
// If there are no legal moves then return nullptr
// NOTE: change the Move to be a unique ptr
Move levelOneMove(Board &board, bool white);

Move levelTwoMove(Board &board, bool white);

Move levelThreeMove(Board &board, bool white);

Move levelFourMove(Board &board, bool white);

#endif
