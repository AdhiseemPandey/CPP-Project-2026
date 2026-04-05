

#include <string>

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

inline const char *toString(PieceType type) {
    switch (type) {
        case EMPTY: return "Empty";
        case PAWN: return "Pawn";
        case KNIGHT: return "Knight";
        case BISHOP: return "Bishop";
        case ROOK: return "Rook";
        case QUEEN: return "Queen";
        case KING: return "King";
        default: return "Unknown";
    }
}

inline const char *toString(PieceColor color) {
    switch (color) {
        case NONE: return "None";
        case WHITE: return "White";
        case BLACK: return "Black";
        default: return "Unknown";
    }
}

inline std::string describePiece(PieceType type, PieceColor color) {
    return std::string(toString(color)) + " " + toString(type);
}

} // namespace chess
