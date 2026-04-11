#include "MinimaxAI.h"
#include <algorithm>
#include <limits>

namespace wasm_game {

static int pieceValue(PieceType type, const std::string& mode) {
    if (mode == "Chess") {
        switch (type) {
            case PieceType::Pawn: return 100;
            case PieceType::Knight: return 320;
            case PieceType::Bishop: return 330;
            case PieceType::Rook: return 500;
            case PieceType::Queen: return 900;
            case PieceType::King: return 20000;
            default: return 0;
        }
    }
    if (mode == "Checkers") {
        switch (type) {
            case PieceType::Man: return 100;
            case PieceType::Kinged: return 175;
            default: return 0;
        }
    }
    return 0;
}

static int evaluateBoard(const GameController& game) {
    if (game.isGameOver()) {
        if (game.getCurrentTurn() == static_cast<int>(PieceColor::White)) {
            return -100000;
        }
        return 100000;
    }

    std::string mode = game.getGameModeName();
    int score = 0;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            int typeValue = game.getPieceType(row, col);
            if (typeValue == 0) {
                continue;
            }
            PieceType type = static_cast<PieceType>(typeValue);
            PieceColor color = static_cast<PieceColor>(game.getPieceColor(row, col));
            int value = pieceValue(type, mode);
            score += (color == PieceColor::White) ? value : -value;
        }
    }
    return score;
}

static int minimax(GameController& game, int depth, int alpha, int beta, bool maximizingPlayer) {
    if (depth == 0 || game.isGameOver()) {
        return evaluateBoard(game);
    }

    auto moves = game.getAllLegalMoves();
    if (moves.empty()) {
        return evaluateBoard(game);
    }

    if (maximizingPlayer) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            auto child = game.clone();
            child->applyMove(move, false);
            int value = minimax(*child, depth - 1, alpha, beta, false);
            best = std::max(best, value);
            alpha = std::max(alpha, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }

    int best = std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        auto child = game.clone();
        child->applyMove(move, false);
        int value = minimax(*child, depth - 1, alpha, beta, true);
        best = std::min(best, value);
        beta = std::min(beta, best);
        if (beta <= alpha) {
            break;
        }
    }
    return best;
}

std::vector<std::string> MinimaxAI::suggestMoves(const GameController& game, int depth) {
    std::vector<std::pair<int, std::string>> scoredMoves;
    auto moves = game.getAllLegalMoves();
    bool whiteToMove = game.getCurrentTurn() == static_cast<int>(PieceColor::White);
    for (const auto& move : moves) {
        auto child = game.clone();
        child->applyMove(move, false);
        int score = minimax(*child, std::max(0, depth - 1), std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), !whiteToMove);
        scoredMoves.emplace_back(score, move.notation);
    }
    std::sort(scoredMoves.begin(), scoredMoves.end(), [whiteToMove](const auto& a, const auto& b) {
        return whiteToMove ? a.first > b.first : a.first < b.first;
    });

    std::vector<std::string> suggestion;
    for (size_t i = 0; i < scoredMoves.size() && i < 3; ++i) {
        suggestion.push_back(scoredMoves[i].second);
    }
    return suggestion;
}

} // namespace wasm_game
