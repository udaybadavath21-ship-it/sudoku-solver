Interview questions & suggested answers
======================================

Q: How do you represent the board?
A: As a 9x9 `std::vector<std::vector<int>>`. Each cell holds 0 for empty or 1..9 for digits. This is simple, clear, and matches the problem domain.

Q: Why use bitmasks in the solver?
A: For fast validity checks. For each row/col/box we keep a 9-bit integer where bit (d-1) represents whether digit d is used. Checking if digit d is allowed becomes a single bit test (O(1)) instead of scanning up to 9 cells.

Q: What is MRV and why use it?
A: Minimum Remaining Values: choose the empty cell with the fewest valid candidate digits. It reduces branching by focusing on the most constrained choices first, often exposing conflicts earlier and pruning the search tree.

Q: What's the worst-case runtime?
A: Exponential in the number of empty cells; O(9^n) in the worst case. But practical heuristics make real puzzles tractable.

Q: Can this solver detect multiple solutions?
A: Yes. The `countSolutions(max)` routine performs DFS and counts solutions up to `max`, enabling unique/ambiguous detection.

Q: How do you validate a puzzle before solving?
A: Validate checks digits are in 0..9 and that no duplicate digits appear in any row, column, or 3x3 box. `hasImmediateContradiction()` checks whether any empty cell already has no candidates.

Q: How would you optimize further for production?
A: Possible improvements:
 - Maintain per-cell candidate sets and update them incrementally on assignment/undo (forward-checking).
 - Use least-constraining-value ordering among candidates.
 - Implement DLX (Dancing Links) for exact cover formulation for very hard puzzles.
 - Parallelize solving multiple puzzles or use iterative deepening and heuristics.

Q: How would you unit test this component?
A: Provide known puzzles with expected solvability and solutions, invalid puzzles, and puzzles with multiple solutions. The included `test_runner` demonstrates these checks.

Q: What metrics would you show in an interview?
A: Recursive calls (search nodes), assignments, backtracks, and execution time (ms). Show before/after numbers when applying heuristics (naive backtracking vs MRV + masks).

Q: Why is separation of SudokuBoard and SudokuSolver beneficial?
A: It keeps parsing/validation and solver logic separate, improving readability, testability, and reusability. Board concerns: I/O and validation. Solver concerns: search strategy and optimization.
