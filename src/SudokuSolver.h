#pragma once
#include "SudokuBoard.h"
#include <chrono>

/*
  SudokuSolver: solver that uses optimized recursive backtracking with:
    - row/col/box bitmasks for O(1) validity checks
    - Minimum Remaining Values (MRV) heuristic for next cell selection
  Provides statistics: recursive calls and backtracks, total time.
*/

struct SolverStats {
    long long recursiveCalls = 0;
    long long backtracks = 0;
    long long assignments = 0; // optional metric (how many placements attempted)
    double timeMs = 0.0;
};

class SudokuSolver {
public:
    SudokuSolver();

    // Load a board for solving (copy)
    void loadBoard(const SudokuBoard& board);

    // Solve the loaded board, return true when solved successfully.
    // stats is populated with performance information.
    bool solve(SudokuBoard& outBoard, SolverStats& stats);

    // Count number of solutions up to maxSolutions. Returns count (0..maxSolutions).
    // Useful to detect multiple solutions / uniqueness.
    int countSolutions(int maxSolutions, SolverStats* outStats = nullptr);

    // Quick checks
    bool validateLoadedBoard() const;
    bool hasImmediateContradiction() const;

private:
    // Recursive solver function
    bool solveRecursive();

    // Select next empty cell using MRV. If no empty cell, returns false (board solved).
    // If found, returns true and sets r,c and candidate mask (bits for allowed digits).
    bool selectCellMRV(int& r, int& c, int& mask) const;

    // Utilities
    inline int boxIndex(int r, int c) const { return (r/3)*3 + (c/3); }
    inline int popcount(int x) const { return __builtin_popcount(x); }
    inline int popLowestBit(int& mask) const {
        int lsb = mask & -mask;
        int digit = __builtin_ctz(lsb) + 1; // 1..9
        mask ^= lsb;
        return digit;
    }

private:
    SudokuBoard m_board;          // working copy of board
    int rowMask[9];              // bit set => digit used in row
    int colMask[9];
    int boxMask[9];

    SolverStats m_stats;
    std::chrono::steady_clock::time_point m_start;

    // For countSolutions
    int m_foundSolutions;
};
