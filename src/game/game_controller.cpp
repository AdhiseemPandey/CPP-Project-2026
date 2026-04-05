

#include <iostream>
#include <string>
#include <vector>

namespace chess {

class GameController {
public:
    GameController() {
        reset();
    }

    void reset() {
        currentTurn = "White";
        history.clear();
        status = "Ready to play mock game.";
    }

    void startGame() {
        status = "Game started.";
        currentTurn = "White";
    }

    void movePiece(const std::string &from, const std::string &to) {
        history.push_back(from + "->" + to);
        currentTurn = (currentTurn == "White") ? "Black" : "White";
        status = "Moved piece from " + from + " to " + to + ".";
    }

    std::string getStatus() const {
        return status;
    }

    std::string getCurrentTurn() const {
        return currentTurn;
    }

    void printHistory() const {
        std::cout << "Mock move history:\n";
        for (const auto &entry : history) {
            std::cout << " - " << entry << '\n';
        }
    }

private:
    std::string currentTurn;
    std::string status;
    std::vector<std::string> history;
};

} // namespace chess
