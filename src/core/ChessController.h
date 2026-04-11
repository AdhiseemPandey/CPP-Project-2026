#pragma once

#include "GameController.h"
#include "../ai/MinimaxAI.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

namespace wasm_game {

class ChessController : public GameController {

private:
    bool whiteKingMoved = false;
    bool blackKingMoved = false;
    bool whiteRookKingsideMoved = false;
    bool whiteRookQueensideMoved = false;
    bool blackRookKingsideMoved = false;
    bool blackRookQueensideMoved = false;
    int enPassantColumn = -1;

    void setupBoard() {
        board.fill(Piece(PieceType::Empty, PieceColor::None));
        board[0] = Piece(PieceType::Rook, PieceColor::White);
        board[1] = Piece(PieceType::Knight, PieceColor::White);
        board[2] = Piece(PieceType::Bishop, PieceColor::White);
        board[3] = Piece(PieceType::Queen, PieceColor::White);
        board[4] = Piece(PieceType::King, PieceColor::White);
        board[5] = Piece(PieceType::Bishop, PieceColor::White);
        board[6] = Piece(PieceType::Knight, PieceColor::White);
        board[7] = Piece(PieceType::Rook, PieceColor::White);
        for (int col = 0; col < 8; ++col) {
            board[8 + col] = Piece(PieceType::Pawn, PieceColor::White);
        }
        board[56] = Piece(PieceType::Rook, PieceColor::Black);
        board[57] = Piece(PieceType::Knight, PieceColor::Black);
        board[58] = Piece(PieceType::Bishop, PieceColor::Black);
        board[59] = Piece(PieceType::Queen, PieceColor::Black);
        board[60] = Piece(PieceType::King, PieceColor::Black);
        board[61] = Piece(PieceType::Bishop, PieceColor::Black);
        board[62] = Piece(PieceType::Knight, PieceColor::Black);
        board[63] = Piece(PieceType::Rook, PieceColor::Black);
        for (int col = 0; col < 8; ++col) {
            board[48 + col] = Piece(PieceType::Pawn, PieceColor::Black);
        }
    }

    bool isInBounds(int row, int col) const {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }

    Piece pieceAt(const Position& pos) const {
        return board[pos.toIndex()];
    }

