#include "src/chess/bindings.cpp"
#include <emscripten/bind.h>
#include <vector>
#include <string>
#include <algorithm>

using namespace emscripten;

enum PieceType {
    EMPTY = 0,
    PAWN = 1,
    KNIGHT = 2,
    BISHOP = 3,
    ROOK = 4,
    QUEEN = 5,
    KING = 6
};

enum PieceColor {
    NONE = 0,
    WHITE = 1,
    BLACK = 2
};

struct Piece {
    PieceType type;
    PieceColor color;

    Piece() : type(EMPTY), color(NONE) {}
    Piece(PieceType t, PieceColor c) : type(t), color(c) {}
};

class ChessGame {
private:
    Piece board[8][8];
    PieceColor currentTurn;
    bool whiteKingMoved;
    bool blackKingMoved;
    bool whiteRookKingsideMoved;
    bool whiteRookQueensideMoved;
    bool blackRookKingsideMoved;
    bool blackRookQueensideMoved;
    int enPassantFile;

    void initializeBoard() {
        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
                board[row][col] = Piece(EMPTY, NONE);
            }
        }

        board[0][0] = Piece(ROOK, WHITE);
        board[0][1] = Piece(KNIGHT, WHITE);
        board[0][2] = Piece(BISHOP, WHITE);
        board[0][3] = Piece(QUEEN, WHITE);
        board[0][4] = Piece(KING, WHITE);
        board[0][5] = Piece(BISHOP, WHITE);
        board[0][6] = Piece(KNIGHT, WHITE);
        board[0][7] = Piece(ROOK, WHITE);

        for (int col = 0; col < 8; col++) {
            board[1][col] = Piece(PAWN, WHITE);
        }

        board[7][0] = Piece(ROOK, BLACK);
        board[7][1] = Piece(KNIGHT, BLACK);
        board[7][2] = Piece(BISHOP, BLACK);
        board[7][3] = Piece(QUEEN, BLACK);
        board[7][4] = Piece(KING, BLACK);
        board[7][5] = Piece(BISHOP, BLACK);
        board[7][6] = Piece(KNIGHT, BLACK);
        board[7][7] = Piece(ROOK, BLACK);

        for (int col = 0; col < 8; col++) {
            board[6][col] = Piece(PAWN, BLACK);
        }
    }

    bool isInBounds(int row, int col) const {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }

    bool isSquareUnderAttack(int row, int col, PieceColor attackingColor) const {
        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) {
                if (board[r][c].color == attackingColor) {
                    if (canPieceAttackSquare(r, c, row, col)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool canPieceAttackSquare(int fromRow, int fromCol, int toRow, int toCol) const {
        Piece piece = board[fromRow][fromCol];

        if (piece.type == PAWN) {
            int direction = (piece.color == WHITE) ? 1 : -1;
            if (toRow == fromRow + direction && (toCol == fromCol - 1 || toCol == fromCol + 1)) {
                return true;
            }
        } else if (piece.type == KNIGHT) {
            int dr = abs(toRow - fromRow);
            int dc = abs(toCol - fromCol);
            if ((dr == 2 && dc == 1) || (dr == 1 && dc == 2)) {
                return true;
            }
        } else if (piece.type == BISHOP || piece.type == QUEEN) {
            if (abs(toRow - fromRow) == abs(toCol - fromCol)) {
                int dr = (toRow > fromRow) ? 1 : -1;
                int dc = (toCol > fromCol) ? 1 : -1;
                int r = fromRow + dr;
                int c = fromCol + dc;
                while (r != toRow || c != toCol) {
                    if (board[r][c].type != EMPTY) return false;
                    r += dr;
                    c += dc;
                }
                return true;
            }
        }

        if (piece.type == ROOK || piece.type == QUEEN) {
            if (toRow == fromRow || toCol == fromCol) {
                int dr = (toRow > fromRow) ? 1 : ((toRow < fromRow) ? -1 : 0);
                int dc = (toCol > fromCol) ? 1 : ((toCol < fromCol) ? -1 : 0);
                int r = fromRow + dr;
                int c = fromCol + dc;
                while (r != toRow || c != toCol) {
                    if (board[r][c].type != EMPTY) return false;
                    r += dr;
                    c += dc;
                }
                return true;
            }
        }

        if (piece.type == KING) {
            if (abs(toRow - fromRow) <= 1 && abs(toCol - fromCol) <= 1) {
                return true;
            }
        }

        return false;
    }

    bool isKingInCheck(PieceColor kingColor) const {
        int kingRow = -1, kingCol = -1;
        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) {
                if (board[r][c].type == KING && board[r][c].color == kingColor) {
                    kingRow = r;
                    kingCol = c;
                    break;
                }
            }
            if (kingRow != -1) break;
        }

        if (kingRow == -1) return false;

        PieceColor enemyColor = (kingColor == WHITE) ? BLACK : WHITE;
        return isSquareUnderAttack(kingRow, kingCol, enemyColor);
    }

public:
    ChessGame() : currentTurn(WHITE), whiteKingMoved(false), blackKingMoved(false),
                  whiteRookKingsideMoved(false), whiteRookQueensideMoved(false),
                  blackRookKingsideMoved(false), blackRookQueensideMoved(false),
                  enPassantFile(-1) {
        initializeBoard();
    }

    int getPieceType(int row, int col) const {
        if (!isInBounds(row, col)) return 0;
        return board[row][col].type;
    }

    int getPieceColor(int row, int col) const {
        if (!isInBounds(row, col)) return 0;
        return board[row][col].color;
    }

    int getCurrentTurn() const {
        return currentTurn;
    }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol) {
        if (!isInBounds(fromRow, fromCol) || !isInBounds(toRow, toCol)) {
            return false;
        }

        Piece piece = board[fromRow][fromCol];

        if (piece.type == EMPTY || piece.color != currentTurn) {
            return false;
        }

        if (fromRow == toRow && fromCol == toCol) {
            return false;
        }

        Piece target = board[toRow][toCol];
        if (target.color == piece.color) {
            return false;
        }

        bool validMove = false;

        switch (piece.type) {
            case PAWN: {
                int direction = (piece.color == WHITE) ? 1 : -1;
                int startRow = (piece.color == WHITE) ? 1 : 6;

                if (toCol == fromCol && target.type == EMPTY) {
                    if (toRow == fromRow + direction) {
                        validMove = true;
                    } else if (fromRow == startRow && toRow == fromRow + 2 * direction) {
                        if (board[fromRow + direction][fromCol].type == EMPTY) {
                            validMove = true;
                        }
                    }
                } else if (abs(toCol - fromCol) == 1 && toRow == fromRow + direction) {
                    if (target.type != EMPTY) {
                        validMove = true;
                    } else if (toCol == enPassantFile) {
                        int enPassantRow = (piece.color == WHITE) ? 4 : 3;
                        if (fromRow == enPassantRow) {
                            validMove = true;
                        }
                    }
                }
                break;
            }
            case KNIGHT: {
                int dr = abs(toRow - fromRow);
                int dc = abs(toCol - fromCol);
                validMove = (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
                break;
            }
            case BISHOP: {
                if (abs(toRow - fromRow) == abs(toCol - fromCol)) {
                    int dr = (toRow > fromRow) ? 1 : -1;
                    int dc = (toCol > fromCol) ? 1 : -1;
                    int r = fromRow + dr;
                    int c = fromCol + dc;
                    validMove = true;
                    while (r != toRow || c != toCol) {
                        if (board[r][c].type != EMPTY) {
                            validMove = false;
                            break;
                        }
                        r += dr;
                        c += dc;
                    }
                }
                break;
            }
            case ROOK: {
                if (toRow == fromRow || toCol == fromCol) {
                    int dr = (toRow > fromRow) ? 1 : ((toRow < fromRow) ? -1 : 0);
                    int dc = (toCol > fromCol) ? 1 : ((toCol < fromCol) ? -1 : 0);
                    int r = fromRow + dr;
                    int c = fromCol + dc;
                    validMove = true;
                    while (r != toRow || c != toCol) {
                        if (board[r][c].type != EMPTY) {
                            validMove = false;
                            break;
                        }
                        r += dr;
                        c += dc;
                    }
                }
                break;
            }
            case QUEEN: {
                bool diagonal = (abs(toRow - fromRow) == abs(toCol - fromCol));
                bool straight = (toRow == fromRow || toCol == fromCol);

                if (diagonal || straight) {
                    int dr = (toRow > fromRow) ? 1 : ((toRow < fromRow) ? -1 : 0);
                    int dc = (toCol > fromCol) ? 1 : ((toCol < fromCol) ? -1 : 0);
                    int r = fromRow + dr;
                    int c = fromCol + dc;
                    validMove = true;
                    while (r != toRow || c != toCol) {
                        if (board[r][c].type != EMPTY) {
                            validMove = false;
                            break;
                        }
                        r += dr;
                        c += dc;
                    }
                }
                break;
            }
            case KING: {
                if (abs(toRow - fromRow) <= 1 && abs(toCol - fromCol) <= 1) {
                    validMove = true;
                }
                break;
            }
            default:
                break;
        }

        if (!validMove) return false;

        Piece originalTo = board[toRow][toCol];
        board[toRow][toCol] = piece;
        board[fromRow][fromCol] = Piece(EMPTY, NONE);

        bool inCheck = isKingInCheck(piece.color);

        board[fromRow][fromCol] = piece;
        board[toRow][toCol] = originalTo;

        return !inCheck;
    }

    bool makeMove(int fromRow, int fromCol, int toRow, int toCol) {
        if (!isValidMove(fromRow, fromCol, toRow, toCol)) {
            return false;
        }

        Piece piece = board[fromRow][fromCol];

        enPassantFile = -1;

        if (piece.type == PAWN) {
            int direction = (piece.color == WHITE) ? 1 : -1;
            if (abs(toRow - fromRow) == 2) {
                enPassantFile = fromCol;
            }

            if (toCol != fromCol && board[toRow][toCol].type == EMPTY) {
                board[fromRow][toCol] = Piece(EMPTY, NONE);
            }

            if ((piece.color == WHITE && toRow == 7) || (piece.color == BLACK && toRow == 0)) {
                board[toRow][toCol] = Piece(QUEEN, piece.color);
                board[fromRow][fromCol] = Piece(EMPTY, NONE);
                currentTurn = (currentTurn == WHITE) ? BLACK : WHITE;
                return true;
            }
        }

        if (piece.type == KING) {
            if (piece.color == WHITE) whiteKingMoved = true;
            else blackKingMoved = true;
        }

        if (piece.type == ROOK) {
            if (piece.color == WHITE) {
                if (fromCol == 0) whiteRookQueensideMoved = true;
                if (fromCol == 7) whiteRookKingsideMoved = true;
            } else {
                if (fromCol == 0) blackRookQueensideMoved = true;
                if (fromCol == 7) blackRookKingsideMoved = true;
            }
        }

        board[toRow][toCol] = piece;
        board[fromRow][fromCol] = Piece(EMPTY, NONE);

        currentTurn = (currentTurn == WHITE) ? BLACK : WHITE;
        return true;
    }

    void reset() {
        currentTurn = WHITE;
        whiteKingMoved = false;
        blackKingMoved = false;
        whiteRookKingsideMoved = false;
        whiteRookQueensideMoved = false;
        blackRookKingsideMoved = false;
        blackRookQueensideMoved = false;
        enPassantFile = -1;
        initializeBoard();
    }

    bool isInCheck() const {
        return isKingInCheck(currentTurn);
    }
};

EMSCRIPTEN_BINDINGS(chess_module) {
    class_<ChessGame>("ChessGame")
        .constructor<>()
        .function("getPieceType", &ChessGame::getPieceType)
        .function("getPieceColor", &ChessGame::getPieceColor)
        .function("getCurrentTurn", &ChessGame::getCurrentTurn)
        .function("isValidMove", &ChessGame::isValidMove)
        .function("makeMove", &ChessGame::makeMove)
        .function("reset", &ChessGame::reset)
        .function("isInCheck", &ChessGame::isInCheck);
}
