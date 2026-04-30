#pragma once
#include <vector>
#include <string>

class SudokuSolver {
public:
    // Solves the board in-place. Returns true if solvable.
    bool solve(std::vector<std::vector<int>>& board);

    // Checks if placing `num` at (row, col) is valid
    bool isValid(const std::vector<std::vector<int>>& board, int row, int col, int num);

    // Returns difficulty: 0=Easy, 1=Medium, 2=Hard based on empty cells
    std::string getDifficulty(const std::vector<std::vector<int>>& board);

    // Validates the initial board (no duplicate conflicts)
    bool validateBoard(const std::vector<std::vector<int>>& board);

    // Stores solve steps for animation: each step is {row, col, value}
    struct Step {
        int row, col, value;
        bool backtrack;
    };
    std::vector<Step> steps;
    bool recordSteps = false;

private:
    bool solveHelper(std::vector<std::vector<int>>& board);
};
