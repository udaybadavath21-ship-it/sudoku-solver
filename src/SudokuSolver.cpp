#include "SudokuSolver.h"
#include <cstring>
#include <functional>

static constexpr int FULL_MASK = 0x1FF; // bits 0..8 for digits 1..9

SudokuSolver::SudokuSolver() {
    std::memset(rowMask, 0, sizeof(rowMask));
    std::memset(colMask, 0, sizeof(colMask));
    std::memset(boxMask, 0, sizeof(boxMask));
}

void SudokuSolver::loadBoard(const SudokuBoard& board) {
    m_board = board; // copy
    std::memset(rowMask, 0, sizeof(rowMask));
    std::memset(colMask, 0, sizeof(colMask));
    std::memset(boxMask, 0, sizeof(boxMask));
    // initialize masks
    auto& g = m_board.grid();
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            int v = g[r][c];
            if (!v) continue;
            int bit = 1 << (v - 1);
            rowMask[r] |= bit;
            colMask[c] |= bit;
            boxMask[boxIndex(r,c)] |= bit;
        }
    }
}

bool SudokuSolver::validateLoadedBoard() const {
    return m_board.validate();
}

bool SudokuSolver::hasImmediateContradiction() const {
    return m_board.hasImmediateContradiction();
}

bool SudokuSolver::selectCellMRV(int& outR, int& outC, int& outMask) const {
    const auto& g = m_board.grid();
    int bestCount = 10;
    bool foundEmpty = false;
    outMask = -1;
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (g[r][c] != 0) continue;
            foundEmpty = true;
            int used = rowMask[r] | colMask[c] | boxMask[boxIndex(r,c)];
            int mask = (~used) & FULL_MASK;
            int cnt = popcount(mask);
            if (cnt == 0) {
                outR = r; outC = c; outMask = 0;
                return true; // dead-end cell found
            }
            if (cnt < bestCount) {
                bestCount = cnt;
                outR = r; outC = c; outMask = mask;
                if (bestCount == 1) return true; // optimal
            }
        }
    }
    if (!foundEmpty) {
        outMask = -1; // solved sentinel
        return false;
    }
    return true;
}

bool SudokuSolver::solve(SudokuBoard& outBoard, SolverStats& stats) {
    // Pre-checks
    if (!validateLoadedBoard()) return false;
    if (hasImmediateContradiction()) return false;

    m_stats = SolverStats();
    m_start = std::chrono::steady_clock::now();
    bool ok = solveRecursive();
    auto t1 = std::chrono::steady_clock::now();
    m_stats.timeMs = std::chrono::duration<double, std::milli>(t1 - m_start).count();
    stats = m_stats;
    if (ok) outBoard = m_board;
    return ok;
}

// recursive backtracking with MRV + masks
bool SudokuSolver::solveRecursive() {
    m_stats.recursiveCalls++;
    int r = -1, c = -1, mask;
    // if no empty cell remaining -> solved
    if (!selectCellMRV(r, c, mask)) return true;
    if (mask == 0) { m_stats.backtracks++; return false; } // dead-end

    int m = mask;
    while (m) {
        int digit = popLowestBit(m);
        int bit = 1 << (digit - 1);
        // assign
        m_board.grid()[r][c] = digit;
        rowMask[r] |= bit;
        colMask[c] |= bit;
        boxMask[boxIndex(r,c)] |= bit;
        m_stats.assignments++;

        if (solveRecursive()) return true;

        // undo
        m_board.grid()[r][c] = 0;
        rowMask[r] &= ~bit;
        colMask[c] &= ~bit;
        boxMask[boxIndex(r,c)] &= ~bit;
        m_stats.backtracks++;
    }
    return false;
}

// countSolutions using DFS with a limit
int SudokuSolver::countSolutions(int maxSolutions, SolverStats* outStats) {
    if (!validateLoadedBoard()) return 0;
    if (hasImmediateContradiction()) return 0;

    m_stats = SolverStats();
    m_start = std::chrono::steady_clock::now();
    m_foundSolutions = 0;

    std::function<void()> dfs = [&]() {
        if (m_foundSolutions >= maxSolutions) return;
        m_stats.recursiveCalls++;
        int r = -1, c = -1, mask;
        if (!selectCellMRV(r, c, mask)) {
            // solved -> count
            m_foundSolutions++;
            return;
        }
        if (mask == 0) { m_stats.backtracks++; return; }
        int m = mask;
        while (m && m_foundSolutions < maxSolutions) {
            int digit = popLowestBit(m);
            int bit = 1 << (digit - 1);
            m_board.grid()[r][c] = digit;
            rowMask[r] |= bit;
            colMask[c] |= bit;
            boxMask[boxIndex(r,c)] |= bit;
            m_stats.assignments++;
            dfs();
            // undo
            m_board.grid()[r][c] = 0;
            rowMask[r] &= ~bit;
            colMask[c] &= ~bit;
            boxMask[boxIndex(r,c)] &= ~bit;
            m_stats.backtracks++;
        }
    };

    dfs();
    auto t1 = std::chrono::steady_clock::now();
    m_stats.timeMs = std::chrono::duration<double, std::milli>(t1 - m_start).count();
    if (outStats) *outStats = m_stats;
    return m_foundSolutions;
}
