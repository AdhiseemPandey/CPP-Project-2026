#pragma once

#include "GameController.h"
#include "../ai/MinimaxAI.h"
#include <algorithm>
#include <array>
#include <string>
#include <utility>
#include <vector>

namespace wasm_game {

class ChineseCheckersController : public GameController {

private:
    // Track if a piece has multi-jumped in current turn
    std::array<bool, 64> hasJumpedThisTurn{};

    void setupBoard() {
        board.fill(Piece(PieceType::Empty, PieceColor::None));
        
        // White pieces in bottom-left corner (triangular formation)
        for (int row = 5; row < 8; ++row) {
            for (int col = 0; col <= (7 - row); ++col) {
                board[row * 8 + col] = Piece(PieceType::Man, PieceColor::White);
            }
        }
        
        // Black pieces in top-right corner (triangular formation)
        for (int row = 0; row < 3; ++row) {
            for (int col = 7; col >= (7 - row); --col) {
                board[row * 8 + col] = Piece(PieceType::Man, PieceColor::Black);
            }
        }
        
        hasJumpedThisTurn.fill(false);
    }

    Piece pieceAt(const Position& pos) const {
        return board[pos.toIndex()];
    }

    bool isValidDiagonal(int row, int col) const {
        return row >= 0 && row < 8 && col >= 0 && col < 8 && (row + col) % 2 == 1;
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
            if (to.valid() && isValidDiagonal(to.row, to.col) && pieceAt(to).type == PieceType::Empty) {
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
        auto moves = generateLegalMoves(currentTurn);
        return !moves.empty();
    }

    bool canJump() const {
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                Piece piece = board[row * 8 + col];
                if (piece.color != currentTurn) {
                    continue;
                }
                auto jumps = generateJumps(Position(row, col), piece);
                if (!jumps.empty()) {
                    return true;
                }
            }
        }
        return false;
    }

public:
    ChineseCheckersController() {
        reset();
    }

    void reset() override {
        setupBoard();
        currentTurn = PieceColor::White;
        moveHistory.clear();
        hasJumpedThisTurn.fill(false);
    }

    bool makeMove(int fromRow, int fromCol, int toRow, int toCol) override {
        Position from(fromRow, fromCol);
        Position to(toRow, toCol);
        
        if (!from.valid() || !to.valid()) {
            return false;
        }
        
        Piece piece = board[from.toIndex()];
        if (piece.color != currentTurn) {
            return false;
        }
        
        auto moves = generateLegalMoves(currentTurn);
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
        
        auto moves = generateLegalMoves(currentTurn);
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
        
        auto moves = generateLegalMoves(currentTurn);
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
        return generateLegalMoves(currentTurn);
    }

    bool applyMove(const Move& move, bool recordHistory = true) override {
        if (!move.from.valid() || move.path.empty()) {
            return false;
        }
        
        Piece piece = board[move.from.toIndex()];
        if (piece.color != currentTurn) {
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
        if (finalPos.row == 7 && piece.color == PieceColor::White) {
            piece.type = PieceType::Kinged;
        } else if (finalPos.row == 0 && piece.color == PieceColor::Black) {
            piece.type = PieceType::Kinged;
        }
        board[finalPos.toIndex()] = piece;
        
        if (recordHistory) {
            recordMove(move);
        }
        
        currentTurn = (currentTurn == PieceColor::White) ? PieceColor::Black : PieceColor::White;
        hasJumpedThisTurn.fill(false);
        
        return true;
    }

    bool isInCheck(PieceColor color) const override {
        return false; // Chinese Checkers doesn't have "check"
    }

    bool isGameOver() const override {
        // Game is over when one player reaches opponent's corner or can't move
        return !canMove();
    }

    std::vector<std::string> suggestMoves(int depth) const override {
        return MinimaxAI::suggestMoves(*this, depth);
    }

    std::string getStatusText() const override {
        if (isGameOver()) {
            PieceColor winner = (currentTurn == PieceColor::White) ? PieceColor::Black : PieceColor::White;
            return (winner == PieceColor::White) ? "White wins!" : "Black wins!";
        }
        return (currentTurn == PieceColor::White) ? "White's turn" : "Black's turn";
    }

    std::unique_ptr<GameController> clone() const override {
        auto cloned = std::make_unique<ChineseCheckersController>();
        cloned->board = board;
        cloned->currentTurn = currentTurn;
        cloned->moveHistory = moveHistory;
        cloned->hasJumpedThisTurn = hasJumpedThisTurn;
        return cloned;
    }

    std::string getGameModeName() const override {
        return "Chinese Checkers";
    }

    void replayHistory(size_t count) override {
        moveHistory.resize(count);
        setupBoard();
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
