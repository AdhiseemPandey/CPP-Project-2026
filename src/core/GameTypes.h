#pragma once

#include <array>
#include <string>
#include <vector>

namespace wasm_game {

enum class PieceType {
    Empty = 0,
    Pawn = 1,
    Knight,
    Bishop,
    Rook,
    Queen,
    King,
    Man,
    Kinged
};

enum class PieceColor {
    None = 0,
    White = 1,
    Black = 2,
    Red = 3,
    Yellow = 4
};

enum class GameMode {
    Chess = 1,
    Checkers = 2,
    ChineseCheckers = 3,
    ChineseCheckers4P = 4
};

inline bool isEnemy(PieceColor a, PieceColor b) {
    return a != PieceColor::None && b != PieceColor::None && a != b;
}

inline bool isFriendly(PieceColor a, PieceColor b) {
    return a != PieceColor::None && a == b;
}

inline char fileLetter(int col) {
    return static_cast<char>('a' + col);
}

struct Position {
    int row;
    int col;

    Position(int r = -1, int c = -1) : row(r), col(c) {}

    bool valid() const {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }

    int toIndex() const {
        return row * 8 + col;
    }

    std::string algebraic() const {
        if (!valid()) {
            return "--";
        }
        return std::string(1, fileLetter(col)) + std::to_string(row + 1);
    }

    bool operator==(Position other) const {
        return row == other.row && col == other.col;
    }

    bool operator!=(Position other) const {
        return !(*this == other);
    }
};

struct Piece {
    PieceType type;
    PieceColor color;

    Piece() : type(PieceType::Empty), color(PieceColor::None) {}
    Piece(PieceType t, PieceColor c) : type(t), color(c) {}
};

struct Move {
    Position from;
    Position to;
    std::vector<Position> captures;
    std::vector<Position> path;
    bool promotion = false;
    bool castle = false;
    bool enPassant = false;
    std::string notation;

    Move() = default;
    Move(Position from_, Position to_) : from(from_), to(to_) {
        path.push_back(from_);
    }
};

} // namespace wasm_game
