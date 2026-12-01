#include "ComputerUtil.h";
#include <utility>
#include "Board.h";
#include "Piece.h"
#include "Tile.h"
#include "Move.h"
#include <iostream>
#include <random>
#include <limits>
#include <algorithm>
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

// Evaluation function
double evaluate(const Board &board, bool white) {
    double score = 0;

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            Piece* piece = board.getTile(x, y).getPiece();
            if (piece == nullptr) continue;

            bool mine = (piece->getColour() == white);
            char symbol = toupper(piece->getSymbol());
            int value = getPieceValue(symbol);

            // Value of the piece getting captured
            score += mine ? value : -value;

            // Value/5 for saving a piece
            if (board.isAttacked(x, y, !piece->getColour())) {
                score += mine ? -(value / 5.0) : (value / 5.0);
            }

            // +2 for Castling
            if (symbol == 'K') {
                int homeRow = piece->getColour() ? 0 : 7;
                if (y == homeRow && (x == 6 || x == 2)) {
                    score += mine ? 2 : -2;
                }
            }
        }
    }

    // If we are in check +5, if opp in check -5
    if (board.isInCheck(!white)) score += 5;
    if (board.isInCheck(white))  score -= 5;

    return score;
}

// Alpha-beta search, returns the score of the position from the bot's view
double alphaBeta(Board &board, int depth, double alpha, double beta,
                 bool maximizing, bool botWhite) {
    // Whose turn it is in this node
    bool sideToMove = maximizing ? botWhite : !botWhite;
    vector<Move> moves = board.getLegalMoves(sideToMove);

    // No moves: checkmate or stalemate
    if (moves.empty()) {
        if (board.isInCheck(sideToMove)) {
            // Checkmate, +depth so the bot prefers faster mates
            return maximizing ? -1000.0 - depth : 1000.0 + depth;
        }
        return 0; // Stalemate
    }

    // Reached the depth limit, score the board
    if (depth == 0) {
        return evaluate(board, botWhite);
    }

    if (maximizing) {
        // Bot's turn, pick the highest score
        double best = -numeric_limits<double>::infinity();
        for (const Move& move : moves) {
            Board child = board; // Copy so the real board is untouched
            child.movePiece(move, sideToMove);

            best = max(best, alphaBeta(child, depth - 1, alpha, beta, false, botWhite));
            alpha = max(alpha, best);
            if (beta <= alpha) break; // Prune, opp won't allow this branch
        }
        return best;
    } else {
        // Opponent's turn, assume they pick the lowest score
        double best = numeric_limits<double>::infinity();
        for (const Move& move : moves) {
            Board child = board;
            child.movePiece(move, sideToMove);

            best = min(best, alphaBeta(child, depth - 1, alpha, beta, true, botWhite));
            beta = min(beta, best);
            if (beta <= alpha) break; // Prune, bot already has a better option
        }
        return best;
    }
}

// Tries every move and returns the one with the best alphaBeta score
Move bestSearchMove(const Board &board, const std::vector<Move> &moves, bool white) {
    // Check if empty
    if (moves.empty()) {
        return Move{};
    }

    const int DEPTH = 3; // How many moves ahead (bot, opp, bot)

    double alpha = -numeric_limits<double>::infinity();
    double beta = numeric_limits<double>::infinity();

    Move bestMove = moves[0];
    double bestScore = -numeric_limits<double>::infinity();

    for (const Move& move : moves) {
        // Play the move on a copy of the board
        Board child = board;
        child.movePiece(move, white);

        // After our move it's the opp's turn, so maximizing = false
        double score = alphaBeta(child, DEPTH - 1, alpha, beta, false, white);

        // Keep the best move so far
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
        alpha = max(alpha, bestScore);
    }

    return bestMove;
}


