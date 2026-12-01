#include "ComputerUtil.h"
#include "Board.h"
#include "Piece.h"
#include "Tile.h"
#include "Move.h"
#include <random>
#include <cctype>
#include <cstdlib>
#include <vector>
using namespace std;

// returns the piece value for each piece 
int getPieceValue(char symbol) {
    switch (toupper(symbol)) {
    case 'P': return 1;
    case 'N': return 3;
    case 'B': return 3;
    case 'R': return 5;
    case 'Q': return 9;
    default: return 0;
    }
}

Move bestScoredMove(const Board& board, const vector<Move>& moves, bool white, bool balanced) {
    if (moves.empty()) {
        return Move{};
    }

    Move bestMove = moves[0];
    double bestScore = 0;
    bool firstMove = true;

    // score every legal move
    for (const Move& move : moves) {
        double score = 0;

        Piece* movingPiece = board.getTile(move.startX, move.startY).getPiece();
        if (movingPiece == nullptr) {
            continue;
        }
        Piece* capturedPiece = board.getTile(move.endX, move.endY).getPiece();

        char movingSymbol = toupper(movingPiece->getSymbol());
        int movingValue = getPieceValue(movingSymbol);

        // check for en passant capture
        if (movingSymbol == 'P' &&
            move.startX != move.endX &&
            capturedPiece == nullptr &&
            move.endX == board.getEpX() &&
            move.endY == board.getEpY()) {

            capturedPiece = board.getTile(move.endX, move.startY).getPiece();
        }

        // award points for capturing a piece
        if (capturedPiece != nullptr && capturedPiece->getColour() != white) {
            score += getPieceValue(capturedPiece->getSymbol());
        }

        Board sboard = board;

        // award points for giving check
        if (sboard.givesCheck(move, white)) {
            score += 5;
        }

        // additional scoring for balanced play
        if (balanced) {
            // reward moving a piece out of danger
            if (board.isAttacked(move.startX, move.startY, !white)) {
                score += movingValue / 5.0;
            }

            // make the move on the copied board
            sboard.movePiece(move, white);

            // penalize moving to an attacked square
            if (sboard.isAttacked(move.endX, move.endY, !white)) {
                score -= movingValue / 5.0;
            }

            // reward castling
            if (movingSymbol == 'K' &&
                abs(move.endX - move.startX) == 2) {
                score += 2;
            }
        }

        // remember the highest-scoring move
        if (firstMove || score > bestScore) {
            bestScore = score;
            bestMove = move;
            firstMove = false;
        }
    }

    return bestMove;
}

Move bestAttackMove(const Board& board, const vector<Move>& moves, bool white) {
    return bestScoredMove(board, moves, white, false);
}

Move bestBalancedMove(const Board& board, const vector<Move>& moves, bool white) {
    return bestScoredMove(board, moves, white, true);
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

    return randomMove;


}

Move levelTwoMove(Board &board, bool white) {
    vector<Move> legalMoves = board.getLegalMoves(white);
    if (legalMoves.empty()) {
        return Move{};
    }

    return bestAttackMove(board, legalMoves, white);
    
}

Move levelThreeMove(Board &board, bool white) {
    vector<Move> legalMoves = board.getLegalMoves(white);
    if (legalMoves.empty()) {
        return Move();
    }

    return bestBalancedMove(board, legalMoves, white);

}