    std::vector<Move> generateLegalMoves(PieceColor color) const {
        std::vector<Move> moves;
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                Piece piece = board[row * 8 + col];
                if (piece.color != color) {
                    continue;
                }
                Position from(row, col);
                auto pieceMoves = generatePieceMoves(from, piece);
                for (const auto& move : pieceMoves) {
                    if (isLegalAfterMove(move, color)) {
                        moves.push_back(move);
                    }
                }
            }
        }
        return moves;
    }

    std::vector<Move> generatePieceMoves(const Position& from, const Piece& piece) const {
        std::vector<Move> moves;
        if (piece.type == PieceType::Empty) {
            return moves;
        }

        switch (piece.type) {
            case PieceType::Pawn:
                appendPawnMoves(from, piece, moves);
                break;
            case PieceType::Knight:
                appendKnightMoves(from, piece, moves);
                break;
            case PieceType::Bishop:
                appendSlidingMoves(from, piece, moves, { {1, 1}, {1, -1}, {-1, 1}, {-1, -1} });
                break;
            case PieceType::Rook:
                appendSlidingMoves(from, piece, moves, { {1, 0}, {-1, 0}, {0, 1}, {0, -1} });
                break;
            case PieceType::Queen:
                appendSlidingMoves(from, piece, moves, { {1, 1}, {1, -1}, {-1, 1}, {-1, -1}, {1, 0}, {-1, 0}, {0, 1}, {0, -1} });
                break;
            case PieceType::King:
                appendKingMoves(from, piece, moves);
                break;
            default:
                break;
        }

        return moves;
    }

    void appendPawnMoves(const Position& from, const Piece& piece, std::vector<Move>& moves) const {
        int direction = (piece.color == PieceColor::White) ? 1 : -1;
        int startRow = (piece.color == PieceColor::White) ? 1 : 6;
        int promotionRow = (piece.color == PieceColor::White) ? 7 : 0;
        Position oneStep(from.row + direction, from.col);

        if (oneStep.valid() && pieceAt(oneStep).type == PieceType::Empty) {
            Move move(from, oneStep);
            move.promotion = (oneStep.row == promotionRow);
            moves.push_back(move);
            Position twoStep(from.row + 2 * direction, from.col);
            if (from.row == startRow && twoStep.valid() && pieceAt(twoStep).type == PieceType::Empty) {
                Move doubleMove(from, twoStep);
                moves.push_back(doubleMove);
            }
        }

        for (int delta = -1; delta <= 1; delta += 2) {
            Position captureSquare(from.row + direction, from.col + delta);
            if (!captureSquare.valid()) {
                continue;
            }
            Piece target = pieceAt(captureSquare);
            if (isEnemy(piece.color, target.color)) {
                Move captureMove(from, captureSquare);
                captureMove.promotion = (captureSquare.row == promotionRow);
                moves.push_back(captureMove);
            } else if (captureSquare.row == from.row + direction && captureSquare.col == enPassantColumn) {
                Position landing(from.row + direction, captureSquare.col);
                if (landing.valid() && pieceAt(landing).type == PieceType::Empty) {
                    Move captureMove(from, landing);
                    captureMove.enPassant = true;
                    captureMove.promotion = (landing.row == promotionRow);
                    moves.push_back(captureMove);
                }
            }
        }
    }

    void appendKnightMoves(const Position& from, const Piece& piece, std::vector<Move>& moves) const {
        static const std::array<std::pair<int, int>, 8> offsets = {
            std::make_pair(2, 1), std::make_pair(2, -1), std::make_pair(-2, 1), std::make_pair(-2, -1),
            std::make_pair(1, 2), std::make_pair(1, -2), std::make_pair(-1, 2), std::make_pair(-1, -2)
        };
        for (size_t i = 0; i < offsets.size(); ++i) {
            int dr = offsets[i].first;
            int dc = offsets[i].second;
            Position to(from.row + dr, from.col + dc);
            if (!to.valid()) {
                continue;
            }
            Piece target = pieceAt(to);
            if (!isFriendly(piece.color, target.color)) {
                moves.emplace_back(from, to);
            }
        }
    }

    void appendSlidingMoves(const Position& from, const Piece& piece,
                            std::vector<Move>& moves,
                            const std::initializer_list<std::pair<int, int>>& directions) const {
        for (const auto& direction : directions) {
            int dr = direction.first;
            int dc = direction.second;
            Position current(from.row + dr, from.col + dc);
            while (current.valid()) {
                Piece target = pieceAt(current);
                if (target.type == PieceType::Empty) {
                    moves.emplace_back(from, current);
                } else {
                    if (isEnemy(piece.color, target.color)) {
                        moves.emplace_back(from, current);
                    }
                    break;
                }
                current.row += dr;
                current.col += dc;
            }
        }
    }

    void appendKingMoves(const Position& from, const Piece& piece, std::vector<Move>& moves) const {
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) {
                    continue;
                }
                Position to(from.row + dr, from.col + dc);
                if (!to.valid()) {
                    continue;
                }
                Piece target = pieceAt(to);
                if (!isFriendly(piece.color, target.color)) {
                    moves.emplace_back(from, to);
                }
            }
        }
        appendCastlingMoves(from, piece, moves);
    }

    void appendCastlingMoves(const Position& from, const Piece& piece, std::vector<Move>& moves) const {
        if (isInCheck(piece.color)) {
            return;
        }
        if (piece.color == PieceColor::White && from.row == 0 && from.col == 4) {
            if (!whiteKingMoved && !whiteRookKingsideMoved && board[0 * 8 + 5].type == PieceType::Empty && board[0 * 8 + 6].type == PieceType::Empty) {
                if (!isSquareAttacked({0, 5}, PieceColor::Black) && !isSquareAttacked({0, 6}, PieceColor::Black)) {
                    Move castle(from, {0, 6});
                    castle.castle = true;
                    moves.push_back(castle);
                }
            }
            if (!whiteKingMoved && !whiteRookQueensideMoved && board[0 * 8 + 3].type == PieceType::Empty && board[0 * 8 + 2].type == PieceType::Empty && board[0 * 8 + 1].type == PieceType::Empty) {
                if (!isSquareAttacked({0, 3}, PieceColor::Black) && !isSquareAttacked({0, 2}, PieceColor::Black)) {
                    Move castle(from, {0, 2});
                    castle.castle = true;
                    moves.push_back(castle);
                }
            }
        }
        if (piece.color == PieceColor::Black && from.row == 7 && from.col == 4) {
            if (!blackKingMoved && !blackRookKingsideMoved && board[7 * 8 + 5].type == PieceType::Empty && board[7 * 8 + 6].type == PieceType::Empty) {
                if (!isSquareAttacked({7, 5}, PieceColor::White) && !isSquareAttacked({7, 6}, PieceColor::White)) {
                    Move castle(from, {7, 6});
                    castle.castle = true;
                    moves.push_back(castle);
                }
            }
            if (!blackKingMoved && !blackRookQueensideMoved && board[7 * 8 + 3].type == PieceType::Empty && board[7 * 8 + 2].type == PieceType::Empty && board[7 * 8 + 1].type == PieceType::Empty) {
                if (!isSquareAttacked({7, 3}, PieceColor::White) && !isSquareAttacked({7, 2}, PieceColor::White)) {
                    Move castle(from, {7, 2});
                    castle.castle = true;
                    moves.push_back(castle);
                }
            }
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

    bool isLegalAfterMove(const Move& move, PieceColor mover) const {
        ChessController copy = *this;
        copy.applyMove(move, false);
        return !copy.isInCheck(mover);
    }

    bool isSquareAttacked(const Position& target, PieceColor attacker) const {
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                Piece piece = board[row * 8 + col];
                if (piece.color != attacker) {
                    continue;
                }
                if (canPieceAttack(Position(row, col), target, piece)) {
                    return true;
                }
            }
        }
        return false;
    }

    bool canPieceAttack(const Position& from, const Position& to, const Piece& piece) const {
        int dRow = to.row - from.row;
        int dCol = to.col - from.col;
        int absRow = std::abs(dRow);
        int absCol = std::abs(dCol);

        switch (piece.type) {
            case PieceType::Pawn: {
                int direction = (piece.color == PieceColor::White) ? 1 : -1;
                return dRow == direction && absCol == 1;
            }
            case PieceType::Knight:
                return (absRow == 2 && absCol == 1) || (absRow == 1 && absCol == 2);
            case PieceType::Bishop:
                return absRow == absCol && pathIsClear(from, to);
            case PieceType::Rook:
                return (dRow == 0 || dCol == 0) && pathIsClear(from, to);
            case PieceType::Queen:
                return ((absRow == absCol) || (dRow == 0 || dCol == 0)) && pathIsClear(from, to);
            case PieceType::King:
                return absRow <= 1 && absCol <= 1;
            default:
                return false;
        }
    }

    bool pathIsClear(const Position& from, const Position& to) const {
        int dr = (to.row > from.row) ? 1 : ((to.row < from.row) ? -1 : 0);
        int dc = (to.col > from.col) ? 1 : ((to.col < from.col) ? -1 : 0);
        Position current(from.row + dr, from.col + dc);
        while (current != to) {
            if (board[current.toIndex()].type != PieceType::Empty) {
                return false;
            }
            current.row += dr;
            current.col += dc;
        }
        return true;
    }

    void updateCastlingRights(const Position& from, const Position& to, const Piece& movingPiece) {
        if (movingPiece.type == PieceType::King) {
            if (movingPiece.color == PieceColor::White) {
                whiteKingMoved = true;
            } else {
                blackKingMoved = true;
            }
        }
        if (movingPiece.type == PieceType::Rook) {
            if (movingPiece.color == PieceColor::White) {
                if (from.row == 0 && from.col == 0) {
                    whiteRookQueensideMoved = true;
                }
                if (from.row == 0 && from.col == 7) {
                    whiteRookKingsideMoved = true;
                }
            } else {
                if (from.row == 7 && from.col == 0) {
                    blackRookQueensideMoved = true;
                }
                if (from.row == 7 && from.col == 7) {
                    blackRookKingsideMoved = true;
                }
            }
        }
        if (to.row == 0 && to.col == 0) {
            whiteRookQueensideMoved = true;
        }
        if (to.row == 0 && to.col == 7) {
            whiteRookKingsideMoved = true;
        }
        if (to.row == 7 && to.col == 0) {
            blackRookQueensideMoved = true;
        }
        if (to.row == 7 && to.col == 7) {
            blackRookKingsideMoved = true;
        }
    }

    void updateEnPassant(const Position& from, const Position& to, const Piece& movingPiece) {
        enPassantColumn = -1;
        if (movingPiece.type == PieceType::Pawn && std::abs(to.row - from.row) == 2) {
            enPassantColumn = from.col;
        }
    }

    std::string notationForMove(const Move& move, const Piece& movingPiece) const {
        if (move.castle) {
            return (move.to.col == 6) ? "O-O" : "O-O-O";
        }

        std::string notation;
        if (movingPiece.type == PieceType::Pawn) {
            if (move.enPassant || board[move.to.toIndex()].type != PieceType::Empty) {
                notation.push_back('a' + move.from.col);
                notation.push_back('x');
            }
        } else {
            switch (movingPiece.type) {
                case PieceType::Knight: notation = "N"; break;
                case PieceType::Bishop: notation = "B"; break;
                case PieceType::Rook: notation = "R"; break;
                case PieceType::Queen: notation = "Q"; break;
                case PieceType::King: notation = "K"; break;
                default: break;
            }
            if (board[move.to.toIndex()].type != PieceType::Empty) {
                notation += 'x';
            }
        }
        notation += move.to.algebraic();
        if (move.promotion) {
            notation += "=Q";
        }
        return notation;
    }