Move bestAttackMove(const Board &board, const std::vector<Move> &moves, bool white) {
    // Check if empty
    if (moves.empty()) {
    return Move{};
    }

    vector<Move> rankedMoves = moves;
    vector<int> moveScores;
    moveScores.reserve(rankedMoves.size());

    vector<pair<int, int>> attackedPieces;

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            Piece* piece = board.getTile(x, y).getPiece();

            if (piece != nullptr && piece->getColour() == white &&
                board.isAttacked(x, y, !white)) {

                attackedPieces.push_back({x, y});
            }
        }
    }

    for (const Move& move : rankedMoves) {
        // Offensive scoring
        Board sboard = board;
        int score = 0;
        Piece* capturedPiece = sboard.getTile(move.endX, move.endY).getPiece();

        // Handle en passant
        Piece* movingPiece = sboard.getTile(move.startX, move.startY).getPiece();
        if (movingPiece == nullptr) {
            continue;
        }

        char movingSymbol = toupper(movingPiece->getSymbol());
        if (toupper(movingPiece->getSymbol()) == 'P' &&
            move.startX != move.endX &&
            capturedPiece == nullptr &&
            move.endX == sboard.getEpX() &&
            move.endY == sboard.getEpY()) {
            
            capturedPiece = sboard.getTile(move.endX, move.startY).getPiece();
        }

        //Check if it's a capture, if so, assign the number of points as the value of the piece it's capturing
        if (capturedPiece != nullptr && capturedPiece->getColour() != white) {
            char symbol = toupper(capturedPiece->getSymbol());
            score += getPieceValue(symbol);
        }

        // Check if the move is a check, if so assign it +5 points
        if (sboard.givesCheck(move, white)) {
            score+= 5;
        }

        moveScores.push_back(score);
    }

    int bestIndex = 0;

    for (int i = 1; i < moveScores.size(); i++) {
        if (moveScores[i] > moveScores[bestIndex]) {
            bestIndex = i;
        }
    }

    return rankedMoves[bestIndex];
}

Move bestBalancedMove(const Board &board, const std::vector<Move> &moves, bool white) {
    // Check if empty
    if (moves.empty()) {
    return Move{};
    }

    vector<Move> rankedMoves = moves;
    vector<int> moveScores;
    moveScores.reserve(rankedMoves.size());

    vector<pair<int, int>> attackedPieces;

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            Piece* piece = board.getTile(x, y).getPiece();

            if (piece != nullptr && piece->getColour() == white &&
                board.isAttacked(x, y, !white)) {

                attackedPieces.push_back({x, y});
            }
        }
    }

    for (const Move& move : rankedMoves) {
        // Offensive scoring
        Board sboard = board;
        int score = 0;
        Piece* capturedPiece = sboard.getTile(move.endX, move.endY).getPiece();

        // Handle en passant
        Piece* movingPiece = sboard.getTile(move.startX, move.startY).getPiece();
        if (movingPiece == nullptr) {
            continue;
        }

        char movingSymbol = toupper(movingPiece->getSymbol());
        if (toupper(movingPiece->getSymbol()) == 'P' &&
            move.startX != move.endX &&
            capturedPiece == nullptr &&
            move.endX == sboard.getEpX() &&
            move.endY == sboard.getEpY()) {
            
            capturedPiece = sboard.getTile(move.endX, move.startY).getPiece();
        }

        //Check if it's a capture, if so, assign the number of points as the value of the piece it's capturing
        if (capturedPiece != nullptr && capturedPiece->getColour() != white) {
            char symbol = toupper(capturedPiece->getSymbol());
            score += getPieceValue(symbol);
        }

        // Check if the move is a check, if so assign it +5 points
        if (sboard.givesCheck(move, white)) {
            score+= 5;
        }

        // Defensive scoring

        // bonus points moving a piece out of danger
        for (const auto& pos : attackedPieces) {
            if (move.startX == pos.first && move.startY == pos.second) {
                Piece* piece = board.getTile(pos.first, pos.second).getPiece();
                score += getPieceValue(toupper(piece->getSymbol()))/5;
                // 0.2 points for a pawn, 0.6 for a knight or a bishop, 1 for a rook and 1.8 for a queen
            }
        }

        sboard.movePiece(move, white);
        // deduct points for moving a piece to an attacked square
        if (sboard.isAttacked(move.endX, move.endY, !white)) {
            score -= getPieceValue(toupper(movingPiece->getSymbol())) / 5;
            // Again, 0.2 points for a pawn, 0.6 for a knight or a bishop, 1 for a rook and 1.8 for a queen

        }

        // small bonus for castling
        if (movingSymbol == 'K' &&abs(move.endX - move.startX) == 2) {
            score += 2;
        }

        moveScores.push_back(score);
    }

    int bestIndex = 0;

    for (int i = 1; i < moveScores.size(); i++) {
        if (moveScores[i] > moveScores[bestIndex]) {
            bestIndex = i;
        }
    }

    return rankedMoves[bestIndex];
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

Move levelThreeMove(Board &board, bool white) {
    vector<Move> legalMoves = board.getLegalMoves(white);
    if (legalMoves.empty()) {
        return Move();
    }

    return bestBalancedMove(board, legalMoves, white);

}

Move levelFourMove(Board &board, bool white) {
    vector<Move> legalMoves = board.getLegalMoves(white);
    if (legalMoves.empty()) {
        return Move{};
    }

    return bestSearchMove(board, legalMoves, white);
}