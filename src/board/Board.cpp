
#include <array>
#include <iostream>
#include <vector>
#include <string>

namespace chess {

class Board {
public:
    using Row = std::array<char, 8>;
    using Grid = std::array<Row, 8>;

    Board() {
        initializeBoard();
    }

    std::vector<std::string> getCells() const {
        std::vector<std::string> result;
        result.reserve(8);
        for (const auto &row : grid) {
            result.emplace_back(row.begin(), row.end());
        }
        return result;
    }

    void print() const {
        std::cout << "Mock board state:\n";
        for (const auto &row : grid) {
            for (char cell : row) {
                std::cout << cell << ' ';
            }
            std::cout << '\n';
        }
    }

private:
    Grid grid;

    void initializeBoard() {
        const std::string startRow = "RNBQKBNR";
        const std::string pawnRow = "PPPPPPPP";
        const std::string emptyRow = "........";

        grid[0] = toRow(startRow);
        grid[1] = toRow(pawnRow);
        for (int row = 2; row < 6; ++row) {
            grid[row] = toRow(emptyRow);
        }
        grid[6] = toRow(pawnRow);
        grid[7] = toRow(startRow);
    }

    Row toRow(const std::string &line) const {
        Row row{};
        for (size_t col = 0; col < line.size() && col < row.size(); ++col) {
            row[col] = line[col];
        }
        return row;
    }
};

} // namespace chess
