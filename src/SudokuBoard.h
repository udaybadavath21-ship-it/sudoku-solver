#pragma once
#include <vector>
#include <string>
#include <optional>

using Grid = std::vector<std::vector<int>>;

/*
  SudokuBoard: simple representation + parsing + validation helpers.

  Representation:
    - 9x9 Grid, integers 0..9
    - 0 indicates empty cell
*/
class SudokuBoard {
public:
    // Create an empty board (all zeros)
    SudokuBoard();

    // Load board from an 81-char string (digits 1-9, use 0 or '.' for empty).
    // Returns true if parse successful; otherwise false.
    bool loadFromString(const std::string& s);

    // Load board from a file by extracting the first 81 digits/dots/zeros.
    // Returns true if successful.
    static bool loadFromFile(const std::string& path, SudokuBoard& out);

    // Read board from 9 input lines (each may contain spaces or separators).
    // Returns true on success.
    static bool loadFrom9Lines(std::istream& in, SudokuBoard& out);

    // Pretty print to output stream with 3x3 separators.
    void print(std::ostream& os = std::cout) const;

    // Access underlying grid (const and non-const).
    const Grid& grid() const { return m_grid; }
    Grid& grid() { return m_grid; }

    // Validate board:
    //  - all values in 0..9
    //  - no duplicates in any row/col/3x3 box
    bool validate() const;

    // Returns true if board is completely filled (no zeros).
    bool isSolved() const;

    // Compute candidate bitmask for a cell (row, col).
    // bit 0 -> digit 1, bit 8 -> digit 9. Returns 0 for non-empty cell.
    int candidateMask(int row, int col) const;

    // Detect immediate contradiction:
    //  - invalid because of duplicates, or
    //  - exists an empty cell whose candidateMask == 0
    bool hasImmediateContradiction() const;

    // Create an empty board grid utility
    static Grid emptyGrid();

private:
    Grid m_grid; // 9x9
};
