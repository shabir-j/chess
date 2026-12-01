#include "Game.h"
#include "Human.h"
#include "Computer.h"
using namespace std;

Game::Game() {
    board.setup();
}

Board& Game::getBoard() {
    return board;
}
const Board& Game::getBoard() const {
    return board;
}

void Game::saveHistory() {
    auto node = make_unique<HistoryNode>(board, whiteTurn, active, checkmate, stalemate, resigned, winnerWhite, whiteScore, blackScore);
    node->next = move(history);
    history = move(node);
}
bool Game::undoMove() {
    if (history == nullptr) {
        return false;
    }

    board = history->previousBoard;
    whiteTurn = history->previousWhiteTurn;
    active = history->previousActive;
    checkmate = history->previousCheckmate;
    stalemate = history->previousStalemate;
    resigned = history->previousResigned;
    winnerWhite = history->previousWinnerWhite;
    whiteScore = history->previousWhiteScore;
    blackScore = history->previousBlackScore;

    history = move(history->next);
    return true;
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

bool Game::start(const string& whiteType, const string& blackType) {
    if (active) {
        return false;
    }

    // check player types, TODO: computer4?
    if (whiteType != "human" && whiteType != "computer1" && whiteType != "computer2" && whiteType != "computer3") {
        return false;
    }

    if (blackType != "human" && blackType != "computer1" && blackType != "computer2" && blackType != "computer3") {
        return false;
    }

    // set up the board
    if (!customSetup) {
        board.setup();
        whiteTurn = true;
    } else if (!board.validSetup()) {
        return false;
    }

    // create the white player
    if (whiteType == "human") {
        whitePlayer = make_unique<Human>(true);
    } else {
        int level = whiteType[8] - '0';
        whitePlayer = make_unique<Computer>(true, level);
    }

    // create the black player
    if (blackType == "human") {
        blackPlayer = make_unique<Human>(false);
    } else {
        int level = blackType[8] - '0';
        blackPlayer = make_unique<Computer>(false, level);
    }

    history.reset();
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
    saveHistory();
    if (!board.movePiece(move, whiteTurn)) {
        undoMove();
        return false;
    }

    afterMove();
    return true;
}

bool Game::moveComputer() {
    if (!active) {
        return false;
    }

    Player* player;

    if (whiteTurn) {
        player = whitePlayer.get();
    } else {
        player = blackPlayer.get();
    }

    // make sure it is a computer's turn
    if (!player->isComputer()) {
        return false;
    }

    // ask the computer to choose a move
    Move move = player->chooseMove(board);

    // make the chosen move
    saveHistory();
    if (!board.movePiece(move, whiteTurn)) {
        undoMove();
        return false;
    }

    afterMove();
    return true;
}


// current player resigns
bool Game::resign() {
    if (!active) {
        return false;
    }

    saveHistory();
    resigned = true;
    finish(false, !whiteTurn);

    return true;
}

// clear the board for custom setup
void Game::beginSetup() {
    history.reset();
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
