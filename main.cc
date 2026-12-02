#include "Board.h"
#include "Game.h"
#include "Move.h"
#include "Piece.h"
#include "Tile.h"
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;


// true or false based on whether the square input is parsable/valid
bool parseSquare(const string &square, int &x, int &y){
    if (square.size() != 2) {
        return false;
    }

    char fileX = tolower(square[0]);
    char rankY = square[1];

    if (fileX < 'a' || fileX > 'h' || rankY < '1' || rankY > '8'){
        return false;
    }

    x = fileX - 'a';
    y = rankY - '1'; 
    return true;
}

bool gameSetup(Game &game){
    game.beginSetup();
    cout << "Entering setup mode \n";
    cout << game.getBoard();

    string inputLine;
    while(getline(cin, inputLine)){
        istringstream iss(inputLine);

        string oper;
        // Empty input for setup command
        if (!(iss >> oper)){
            continue;
        }

        if (oper == "+"){
            char symbol = '\0';
            string square;
            int x = -1, y = -1;
            if (!(iss >> symbol >> square) || !parseSquare(square, x, y)){
                cout << "Invalid Piece Placement Input. Should be of the format: + <piece> <square> \n";
                continue;
            }
            if (!game.getBoard().placePiece(symbol, x, y)){
                cout << "Could not place piece at " << square << ".\n";
                continue;
            }
            cout << game.getBoard();
        }
        else if (oper == "-"){
            string square;
            int x = -1;
            int y = -1;
            if (!(iss >> square) || !parseSquare(square, x, y)){
                cout << "Invalid Piece Removal Input. Should be of the format: - <square> \n";
                continue;
            }
            if (!game.getBoard().removeAt(x, y)) {
                cout << "Failed to remove piece at " << square << ".\n";
                continue;
            }
            cout << game.getBoard();
        }
        else if (oper == "="){
            string colour;
            if (!(iss >> colour)){
                cout << "Invalid Colour Turn Input. Should of the format: = <white or black> \n";
                continue;
            }
            if (colour == "white"){
                game.setSetupTurn(true);
            }
            else if (colour == "black"){
                game.setSetupTurn(false);
            }
            else {
                cout << "Invalid player colour. Can only be white or black! \n";
            }
            cout << "Current Turn: ";
            cout << colour << "\n";
        }
        else if (oper == "done"){
            if (game.endSetup()){
                cout << "Setup complete\n";
                cout << game.getBoard();
                cout << "Run 'game <white-player> <black-player>' to start.\n";
                return true;
            }
            cout << "Invalid board setup. Keep editing. \n";
        }
        else {
            cout << "Invalid Setup Command: " << oper << "\n";
        }
    }
    return false;
}

// Note: game parameter is constant as gameStatus should only be outputting
void gameStatus(const Game &game){
    if (game.isCheckmate()){
        cout << "Checkmate! " << (game.didWhiteWin() ? "White" : "Black") << " wins! \n";
    }
    else if (game.isStalemate()) {
        cout << "Stalemate! Draw game \n";
    } else if (game.hasResigned()) {
        cout << (game.didWhiteWin() ? "Black" : "White") << " resigns. " << (game.didWhiteWin() ? "White" : "Black") << " wins! \n";
    } else if (game.isActive() && game.getBoard().isInCheck(game.isWhiteTurn())) {
        cout << (game.isWhiteTurn() ? "White" : "Black") << " is in check.\n";
    }
}

void moveCommand(Game &game, istringstream &iss){
    if (!game.isActive()){
        cout << "No active game in progress. You can start one by running the command  'game <white-player> <black-player>. \n";
        return;
    }

    string fromSquare;
    // Missing the start Square part of the input (REVIEW THIS LATER)
    if(!(iss >> fromSquare)){
        if (!game.moveComputer()){
            cout << "Currently human's turn or computer move failed! \n";
            return;
        }
        // output the board before the move is made
        cout << game.getBoard();
        // check the game status after the move has been made
        gameStatus(game);
        return;
    }

    string toSquare;
    // Missing the endSqu
    if (!(iss >> toSquare)){
        cout << "Invalid Move Command. Should be in the format: move <start-square> <end-square> [promotion (pawn only)] \n";
        return;
    }

    int startSquareX = -1; 
    int startSquareY = -1;
    int endSquareX = -1;
    int endSquareY = -1;

    if (!parseSquare(fromSquare, startSquareX, startSquareY) || !parseSquare(toSquare, endSquareX, endSquareY)){
        cout << "Invalid Square Input! \n";
        return;
    }

    char promotion = 'Q'; // make queen the default for promotion
    string promotionTextInput;
    // check for the promotion input for when we have a pawn promotion occur
    if (iss >> promotionTextInput && !promotionTextInput.empty()){
        promotion = toupper(promotionTextInput[0]);
    }

    Move move{startSquareX, startSquareY, endSquareX, endSquareY, promotion};
    // valid that this move for the specific piece is allowed/legal
    if (!game.makeMove(move)){
        cout << "This is an illegal move! \n";
        return;
    }

    // output the updated board
    cout << game.getBoard();
    gameStatus(game);
}

int main(){
    Game game;
    bool awaitingGameSetupStart = false;
    string inputLine;

    while(getline(cin, inputLine)) {
        istringstream iss(inputLine);
        string command;
        
        // Empty Line case
        if(!(iss >> command)) {
            continue;
        }

        if (command == "game"){
            string whitePlayerType, blackPlayerType;
            // Check if missing inputs on game command
            if (!(iss >> whitePlayerType >> blackPlayerType)){
                cout << "Game command invalid. Should have: game <white-player> <black-player>\n";
                continue;
            }
            if (!game.start(whitePlayerType, blackPlayerType)){
                cout << "Game failed to start! \n";
                continue;
            }
            awaitingGameSetupStart = false;
            // Output Board after initial Game Creation
            cout << game.getBoard();
            // Output the current game status (ScoreBoard, whether a checkmate, stalemate has occurred, etc.)
            gameStatus(game);
        }
        else if (command == "move"){
            moveCommand(game, iss);
        } 
        else if (command == "undo") {
            if (!game.undoMove()) {
                cout << "No moves to undo.\n";
                continue;
            }
            cout << game.getBoard();
            gameStatus(game);
        }
        else if (command == "resign"){
            // Ensure that a game is active first before resigning
            if (!game.resign()){
                cout << "Cannot resign when there is no active game! \n";
                continue;
            }
            gameStatus(game);
        }
        else if (command == "setup"){
            // check if a game is already in progress as can't have more than 1 active game
            if(game.isActive()){
                cout << "Setup Failed! Another game is still active! \n";
                continue;
            }
            awaitingGameSetupStart = gameSetup(game);
        }
        else {
            cout << "Invalid Command: " << command << "\n";
        }
    }

    // Output final score after game ends
    cout << "Final Score: \n" << "White: " << game.getWhiteScore() << "\n" << "Black: " << game.getBlackScore() << "\n";

    return 0;
}