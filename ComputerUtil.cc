#include "ComputerUtil.h";
#include "Board.h";
#include "Move.h"
#include <iostream>
#include <random>
using namespace std;




Move bestAttackMove(const Board &board, const std::vector<Move> &moves, bool white){
    vector<Move> rankedMoves;
    rankedMoves.reserve(moves.size());

    // Approach: rankedMoves the based on which which check or capture has the highest value
    // Solution Approach: take each move from moves and reorganize it to be ranked from most value based on capturing/giving a check
    // to the least value
}


Move levelOneMove(Board &board, bool white){
    vector<Move> legalMoves = board.getLegalMoves(white);

    if (legalMoves.empty()) {
        return Move{};
    }

    // Note: add this point we know that legalMoves is not empty
    // Setting up random number generator
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<size_t> dist(0, legalMoves.size() - 1);

    Move randomMove = legalMoves[dist(gen)];

    // if (randomMove == nullptr){
    //     return nullptr;
    //     // not sure about if this is the right return
    // }

    return randomMove;


}

Move levelTwoMove(Board &board, bool white) {
    vector<Move> legalMoves = board.getLegalMoves(white);
    if (legalMoves.empty()) {
        return Move{};
    }

    return bestAttackMove(board, legalMoves, white);
    
}