public:
    ChessController() {
        reset();
    }

    void reset() override {
        currentTurn = PieceColor::White;
        moveHistory.clear();
        whiteKingMoved = false;
        blackKingMoved = false;
        whiteRookKingsideMoved = false;
        whiteRookQueensideMoved = false;
        blackRookKingsideMoved = false;
        blackRookQueensideMoved = false;
        enPassantColumn = -1;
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
        auto from = Position(fromRow, fromCol);
        for (const auto& move : generateLegalMoves(currentTurn)) {
            if (move.from == from) {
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
        PieceColor enemy = (movingPiece.color == PieceColor::White) ? PieceColor::Black : PieceColor::White;

        if (move.enPassant) {
            int capturedRow = move.from.row;
            int capturedCol = move.to.col;
            board[capturedRow * 8 + capturedCol] = Piece(PieceType::Empty, PieceColor::None);
        }

        if (move.castle) {
            bool white = movingPiece.color == PieceColor::White;
            if (move.to.col == 6) {
                int rank = white ? 0 : 7;
                board[rank * 8 + 5] = board[rank * 8 + 7];
                board[rank * 8 + 7] = Piece(PieceType::Empty, PieceColor::None);
            } else if (move.to.col == 2) {
                int rank = white ? 0 : 7;
                board[rank * 8 + 3] = board[rank * 8 + 0];
                board[rank * 8 + 0] = Piece(PieceType::Empty, PieceColor::None);
            }
        }

        board[move.to.toIndex()] = movingPiece;
        board[move.from.toIndex()] = Piece(PieceType::Empty, PieceColor::None);

        if (move.promotion) {
            board[move.to.toIndex()].type = PieceType::Queen;
        }

        updateCastlingRights(move.from, move.to, movingPiece);
        updateEnPassant(move.from, move.to, movingPiece);

        currentTurn = enemy;

        if (recordHistoryFlag) {
            Move finalMove = move;
            finalMove.notation = notationForMove(move, movingPiece);
            recordMove(finalMove);
        }

        return true;
    }

    bool isInCheck(PieceColor color) const override {
        Position kingSquare{-1, -1};
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                const Piece& candidate = board[row * 8 + col];
                if (candidate.type == PieceType::King && candidate.color == color) {
                    kingSquare = Position(row, col);
                    break;
                }
            }
            if (kingSquare.valid()) {
                break;
            }
        }
        if (!kingSquare.valid()) {
            return false;
        }
        return isSquareAttacked(kingSquare, (color == PieceColor::White) ? PieceColor::Black : PieceColor::White);
    }

    bool isGameOver() const override {
        auto moves = generateLegalMoves(currentTurn);
        return moves.empty();
    }

    std::vector<std::string> suggestMoves(int depth) const override {
        return MinimaxAI::suggestMoves(*this, depth);
    }

    std::string getStatusText() const override {
        auto moves = generateLegalMoves(currentTurn);
        if (moves.empty()) {
            if (isInCheck(currentTurn)) {
                return (currentTurn == PieceColor::White) ? "Black is checkmate" : "White is checkmate";
            }
            return "Stalemate";
        }
        if (isInCheck(currentTurn)) {
            return "Check";
        }
        return "Ready";
    }

    std::unique_ptr<GameController> clone() const override {
        return std::make_unique<ChessController>(*this);
    }

    std::string getGameModeName() const override {
        return "Chess";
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
