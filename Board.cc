#include "Board.h"
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <memory>
#include <string>
#include <utility>
#include "Bishop.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Piece.h"
#include "Queen.h"
#include "Rook.h"
using namespace std;

Board::Board() {
    // give every tile its position
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            tiles[y][x].setPosition(x, y);
        }
    }
}

bool Board::inBounds(int x, int y) const {
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

Tile& Board::getTile(int x, int y) {
    return tiles[y][x];
}

const Tile& Board::getTile(int x, int y) const {
    return tiles[y][x];
}

int Board::getEpX() const {
    return epX;
}

int Board::getEpY() const {
    return epY;
}

void Board::clearBoard() {
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            tiles[y][x].removePiece();
        }
    }

    epX = -1;
    epY = -1;
}

unique_ptr<Piece> Board::createPiece(char symbol) const {
    bool white = isupper(symbol);
    char type = toupper(symbol);

    if (type == 'K') return make_unique<King>(white);
    if (type == 'Q') return make_unique<Queen>(white);
    if (type == 'R') return make_unique<Rook>(white);
    if (type == 'B') return make_unique<Bishop>(white);
    if (type == 'N') return make_unique<Knight>(white);
    if (type == 'P') return make_unique<Pawn>(white);

    return nullptr;
}

bool Board::placePiece(char symbol, int x, int y) {
    if (!inBounds(x, y)) {
        return false;
    }

    unique_ptr<Piece> piece = createPiece(symbol);

    if (piece == nullptr) {
        return false;
    }

    tiles[y][x].setPiece(std::move(piece));

    epX = -1;
    epY = -1;
    return true;
}

bool Board::removeAt(int x, int y) {
    if (!inBounds(x, y)) {
        return false;
    }

    tiles[y][x].removePiece();

    epX = -1;
    epY = -1;
    return true;
}

void Board::setup() {
    clearBoard();

    // place the pawns
    for (int x = 0; x < 8; ++x) {
        tiles[1][x].setPiece(make_unique<Pawn>(true));
        tiles[6][x].setPiece(make_unique<Pawn>(false));
    }

    // place the remaining pieces
    const string whitePieces = "RNBQKBNR";
    const string blackPieces = "rnbqkbnr";

    for (int x = 0; x < 8; ++x) {
        tiles[0][x].setPiece(createPiece(whitePieces[x]));
        tiles[7][x].setPiece(createPiece(blackPieces[x]));
    }
}

ostream& operator<<(ostream& out, const Board& board) {
    for (int y = 7; y >= 0; --y) {
        out << "    +---+---+---+---+---+---+---+---+\n";
        out << "  " << y + 1 << " |";

        for (int x = 0; x <= 7; ++x) {
            const Tile& tile = board.getTile(x, y);
            char symbol = ' ';

            if (tile.hasPiece()) {
                symbol = tile.getPiece()->getSymbol();
            } else if (tile.getColour()) {
                symbol = '_';
            }

            out << setw(2) << symbol << " |";  // align pieces with each square
        }

        out << "\n";
    }

    out << "    +---+---+---+---+---+---+---+---+\n";
    out << "      a   b   c   d   e   f   g   h\n";

    return out;
}

bool Board::isAttacked(int x, int y, bool byWhite) const {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Piece* piece = tiles[row][col].getPiece();

            if (piece == nullptr) {
                continue;
            }

            if (piece->getColour() != byWhite) {
                continue;
            }

            if (piece->canAttack(*this, col, row, x, y)) {
                return true;
            }
        }
    }

    return false;
}

bool Board::isInCheck(bool white) const {
    char king = white ? 'K' : 'k';

    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece* piece = tiles[y][x].getPiece();

            if (piece != nullptr && piece->getSymbol() == king) {
                return isAttacked(x, y, !white);
            }
        }
    }

    return true;
}

bool Board::givesCheck(const Move& move, bool white) {
    Board copy = *this;

    if (!copy.movePiece(move, white)) {
        return false;
    }

    return copy.isInCheck(!white);
}

bool Board::validSetup() const {
    int whiteKings = 0;
    int blackKings = 0;

    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece* piece = tiles[y][x].getPiece();

            if (piece == nullptr) {
                continue;
            }

            char symbol = piece->getSymbol();

            if (symbol == 'K') {
                ++whiteKings;
            }

            if (symbol == 'k') {
                ++blackKings;
            }

            // pawns cannot be on the first or last row
            if ((symbol == 'P' || symbol == 'p') && (y == 0 || y == 7)) {
                return false;
            }
        }
    }

    return whiteKings == 1 && blackKings == 1 && !isInCheck(true) && !isInCheck(false);
}

bool Board::basicMove(const Move& move, bool white) const {
    int startX = move.startX;
    int startY = move.startY;
    int endX = move.endX;
    int endY = move.endY;

    // check coordinates
    if (!inBounds(startX, startY) || !inBounds(endX, endY)) {
        return false;
    }

    if (startX == endX && startY == endY) {
        return false;
    }

    Piece* piece = tiles[startY][startX].getPiece();
    Piece* target = tiles[endY][endX].getPiece();

    if (piece == nullptr) {
        return false;
    }

    // check whose turn it is
    if (piece->getColour() != white) {
        return false;
    }

    // cannot capture your own piece
    if (target != nullptr && target->getColour() == white) {
        return false;
    }

    // cannot capture a king
    if (target != nullptr && toupper(target->getSymbol()) == 'K') {
        return false;
    }

    // each piece checks its own movement rules
    return piece->validateMove(
        *this, startX, startY, endX, endY);
}

