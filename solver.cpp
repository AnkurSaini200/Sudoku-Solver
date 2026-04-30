#include "solver.h"
#include <algorithm>

bool SudokuSolver::isValid(const std::vector<std::vector<int>>& board, int row, int col, int num) {
    // Check row
    for (int j = 0; j < 9; j++)
        if (board[row][j] == num) return false;

    // Check column
    for (int i = 0; i < 9; i++)
        if (board[i][col] == num) return false;

    // Check 3x3 box
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[boxRow + i][boxCol + j] == num) return false;

    return true;
}

bool SudokuSolver::solveHelper(std::vector<std::vector<int>>& board) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (isValid(board, i, j, num)) {
                        board[i][j] = num;
                        if (recordSteps)
                            steps.push_back({i, j, num, false});

                        if (solveHelper(board)) return true;

                        board[i][j] = 0;
                        if (recordSteps)
                            steps.push_back({i, j, 0, true});
                    }
                }
                return false;
            }
        }
    }
    return true;
}

bool SudokuSolver::solve(std::vector<std::vector<int>>& board) {
    steps.clear();
    return solveHelper(board);
}

bool SudokuSolver::validateBoard(const std::vector<std::vector<int>>& board) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int val = board[i][j];
            if (val == 0) continue;
            if (val < 1 || val > 9) return false;

            // Temporarily remove and check validity
            auto temp = board;
            temp[i][j] = 0;
            if (!isValid(temp, i, j, val)) return false;
        }
    }
    return true;
}

std::string SudokuSolver::getDifficulty(const std::vector<std::vector<int>>& board) {
    int empty = 0;
    for (auto& row : board)
        for (int cell : row)
            if (cell == 0) empty++;

    if (empty <= 30) return "Easy";
    if (empty <= 45) return "Medium";
    return "Hard";
}
