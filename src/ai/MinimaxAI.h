#pragma once

#include "../core/GameController.h"
#include <string>
#include <vector>

namespace wasm_game {

class MinimaxAI {
public:
    static std::vector<std::string> suggestMoves(const GameController& game, int depth = 2);
};

} // namespace wasm_game
