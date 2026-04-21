#pragma once

#include "GameController.h"
#include "../ai/MinimaxAI.h"
#include <algorithm>
#include <array>
#include <string>
#include <utility>
#include <vector>

namespace wasm_game {

class ChineseCheckers4PController : public GameController {

private:
    int currentPlayerIndex = 0; // 0=White, 1=Black, 2=Red, 3=Yellow
    std::array<PieceColor, 4> playerColors = {PieceColor::White, PieceColor::Black, PieceColor::Red, PieceColor::Yellow};

    void setupBoard() {
        board.fill(Piece(PieceType::Empty, PieceColor::None));
        
        // White pieces in bottom-left corner (rows 5-7, cols 0-2)
        for (int row = 5; row < 8; ++row) {
            for (int col = 0; col <= (7 - row); ++col) {
                board[row * 8 + col] = Piece(PieceType::Man, PieceColor::White);
            }
        }
        
        // Red pieces in top-left corner (rows 0-2, cols 0-2)
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col <= row; ++col) {
                board[row * 8 + col] = Piece(PieceType::Man, PieceColor::Red);
            }
        }
        
        // Black pieces in top-right corner (rows 0-2, cols 5-7)
        for (int row = 0; row < 3; ++row) {
            for (int col = 7; col >= (7 - row); --col) {
                board[row * 8 + col] = Piece(PieceType::Man, PieceColor::Black);
            }
        }
        
