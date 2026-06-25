Complexity analysis
===================

Time complexity
- Worst-case: exponential O(9^n) where n is number of empty cells. Backtracking explores combinations of digits when constraints don't prune possibilities.
- Practical performance:
  - MRV heuristic reduces effective branching factor by selecting most constrained cells.
  - Bitmask checks replace O(9) scans with O(1) operations (lower constant factor).
  - Typical Sudoku puzzles (with sufficient constraints) are solved in milliseconds.

Space complexity
- Board storage: O(1) (fixed 9x9).
- Recursion depth: O(n) where n is number of empty cells (maximum 81).
- Masks and stats are constant space.

Optimizations and trade-offs
- Using per-cell maintained candidate sets and forward-checking can reduce repeated recomputation of candidate masks but require more bookkeeping (incremental updates and undo stacks).
- Dancing Links (DLX) / Algorithm X is an alternative representing Sudoku as exact cover; DLX often performs very well on hardest puzzles but is more complex to implement and explain.
