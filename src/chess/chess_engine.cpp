

#include <array>
#include <iostream>
#include <string>
#include <vector>

namespace chess {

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
};

class ChessEngine {
public:
    ChessEngine() {
        setupStartingPosition();
    }

    void setupStartingPosition() {
        board.fill({EMPTY, NONE});
        currentTurn = WHITE;
        history.clear();
        for (int i = 0; i < 8; ++i) {
            board[i + 8] = {PAWN, WHITE};
            board[i + 48] = {PAWN, BLACK};
        }
        board[0] = {ROOK, WHITE};
        board[1] = {KNIGHT, WHITE};
        board[2] = {BISHOP, WHITE};
        board[3] = {QUEEN, WHITE};
        board[4] = {KING, WHITE};
        board[5] = {BISHOP, WHITE};
        board[6] = {KNIGHT, WHITE};
        board[7] = {ROOK, WHITE};
        board[56] = {ROOK, BLACK};
        board[57] = {KNIGHT, BLACK};
        board[58] = {BISHOP, BLACK};
        board[59] = {QUEEN, BLACK};
        board[60] = {KING, BLACK};
        board[61] = {BISHOP, BLACK};
        board[62] = {KNIGHT, BLACK};
        board[63] = {ROOK, BLACK};
    }

    bool makeMove(int fromIndex, int toIndex) {
        if (fromIndex < 0 || fromIndex >= 64 || toIndex < 0 || toIndex >= 64) {
            return false;
        }
        if (board[fromIndex].type == EMPTY) {
            return false;
        }
        history.push_back({fromIndex, toIndex});
        board[toIndex] = board[fromIndex];
        board[fromIndex] = {EMPTY, NONE};
        currentTurn = (currentTurn == WHITE ? BLACK : WHITE);
        return true;
    }

    std::string getCurrentTurnName() const {
        return currentTurn == WHITE ? "White" : "Black";
    }

    void printBoard() const {
        std::cout << "Mock chess engine board:\n";
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                const Piece &piece = board[row * 8 + col];
                std::cout << pieceToChar(piece) << ' ';
            }
            std::cout << '\n';
        }
    }

private:
    std::array<Piece, 64> board;
    PieceColor currentTurn = WHITE;
    std::vector<std::pair<int, int>> history;

    char pieceToChar(const Piece &piece) const {
        if (piece.type == EMPTY) {
            return '.';
        }
        switch (piece.type) {
            case PAWN: return piece.color == WHITE ? 'P' : 'p';
            case KNIGHT: return piece.color == WHITE ? 'N' : 'n';
            case BISHOP: return piece.color == WHITE ? 'B' : 'b';
            case ROOK: return piece.color == WHITE ? 'R' : 'r';
            case QUEEN: return piece.color == WHITE ? 'Q' : 'q';
            case KING: return piece.color == WHITE ? 'K' : 'k';
            default: return '?';
        }
    }
};

} // namespace chess
