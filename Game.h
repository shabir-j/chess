#ifndef GAME_H
#define GAME_H
#include "Board.h"
#include "Player.h"
#include <memory>
#include <string>

class Game {
    Board board;
    std::unique_ptr<Player> whitePlayer, blackPlayer;
    bool active = false;
    bool whiteTurn = true;
    bool customSetup = false;
    double whiteScore = 0, blackScore = 0;
    void finish(bool draw, bool winnerWhite);
    void afterMove();
public:
    Game();
    Board &getBoard();
    bool isActive() const;
    bool isWhiteTurn() const;
    bool start(const std::string &whiteType, const std::string &blackType);
    bool makeMove(const Move &m);
    bool moveComputer();
    bool resign();
    void beginSetup();
    void setSetupTurn(bool white);
    bool endSetup();
    void printScores() const;
};
#endif
