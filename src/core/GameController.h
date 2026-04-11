#pragma once

#include "GameTypes.h"
#include <memory>
#include <string>
#include <vector>

namespace wasm_game {

class GameController {
public:
    virtual ~GameController() = default;

    virtual void reset() = 0;
    virtual bool makeMove(int fromRow, int fromCol, int toRow, int toCol) = 0;
    virtual bool isValidMove(int fromRow, int fromCol, int toRow, int toCol) const = 0;
    virtual std::vector<int> getValidMoves(int fromRow, int fromCol) const = 0;
    virtual std::vector<Move> getAllLegalMoves() const = 0;
    virtual bool applyMove(const Move& move, bool recordHistory = true) = 0;
    virtual bool isInCheck(PieceColor color) const = 0;
    virtual bool isGameOver() const = 0;
    virtual std::vector<std::string> suggestMoves(int depth) const = 0;
    virtual std::string getStatusText() const = 0;
    virtual std::unique_ptr<GameController> clone() const = 0;
    virtual std::string getGameModeName() const = 0;

    int getPieceType(int row, int col) const {
        if (row < 0 || row >= 8 || col < 0 || col >= 8) {
            return 0;
        }
        return static_cast<int>(board[row * 8 + col].type);
    }

    int getPieceColor(int row, int col) const {
        if (row < 0 || row >= 8 || col < 0 || col >= 8) {
            return 0;
        }
        return static_cast<int>(board[row * 8 + col].color);
    }

    int getCurrentTurn() const {
        return static_cast<int>(currentTurn);
    }

    std::vector<std::string> getMoveHistory() const {
        std::vector<std::string> result;
        result.reserve(moveHistory.size());
        for (const auto& move : moveHistory) {
            result.push_back(move.notation);
        }
        return result;
    }

    bool undo() {
        if (moveHistory.empty()) {
            return false;
        }
        moveHistory.pop_back();
        restoreFromHistory(moveHistory.size());
        return true;
    }

    virtual void replayHistory(size_t count) = 0;

protected:
    std::array<Piece, 64> board{};
    PieceColor currentTurn = PieceColor::White;
    std::vector<Move> moveHistory;

    void recordMove(const Move& move) {
        moveHistory.push_back(move);
    }

    virtual void restoreFromHistory(size_t count) = 0;
};

} // namespace wasm_game
