#pragma once

#include "GameController.h"
#include "../ai/MinimaxAI.h"
#include <algorithm>
#include <array>
#include <string>
#include <utility>
#include <vector>

namespace wasm_game {

class CheckersController : public GameController {

private:
    void setupBoard() {
        board.fill(Piece(PieceType::Empty, PieceColor::None));
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 8; ++col) {
                if ((row + col) % 2 == 1) {
                    board[row * 8 + col] = Piece(PieceType::Man, PieceColor::Black);
                }
            }
        }
        for (int row = 5; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                if ((row + col) % 2 == 1) {
                    board[row * 8 + col] = Piece(PieceType::Man, PieceColor::White);
                }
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
                auto jumps = generateJumps(from, piece);
                captures.insert(captures.end(), jumps.begin(), jumps.end());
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
        std::array<int, 2> directions = {1, -1};
        std::array<int, 2> ranks;
        if (piece.type == PieceType::Man) {
            int forward = (piece.color == PieceColor::White) ? -1 : 1;
            ranks = {forward, forward};
        } else {
            ranks = {1, -1};
        }
        for (int rowDelta : ranks) {
            for (int colDelta : directions) {
                Position to(from.row + rowDelta, from.col + colDelta);
                if (!to.valid()) {
                    continue;
                }
                if (pieceAt(to).type == PieceType::Empty) {
                    Move move(from, to);
                    move.path.push_back(to);
                    moves.push_back(move);
                }
            }
        }
        return moves;
    }

    std::vector<Move> generateJumps(const Position& from, const Piece& piece) const {
        std::vector<Move> results;
        std::array<int, 2> directions = {1, -1};
        std::vector<Position> path = {from};
        std::array<Piece, 64> snapshot = board;
        collectJumps(from, piece, snapshot, path, {}, results);
        return results;
    }

    void collectJumps(const Position& currentPosition, const Piece& piece, std::array<Piece, 64> boardSnapshot,
                      std::vector<Position> path, std::vector<Position> captured,
                      std::vector<Move>& results) const {
        bool found = false;
        std::vector<std::pair<int, int>> directions;
        if (piece.type == PieceType::Kinged) {
            directions = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
        } else if (piece.color == PieceColor::White) {
            directions = {{-1, -1}, {-1, 1}};
        } else {
            directions = {{1, -1}, {1, 1}};
        }

        for (const auto& direction : directions) {
            int dr = direction.first;
            int dc = direction.second;
            Position middle(currentPosition.row + dr, currentPosition.col + dc);
            Position landing(currentPosition.row + dr * 2, currentPosition.col + dc * 2);
            if (!landing.valid() || !middle.valid()) {
                continue;
            }
            Piece midPiece = boardSnapshot[middle.toIndex()];
            Piece destinationPiece = boardSnapshot[landing.toIndex()];
            if (isEnemy(piece.color, midPiece.color) && destinationPiece.type == PieceType::Empty) {
                auto nextBoard = boardSnapshot;
                nextBoard[currentPosition.toIndex()] = Piece(PieceType::Empty, PieceColor::None);
                nextBoard[middle.toIndex()] = Piece(PieceType::Empty, PieceColor::None);
                nextBoard[landing.toIndex()] = piece;

                std::vector<Position> nextPath = path;
                nextPath.push_back(landing);
                std::vector<Position> nextCaptured = captured;
                nextCaptured.push_back(middle);

                collectJumps(landing, piece, nextBoard, nextPath, nextCaptured, results);
                found = true;
            }
        }

        if (!found && captured.size() > 0) {
            Move move(path.front(), path.back());
            move.path = path;
            move.captures = captured;
            results.push_back(move);
        }
    }

    Move findMatchingMove(const Position& from, const Position& to) const {
        for (const auto& move : generateLegalMoves(currentTurn)) {
            if (move.from == from && move.to == to) {
                return move;
            }
        }
        return Move();
    }

    std::string notationForMove(const Move& move) const {
        std::string notation = move.from.algebraic();
        if (move.captures.empty()) {
            notation += '-';
            notation += move.to.algebraic();
        } else {
            for (size_t index = 1; index < move.path.size(); ++index) {
                notation += 'x';
                notation += move.path[index].algebraic();
            }
        }
        return notation;
    }

public:
    CheckersController() {
        reset();
    }

    void reset() override {
        currentTurn = PieceColor::White;
        moveHistory.clear();
        setupBoard();
    }

    bool makeMove(int fromRow, int fromCol, int toRow, int toCol) override {
        Position from(fromRow, fromCol);
        Position to(toRow, toCol);
        auto move = findMatchingMove(from, to);
        if (move.from.valid() && move.to.valid()) {
            applyMove(move, true);
            return true;
        }
        return false;
    }

    bool isValidMove(int fromRow, int fromCol, int toRow, int toCol) const override {
        Position from(fromRow, fromCol);
        Position to(toRow, toCol);
        return findMatchingMove(from, to).from.valid();
    }

    std::vector<int> getValidMoves(int fromRow, int fromCol) const override {
        std::vector<int> result;
        Position origin(fromRow, fromCol);
        for (const auto& move : generateLegalMoves(currentTurn)) {
            if (move.from == origin) {
                result.push_back(move.to.row);
                result.push_back(move.to.col);
            }
        }
        return result;
    }

    std::vector<Move> getAllLegalMoves() const override {
        return generateLegalMoves(currentTurn);
    }

    bool applyMove(const Move& move, bool recordHistoryFlag = true) override {
        if (!move.from.valid() || !move.to.valid()) {
            return false;
        }

        Piece movingPiece = board[move.from.toIndex()];
        board[move.from.toIndex()] = Piece(PieceType::Empty, PieceColor::None);
        board[move.to.toIndex()] = movingPiece;

        for (const auto& capture : move.captures) {
            board[capture.toIndex()] = Piece(PieceType::Empty, PieceColor::None);
        }

        if ((movingPiece.color == PieceColor::White && move.to.row == 0) ||
            (movingPiece.color == PieceColor::Black && move.to.row == 7)) {
            board[move.to.toIndex()].type = PieceType::Kinged;
        }

        currentTurn = (movingPiece.color == PieceColor::White) ? PieceColor::Black : PieceColor::White;
        if (recordHistoryFlag) {
            Move finalMove = move;
            finalMove.notation = notationForMove(move);
            recordMove(finalMove);
        }
        return true;
    }

    bool isInCheck(PieceColor) const override {
        return false;
    }

    bool isGameOver() const override {
        return generateLegalMoves(currentTurn).empty();
    }

    std::vector<std::string> suggestMoves(int depth) const override {
        return MinimaxAI::suggestMoves(*this, depth);
    }

    std::string getStatusText() const override {
        auto moves = generateLegalMoves(currentTurn);
        if (moves.empty()) {
            return (currentTurn == PieceColor::White) ? "Black wins" : "White wins";
        }
        return "Ready";
    }

    std::unique_ptr<GameController> clone() const override {
        return std::make_unique<CheckersController>(*this);
    }

    std::string getGameModeName() const override {
        return "Checkers";
    }

    void replayHistory(size_t count) override {
        if (count > moveHistory.size()) {
            count = moveHistory.size();
        }
        moveHistory.resize(count);
        restoreFromHistory(count);
    }

protected:
    void restoreFromHistory(size_t count) override {
        std::vector<Move> snapshot(moveHistory.begin(), moveHistory.begin() + count);
        moveHistory = snapshot;
        reset();
        for (const auto& move : snapshot) {
            applyMove(move, false);
        }
        moveHistory = snapshot;
    }

};

} // namespace wasm_game
