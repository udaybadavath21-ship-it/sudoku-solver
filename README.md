# Sudoku Solver (C++)

This is a production-quality, object-oriented Sudoku Solver in C++17.

Features
- SudokuBoard and SudokuSolver classes with clean separation of concerns.
- Recursive backtracking solver using MRV heuristic and bitmasks for O(1) validity checks.
- Puzzle validation and immediate unsolvability detection.
- Menu-driven CLI supporting keyboard input and file input.
- Execution time measurement and statistics: recursive calls, backtracks, assignments.
- Unit-style tests (self-contained test runner).
- Documentation: flowchart, complexity analysis, interview Q&A.

Build
```
mkdir build
cd build
cmake ..
make
```

Run
- Menu-driven application: `./sudoku`
- Unit tests: `./test_runner`

Input formats
- Single-line 81 characters (digits 1-9, use 0 or . for empty).
- Nine lines, one for each row, with digits and optional spaces/separators.
- File input: file that contains at least 81 digits/0/. anywhere; the first 81 are used.

Files of interest
- `src/SudokuBoard.*` — parsing, validation, utility methods.
- `src/SudokuSolver.*` — solver implementation and stats.
- `src/main.cpp` — CLI.
- `tests/test_runner.cpp` — simple tests and examples.
- `docs/flowchart.md`, `docs/complexity.md`, `docs/interview_qa.md` — documentation to help you explain the project.