        // Yellow pieces in bottom-right corner (rows 5-7, cols 5-7)
        for (int row = 5; row < 8; ++row) {
            for (int col = 7; col >= (7 - (7 - row)); --col) {
                board[row * 8 + col] = Piece(PieceType::Man, PieceColor::Yellow);
            }
        }
    }

    Piece pieceAt(const Position& pos) const {
        return board[pos.toIndex()];
    }

    std::vector<Move> generateLegalMoves(PieceColor color) const {
        std::vector<Move> captures;
        std::vector<Move> quietMoves;
        
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                Piece piece = board[row * 8 + col];
                if (piece.color != color) {
                    continue;
                }
                
                Position from(row, col);
                
                // Generate jumps (mandatory in Chinese Checkers)
                auto jumps = generateJumps(from, piece);
                captures.insert(captures.end(), jumps.begin(), jumps.end());
                
                // Only generate simple moves if no jumps available
                if (jumps.empty()) {
                    auto moves = generateSimpleMoves(from, piece);
                    quietMoves.insert(quietMoves.end(), moves.begin(), moves.end());
                }
            }
        }
        
        if (!captures.empty()) {
            return captures;
        }
        return quietMoves;
    }

    std::vector<Move> generateSimpleMoves(const Position& from, const Piece& piece) const {
        std::vector<Move> moves;
        
        // All 4 diagonal directions
        std::array<std::pair<int, int>, 4> directions = {{
            {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
        }};
        
        for (auto [rowDelta, colDelta] : directions) {
            Position to(from.row + rowDelta, from.col + colDelta);
            if (to.valid() && pieceAt(to).type == PieceType::Empty) {
                Move move(from, to);
                move.path.push_back(to);
                move.notation = from.algebraic() + "-" + to.algebraic();
                moves.push_back(move);
            }
        }
        
        return moves;
    }

    std::vector<Move> generateJumps(const Position& from, const Piece& piece) const {
        std::vector<Move> results;
        std::vector<Position> path = {from};
        std::array<Piece, 64> snapshot = board;
        std::vector<Position> captured;
        
        collectJumps(from, piece, snapshot, path, captured, results);
        
        return results;
    }

    void collectJumps(const Position& currentPosition, const Piece& piece, std::array<Piece, 64> boardSnapshot,
                      std::vector<Position> path, std::vector<Position> captured,
                      std::vector<Move>& results) const {
        bool found = false;
        
        // Try all 4 diagonal directions
        std::array<std::pair<int, int>, 4> directions = {{
            {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
        }};
        
        for (auto [rowDelta, colDelta] : directions) {
            Position enemy(currentPosition.row + rowDelta, currentPosition.col + colDelta);
            Position landing(currentPosition.row + 2 * rowDelta, currentPosition.col + 2 * colDelta);
            
            if (!enemy.valid() || !landing.valid()) {
                continue;
            }
            
            Piece enemyPiece = boardSnapshot[enemy.toIndex()];
            Piece landingPiece = boardSnapshot[landing.toIndex()];
            
            // Check if there's an enemy to jump over and empty landing square
            if (isEnemy(piece.color, enemyPiece.color) && landingPiece.type == PieceType::Empty) {
                // Check if we haven't already captured this piece
                if (std::find(captured.begin(), captured.end(), enemy) == captured.end()) {
                    found = true;
                    
                    // Create new board state after this jump
                    std::array<Piece, 64> newBoard = boardSnapshot;
                    newBoard[currentPosition.toIndex()] = Piece(PieceType::Empty, PieceColor::None);
                    newBoard[landing.toIndex()] = piece;
                    newBoard[enemy.toIndex()] = Piece(PieceType::Empty, PieceColor::None);
                    
                    // Add to path and captured
                    std::vector<Position> newPath = path;
                    newPath.push_back(landing);
                    std::vector<Position> newCaptured = captured;
                    newCaptured.push_back(enemy);
                    
                    // Recursively look for more jumps
                    std::vector<Move> furtherJumps;
                    collectJumps(landing, piece, newBoard, newPath, newCaptured, furtherJumps);
                    
                    if (furtherJumps.empty()) {
                        // No more jumps - this is a complete move
                        Move move(path[0], landing);
                        move.path = newPath;
                        move.notation = path[0].algebraic() + "x" + landing.algebraic() + "(" + std::to_string(newCaptured.size()) + ")";
                        results.push_back(move);
                    } else {
                        // Add all extended jumps
                        results.insert(results.end(), furtherJumps.begin(), furtherJumps.end());
                    }
                }
            }
        }
    }

    bool canMove() const {
        auto moves = generateLegalMoves(playerColors[currentPlayerIndex]);
        return !moves.empty();
    }

    PieceColor getCurrentColor() const {
        return playerColors[currentPlayerIndex];
    }

    std::string getPlayerName(PieceColor color) const {
        switch (color) {
            case PieceColor::White: return "White";
            case PieceColor::Black: return "Black";
            case PieceColor::Red: return "Red";
            case PieceColor::Yellow: return "Yellow";
            default: return "Unknown";
        }
    }

public:
    ChineseCheckers4PController() {
        reset();
    }

    void reset() override {
        setupBoard();
        currentPlayerIndex = 0;
        currentTurn = PieceColor::White;
        moveHistory.clear();
    }

    bool makeMove(int fromRow, int fromCol, int toRow, int toCol) override {
        Position from(fromRow, fromCol);
        Position to(toRow, toCol);
        
        if (!from.valid() || !to.valid()) {
            return false;
        }
        
        Piece piece = board[from.toIndex()];
        if (piece.color != getCurrentColor()) {
            return false;
        }
        
        auto moves = generateLegalMoves(getCurrentColor());
        for (const auto& move : moves) {
            if (move.from.row == from.row && move.from.col == from.col &&
                move.path.back().row == to.row && move.path.back().col == to.col) {
                return applyMove(move);
            }
        }
        
        return false;
    }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol) const override {
        Position from(fromRow, fromCol);
        Position to(toRow, toCol);
        
        auto moves = generateLegalMoves(getCurrentColor());
        for (const auto& move : moves) {
            if (move.from == from && move.path.back() == to) {
                return true;
            }
        }
        return false;
    }

    std::vector<int> getValidMoves(int fromRow, int fromCol) const override {
        Position from(fromRow, fromCol);
        std::vector<int> result;
        
        auto moves = generateLegalMoves(getCurrentColor());
        for (const auto& move : moves) {
            if (move.from == from) {
                for (const auto& pos : move.path) {
                    result.push_back(pos.row);
                    result.push_back(pos.col);
                }
                break;
            }
        }
        
        return result;
    }

    std::vector<Move> getAllLegalMoves() const override {
        return generateLegalMoves(getCurrentColor());
    }

    bool applyMove(const Move& move, bool recordHistory = true) override {
        if (!move.from.valid() || move.path.empty()) {
            return false;
        }
        
        Piece piece = board[move.from.toIndex()];
        if (piece.color != getCurrentColor()) {
            return false;
        }
        
        Position finalPos = move.path.back();
        
        // Remove piece from starting position
        board[move.from.toIndex()] = Piece(PieceType::Empty, PieceColor::None);
        
        // Remove captured pieces (if any)
        for (int i = 0; i + 1 < move.path.size(); ++i) {
            Position from = move.path[i];
            Position to = move.path[i + 1];
            int midRow = (from.row + to.row) / 2;
            int midCol = (from.col + to.col) / 2;
            if (std::abs(from.row - to.row) == 2) {
                board[midRow * 8 + midCol] = Piece(PieceType::Empty, PieceColor::None);
            }
        }
        
        // Place piece at final position (check for promotion)
        // For 4-player: promote based on reaching opposite corner area
        bool shouldPromote = false;
        if (piece.color == PieceColor::White && finalPos.row <= 1) {
            shouldPromote = true; // Reached top
        } else if (piece.color == PieceColor::Black && finalPos.row >= 6) {
            shouldPromote = true; // Reached bottom
        } else if (piece.color == PieceColor::Red && finalPos.row >= 6) {
            shouldPromote = true; // Reached bottom
        } else if (piece.color == PieceColor::Yellow && finalPos.row <= 1) {
            shouldPromote = true; // Reached top
        }
        
        if (shouldPromote && piece.type == PieceType::Man) {
            piece.type = PieceType::Kinged;
        }
        board[finalPos.toIndex()] = piece;
        
        if (recordHistory) {
            recordMove(move);
        }
        
        // Move to next player
        currentPlayerIndex = (currentPlayerIndex + 1) % 4;
        currentTurn = playerColors[currentPlayerIndex];
        
        return true;
    }

    bool isInCheck(PieceColor color) const override {
        return false; // Chinese Checkers doesn't have "check"
    }

    bool isGameOver() const override {
        // Game is over when current player can't move
        return !canMove();
    }

    std::vector<std::string> suggestMoves(int depth) const override {
        return MinimaxAI::suggestMoves(*this, depth);
    }

    std::string getStatusText() const override {
        if (isGameOver()) {
            PieceColor loser = getCurrentColor();
            return getPlayerName(loser) + " has no valid moves!";
        }
        return getPlayerName(getCurrentColor()) + "'s turn";
    }

    std::unique_ptr<GameController> clone() const override {
        auto cloned = std::make_unique<ChineseCheckers4PController>();
        cloned->board = board;
        cloned->currentTurn = currentTurn;
        cloned->moveHistory = moveHistory;
        cloned->currentPlayerIndex = currentPlayerIndex;
        return cloned;
    }

    std::string getGameModeName() const override {
        return "Chinese Checkers 4P";
    }

    void replayHistory(size_t count) override {
        moveHistory.resize(count);
        setupBoard();
        currentPlayerIndex = 0;
        currentTurn = PieceColor::White;
        for (const auto& move : moveHistory) {
            applyMove(move, false);
        }
    }

protected:
    void restoreFromHistory(size_t count) override {
        replayHistory(count);
    }
};

} // namespace wasm_game
