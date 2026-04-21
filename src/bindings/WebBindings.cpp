#include <emscripten/bind.h>
#include "../core/GameController.h"
#include "../core/ChessController.h"
#include "../core/CheckersController.h"
#include "../core/ChineseCheckersController.h"
#include "../core/ChineseCheckers4PController.h"
#include "../ai/MinimaxAI.h"

using namespace emscripten;
using namespace wasm_game;

class GameInstance {
public:
    GameInstance(int mode) {
        if (mode == static_cast<int>(GameMode::Checkers)) {
            controller = std::make_unique<CheckersController>();
        } else if (mode == static_cast<int>(GameMode::ChineseCheckers)) {
            controller = std::make_unique<ChineseCheckersController>();
        } else if (mode == static_cast<int>(GameMode::ChineseCheckers4P)) {
            controller = std::make_unique<ChineseCheckers4PController>();
        } else {
            controller = std::make_unique<ChessController>();
        }
    }

    void reset() {
        controller->reset();
    }

    bool makeMove(int fromRow, int fromCol, int toRow, int toCol) {
        return controller->makeMove(fromRow, fromCol, toRow, toCol);
    }

    std::vector<int> getValidMoves(int row, int col) const {
        return controller->getValidMoves(row, col);
    }

    int getPieceType(int row, int col) const {
        return controller->getPieceType(row, col);
    }

    int getPieceColor(int row, int col) const {
        return controller->getPieceColor(row, col);
    }

    int getCurrentTurn() const {
        return controller->getCurrentTurn();
    }

    std::vector<std::string> getMoveHistory() const {
        return controller->getMoveHistory();
    }

    std::vector<std::string> getHintMoves(int depth) const {
        return controller->suggestMoves(depth);
    }

    bool undo() {
        return controller->undo();
    }

    void replayHistory(int count) {
        controller->replayHistory(static_cast<size_t>(count));
    }

    std::string getStatusText() const {
        return controller->getStatusText();
    }

    std::string getGameModeName() const {
        return controller->getGameModeName();
    }

private:
    std::unique_ptr<GameController> controller;
};

EMSCRIPTEN_BINDINGS(chess_checkers_module) {
    register_vector<int>("IntVector");
    register_vector<std::string>("StringVector");

    enum_<GameMode>("GameMode")
        .value("Chess", GameMode::Chess)
        .value("Checkers", GameMode::Checkers)
        .value("ChineseCheckers", GameMode::ChineseCheckers)
        .value("ChineseCheckers4P", GameMode::ChineseCheckers4P);

    class_<GameInstance>("GameInstance")
        .constructor<int>()
        .function("reset", &GameInstance::reset)
        .function("makeMove", &GameInstance::makeMove)
        .function("getValidMoves", &GameInstance::getValidMoves)
        .function("getPieceType", &GameInstance::getPieceType)
        .function("getPieceColor", &GameInstance::getPieceColor)
        .function("getCurrentTurn", &GameInstance::getCurrentTurn)
        .function("getMoveHistory", &GameInstance::getMoveHistory)
        .function("getHintMoves", &GameInstance::getHintMoves)
        .function("undo", &GameInstance::undo)
        .function("replayHistory", &GameInstance::replayHistory)
        .function("getStatusText", &GameInstance::getStatusText)
        .function("getGameModeName", &GameInstance::getGameModeName);
}
