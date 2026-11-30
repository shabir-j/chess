#include "ComputerUtil.h";
#include "Board.h";
#include "Move.h"
#include <iostream>
#include <random>
using namespace std;

Move levelOneMove(Board &board, bool white){
    vector<Move> legalMoves = board.getLegalMoves(white);

    // if (legalMoves.empty()){ 
    //     return nullptr; 
    // }

    // Note: add this point we know that legalMoves is not empty
    // Setting up random number generator
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, legalMoves.size() - 1);

    Move randomMove = legalMoves[dist(gen)];

    // if (randomMove == nullptr){
    //     return nullptr;
    //     // not sure about if this is the right return
    // }

    return randomMove;


}