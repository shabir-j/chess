#include "Game.h"
#include <iostream>
#include <utility>
#include "Computer.h"
#include "Human.h"
using namespace std;

Game::Game() { board.setup(); }

Board& Game::getBoard() { return board; }

bool Game::isActive() const { return active; }

bool Game::isWhiteTurn() const { return whiteTurn; }

// create the requested player type
// return nullptr for invalid input
static unique_ptr<Player> makePlayer(const string& type, bool white) {
    if (type == "human") {
        return unique_ptr<Player>(new Human{white});
    }

    // check if the input is computer1, computer2, computer3, or computer4
    if (type.size() == 9 && type.substr(0, 8) == "computer" && type[8] >= '1' && type[8] <= '4') {
        return unique_ptr<Player>(new Computer{white, type[8] - '0'});  // -'0' turns char to int
    }
    return nullptr;
}

bool Game::start(const string& whiteType, const string& blackType) {
    // cant start a game if one is alr active
    if (active) {
        return false;
    }

    unique_ptr<Player> white = makePlayer(whiteType, true);
    unique_ptr<Player> black = makePlayer(blackType, false);

    if (!white || !black) {
        return false;
    }

    if (!customSetup) {
        board.setup();
        whiteTurn = true;
    } else if (!board.validSetup()) {
        // custom board must be valid
        return false;
    }

    // transfer ownership of the players to the game
    whitePlayer = move(white);
    blackPlayer = move(black);
    active = true;
    customSetup = false;
    board.displayBoard();
    return true;
}

void Game::finish(bool draw, bool winnerWhite) {
    active = false;
    if (draw) {
        whiteScore += 0.5;
        blackScore += 0.5;
    } else if (winnerWhite) {
        whiteScore += 1;
    } else {
        blackScore += 1;
    }
}

// runs after successful move
void Game::afterMove() {
    board.displayBoard();
    whiteTurn = !whiteTurn;  // switch turns

    // check whether next player is in check and find their legal moves
    bool check = board.isInCheck(whiteTurn);
    vector<Move> moves = board.getLegalMoves(whiteTurn);

    if (moves.empty()) {
        if (check) {
            cout << "Checkmate! " << (whiteTurn ? "Black" : "White") << " wins!" << endl;
            finish(false, !whiteTurn);  // player who just moved is the winner
        } else {
            cout << "Stalemate!" << endl;
            finish(true, false);
        }
    } else if (check) {
        cout << (whiteTurn ? "White" : "Black") << " is in check." << endl;
    }
}

// handle move entered by human
bool Game::makeMove(const Move& move) {
    if (!active) {
        return false;
    }
    // get player whose turn it is
    Player* player = whiteTurn ? whitePlayer.get() : blackPlayer.get();

    if (player->isComputer()) {
        return false;
    }
    // board checks whether move is legal
    if (!board.movePiece(move, whiteTurn)) {
        return false;
    }
    afterMove();
    return true;
}

bool Game::moveComputer() {
    // same as makeMove mostly
    if (!active) {
        return false;
    }
    Player* player = whiteTurn ? whitePlayer.get() : blackPlayer.get();
    if (!player->isComputer()) {
        return false;
    }

    // ask computer to choose a move
    Move move = player->chooseMove(board);

    if (!board.movePiece(move, whiteTurn)) {
        return false;
    }
    afterMove();
    return true;
}

bool Game::resign() {
    if (!active) {
        return false;
    }

    // current player resigns so opponent wins
    cout << (whiteTurn ? "Black" : "White") << " wins!" << endl;
    finish(false, !whiteTurn);
    return true;
}

// clear the board so the user can create a custom setup
void Game::beginSetup() {
    board.clearBoard();
    whiteTurn = true;
    customSetup = false;
}

// choose which colour moves first in the custom setup
void Game::setSetupTurn(bool white) {
    whiteTurn = white;
}

// check that the custom setup is valid before using it
bool Game::endSetup() {
    if (!board.validSetup()) {
        return false;
    }
    customSetup = true;
    return true;
}

void Game::printScores() const {
    cout << "Final Score:" << endl;
    cout << "White: " << whiteScore << endl;
    cout << "Black: " << blackScore << endl;
}
