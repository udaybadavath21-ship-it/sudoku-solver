#include "SudokuBoard.h"
#include "Utils.h"
#include <iostream>
#include <cctype>
#include <array>

static constexpr int N = 9;
static constexpr int FULL_MASK = 0x1FF; // bits 0..8 -> digits 1..9

// Create empty 9x9 grid
SudokuBoard::SudokuBoard() : m_grid(emptyGrid()) {}

SudokuBoard::Grid SudokuBoard::emptyGrid() {
    return Grid(N, std::vector<int>(N, 0));
}

// Helper: extract first 81 characters that are either digits, '0', or '.'
static bool extract81(const std::string& src, std::string& out) {
    out.clear();
    out.reserve(81);
    for (char ch : src) {
        if (ch >= '1' && ch <= '9') out.push_back(ch);
        else if (ch == '0' || ch == '.') out.push_back('0');
        // ignore others
        if ((int)out.size() == 81) break;
    }
    return (int)out.size() == 81;
}

bool SudokuBoard::loadFromString(const std::string& s) {
    std::string extracted;
    if (!extract81(s, extracted)) return false;
    m_grid = emptyGrid();
    for (int i = 0; i < 81; ++i) {
        char ch = extracted[i];
        m_grid[i/9][i%9] = (ch == '0' ? 0 : (ch - '0'));
    }
    return true;
}

bool SudokuBoard::loadFromFile(const std::string& path, SudokuBoard& out) {
    std::string content;
    if (!readFileToString(path, content)) return false;
    return out.loadFromString(content);
}

bool SudokuBoard::loadFrom9Lines(std::istream& in, SudokuBoard& out) {
    std::string combined;
    combined.reserve(200);
    for (int r = 0; r < 9; ++r) {
        std::string line;
        if (!std::getline(in, line)) return false;
        combined += line;
    }
    return out.loadFromString(combined);
}

void SudokuBoard::print(std::ostream& os) const {
    for (int r = 0; r < N; ++r) {
        if (r % 3 == 0 && r != 0) os << "------+-------+------\n";
        for (int c = 0; c < N; ++c) {
            if (c % 3 == 0 && c != 0) os << "| ";
            int v = m_grid[r][c];
            if (v == 0) os << ". ";
            else os << v << ' ';
        }
        os << '\n';
    }
}

bool SudokuBoard::validate() const {
    std::array<int, N> rowMask{}, colMask{}, boxMask{};
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            int v = m_grid[r][c];
            if (v < 0 || v > 9) return false;
            if (v == 0) continue;
            int bit = 1 << (v - 1);
            int b = (r / 3) * 3 + (c / 3);
            if ((rowMask[r] & bit) || (colMask[c] & bit) || (boxMask[b] & bit)) {
                return false; // duplicate
            }
            rowMask[r] |= bit;
            colMask[c] |= bit;
            boxMask[b] |= bit;
        }
    }
    return true;
}

bool SudokuBoard::isSolved() const {
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            if (m_grid[r][c] == 0) return false;
    return true;
}

int SudokuBoard::candidateMask(int row, int col) const {
    if (m_grid[row][col] != 0) return 0;
    int used = 0;
    // row
    for (int c = 0; c < N; ++c) {
        int v = m_grid[row][c];
        if (v) used |= 1 << (v - 1);
    }
    // col
    for (int r = 0; r < N; ++r) {
        int v = m_grid[r][col];
        if (v) used |= 1 << (v - 1);
    }
    // box
    int br = (row / 3) * 3, bc = (col / 3) * 3;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c) {
            int v = m_grid[br + r][bc + c];
            if (v) used |= 1 << (v - 1);
        }
    return (~used) & FULL_MASK;
}

bool SudokuBoard::hasImmediateContradiction() const {
    if (!validate()) return true;
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            if (m_grid[r][c] == 0) {
                if (candidateMask(r, c) == 0) return true;
            }
    return false;
}
