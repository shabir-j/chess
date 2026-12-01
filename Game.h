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
    // game results
    bool checkmate = false;
    bool stalemate = false;
    bool resigned = false;
    bool winnerWhite = false;

    // linked list of positions before each completed action
    struct HistoryNode {
        Board previousBoard;
        bool previousWhiteTurn;
        bool previousActive;
        bool previousCheckmate;
        bool previousStalemate;
        bool previousResigned;
        bool previousWinnerWhite;
        double previousWhiteScore;
        double previousBlackScore;
        std::unique_ptr<HistoryNode> next;

        HistoryNode(const Board& board, bool turn, bool active, bool checkmate, bool stalemate, bool resigned, 
            bool winnerWhite, double whiteScore, double blackScore)
            : previousBoard{board}, previousWhiteTurn{turn}, previousActive{active}, previousCheckmate{checkmate},
              previousStalemate{stalemate}, previousResigned{resigned}, previousWinnerWhite{winnerWhite},
              previousWhiteScore{whiteScore}, previousBlackScore{blackScore} {}
    };
    
    std::unique_ptr<HistoryNode> history;
    void saveHistory();

    void finish(bool draw, bool winnerWhite);
    void afterMove();

public:
    Game();

    Board &getBoard();
    const Board& getBoard() const;

    bool isActive() const;
    bool isWhiteTurn() const;
    bool isCheckmate() const;
    bool isStalemate() const;
    bool hasResigned() const;
    bool didWhiteWin() const;
    double getWhiteScore() const;
    double getBlackScore() const;
    bool start(const std::string &whiteType, const std::string &blackType);
    bool makeMove(const Move &m);
    bool moveComputer();
    bool resign();
    void beginSetup();
    void setSetupTurn(bool white);
    bool endSetup();
    bool undoMove();
};

#endif