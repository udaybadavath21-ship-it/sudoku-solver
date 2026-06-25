Sudoku Solver Flowchart and Explanation
======================================

This document outlines the high-level flow of the solver and key algorithmic steps.

Flow (high-level)
1. Input -> parse into SudokuBoard
2. Validate board (range check and duplicate detection)
3. Check immediate contradictions (empty cell with zero candidates)
4. Initialize solver masks (rows/cols/boxes)
5. Recursive backtracking:
   - Select next empty cell by MRV (minimum remaining values)
   - Compute candidate mask (bits of allowed digits)
   - If mask==0 -> backtrack
   - For each candidate digit:
       * Assign digit, update masks
       * Recurse
       * If success, propagate success
       * Else undo assignment, continue
6. If solved -> output solution, else report unsolvable

ASCII flowchart
```
Start
  |
  v
[Parse Input -> SudokuBoard]
  |
  v
[Validate board?]--No-->[Report invalid, stop]
  |
 Yes
  v
[Immediate contradiction?]--Yes-->[Report unsolvable, stop]
  |
 No
  v
[Initialize masks and stats]
  |
  v
[Recursive solve]
  |
  +-->[Select empty cell (MRV)]--No-->[Solved! return]
  |         |
  |         v
  |   [Compute candidates mask]
  |         |
  |    mask==0?--Yes-->[Backtrack]
  |         |
  |         No
  |         v
  |    [For each candidate: assign, recurse, undo if fail]
  |
  v
[End]
```

Why MRV helps
- Choosing the cell with the fewest legal values first reduces branching factor and exposes contradictions early, so many branches are pruned without deep recursion.

Why bitmasks
- Bitmasks represent used digits for each row/col/box; checking if a digit is allowed is a constant-time bit operation rather than scanning 9 cells repeatedly.
