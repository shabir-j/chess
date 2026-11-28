#include "Game.h"
#include "Human.h"
using namespace std;

Game::Game() {
    board.setup();
}

Board& Game::getBoard() {
    return board;
}

bool Game::isActive() const {
    return active;
}

bool Game::isWhiteTurn() const {
    return whiteTurn;
}

bool Game::isCheckmate() const {
    return checkmate;
}

bool Game::isStalemate() const {
    return stalemate;
}

bool Game::hasResigned() const {
    return resigned;
}

bool Game::didWhiteWin() const {
    return winnerWhite;
}

double Game::getWhiteScore() const {
    return whiteScore;
}

double Game::getBlackScore() const {
    return blackScore;
}

// start a new game
bool Game::start(const string& whiteType, const string& blackType) {
    if (active) {
        return false;
    }

    // human vs human for now
    if (whiteType != "human" || blackType != "human") {
        return false;
    }

    if (!customSetup) {
        board.setup();
        whiteTurn = true;
    } else if (!board.validSetup()) {
        return false;
    }

    whitePlayer = make_unique<Human>(true);
    blackPlayer = make_unique<Human>(false);

    active = true;
    customSetup = false;

    checkmate = false;
    stalemate = false;
    resigned = false;
    winnerWhite = false;

    if (board.getLegalMoves(whiteTurn).empty()) {
        if (board.isInCheck(whiteTurn)) {
            checkmate = true;
            finish(false, !whiteTurn);
        } else {
            stalemate = true;
            finish(true, false);
        }
    }
    return true;
}

// end the game and update scores
void Game::finish(bool draw, bool whiteWon) {
    active = false;
    winnerWhite = whiteWon;

    if (draw) {
        whiteScore += 0.5;
        blackScore += 0.5;
    } else if (whiteWon) {
        whiteScore += 1;
    } else {
        blackScore += 1;
    }
}

// runs after a successful move
void Game::afterMove() {
    whiteTurn = !whiteTurn;

    // check whether the next player has legal moves
    bool check = board.isInCheck(whiteTurn);
    vector<Move> moves = board.getLegalMoves(whiteTurn);

    if (moves.empty()) {
        if (check) {
            checkmate = true;
            finish(false, !whiteTurn);
        } else {
            stalemate = true;
            finish(true, false);
        }
    }
}

// handle a human move
bool Game::makeMove(const Move& move) {
    if (!active) {
        return false;
    }

    Player* player = whiteTurn ? whitePlayer.get() : blackPlayer.get();

    if (player->isComputer()) {
        return false;
    }

    if (!board.movePiece(move, whiteTurn)) {
        return false;
    }

    afterMove();
    return true;
}

// computer moves will be added later
bool Game::moveComputer() {
    return false;
}

// current player resigns
bool Game::resign() {
    if (!active) {
        return false;
    }

    resigned = true;
    finish(false, !whiteTurn);

    return true;
}

// clear the board for custom setup
void Game::beginSetup() {
    board.clearBoard();
    whiteTurn = true;
    customSetup = false;
    checkmate = false;
    stalemate = false;
    resigned = false;
    winnerWhite = false;
}

// choose which colour moves first
void Game::setSetupTurn(bool white) {
    whiteTurn = white;
}

// check whether the custom setup is valid
bool Game::endSetup() {
    if (!board.validSetup()) {
        return false;
    }

    customSetup = true;
    return true;
}