bool Board::kingSafeAfter(const Move& move, bool white) {
    int startX = move.startX;
    int startY = move.startY;
    int endX = move.endX;
    int endY = move.endY;

    // save the moving and captured pieces
    unique_ptr<Piece> movingPiece = tiles[startY][startX].removePiece();

    unique_ptr<Piece> capturedPiece = tiles[endY][endX].removePiece();

    unique_ptr<Piece> enPassantPawn;

    char pieceType = toupper(movingPiece->getSymbol());

    bool isCastling = pieceType == 'K' && startY == endY && abs(endX - startX) == 2;

    bool isEnPassant = pieceType == 'P' && startX != endX && capturedPiece == nullptr;

    // temporarily remove the pawn captured by en passant
    if (isEnPassant) {
        enPassantPawn = tiles[startY][endX].removePiece();
    }

    // temporarily move the rook for castling
    int rookStartX = 0;
    int rookEndX = 0;

    if (isCastling) {
        if (endX == 6) {
            rookStartX = 7;
            rookEndX = 5;
        } else {
            rookStartX = 0;
            rookEndX = 3;
        }

        tiles[startY][rookEndX].setPiece(tiles[startY][rookStartX].removePiece());
    }

    // temporarily move the piece
    tiles[endY][endX].setPiece(std::move(movingPiece));

    // check whether the king is safe
    bool safe = !isInCheck(white);

    // restore the moving and captured pieces
    tiles[startY][startX].setPiece(tiles[endY][endX].removePiece());

    tiles[endY][endX].setPiece(std::move(capturedPiece));

    // restore the en passant pawn
    if (isEnPassant) {
        tiles[startY][endX].setPiece(std::move(enPassantPawn));
    }

    // restore the rook
    if (isCastling) {
        tiles[startY][rookStartX].setPiece(tiles[startY][rookEndX].removePiece());
    }

    return safe;
}

bool Board::isLegalMove(const Move& move, bool white) {
    return basicMove(move, white) && kingSafeAfter(move, white);
}

bool Board::movePiece(const Move& move, bool white) {
    // check whether the move is legal
    if (!isLegalMove(move, white)) {
        return false;
    }

    int startX = move.startX;
    int startY = move.startY;
    int endX = move.endX;
    int endY = move.endY;

    Piece* piece = tiles[startY][startX].getPiece();
    char pieceType = toupper(piece->getSymbol());

    bool isCastling = pieceType == 'K' && startY == endY && abs(endX - startX) == 2;

    bool isEnPassant = pieceType == 'P' && startX != endX && !tiles[endY][endX].hasPiece();

    // remove the captured pawn for en passant
    if (isEnPassant) {
        tiles[startY][endX].removePiece();
    }

    // move the piece to its destination
    tiles[endY][endX].setPiece(tiles[startY][startX].removePiece());

    piece->setMoved(true);

    // move the rook for castling
    if (isCastling) {
        int rookStartX;
        int rookEndX;

        if (endX == 6) {
            rookStartX = 7;
            rookEndX = 5;
        } else {
            rookStartX = 0;
            rookEndX = 3;
        }

        Piece* rook = tiles[startY][rookStartX].getPiece();

        tiles[startY][rookEndX].setPiece(tiles[startY][rookStartX].removePiece());

        rook->setMoved(true);
    }

    // reset the en passant target
    epX = -1;
    epY = -1;

    // set a new target when a pawn moves two squares
    if (pieceType == 'P' && abs(endY - startY) == 2) {
        epX = startX;
        epY = (startY + endY) / 2;
    }

    // promote a pawn on the final row
    if (pieceType == 'P' &&
        ((white && endY == 7) || (!white && endY == 0))) {
        char promotion = toupper(move.promotion);

        if (promotion != 'Q' && promotion != 'R' && promotion != 'B' && promotion != 'N') {
            promotion = 'Q';
        }

        if (!white) {
            promotion = tolower(promotion);
        }

        tiles[endY][endX].setPiece(createPiece(promotion));
    }

    return true;
}

// find legal moves for checkmate and stalemate
vector<Move> Board::getLegalMoves(bool white) {
    vector<Move> moves;

    // find the player's pieces
    for (int startY = 0; startY < 8; ++startY) {
        for (int startX = 0; startX < 8; ++startX) {
            Piece* piece = tiles[startY][startX].getPiece();

            if (piece == nullptr || piece->getColour() != white) {
                continue;
            }

            // check every possible destination
            for (int endY = 0; endY < 8; ++endY) {
                for (int endX = 0; endX < 8; ++endX) {
                    Move move{startX, startY, endX, endY};

                    if (isLegalMove(move, white)) {
                        moves.push_back(move);
                    }
                }
            }
        }
    }

    return moves;
}
