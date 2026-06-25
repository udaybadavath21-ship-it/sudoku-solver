#include <iostream>
#include <cassert>
#include <vector>
#include "../src/SudokuBoard.h"
#include "../src/SudokuSolver.h"

using namespace std;

void run_case(const string& name, const string& puzzle, bool expectSolveable, bool expectValid) {
    cout << "Test: " << name << " ... ";
    SudokuBoard b;
    bool parsed = b.loadFromString(puzzle);
    if (!parsed) {
        cout << "FAILED parse\n"; return;
    }
    bool valid = b.validate();
    if (valid != expectValid) {
        cout << "FAILED validate expected=" << expectValid << " got=" << valid << "\n";
        return;
    }
    SudokuSolver solver;
    solver.loadBoard(b);
    SudokuBoard out;
    SolverStats stats;
    bool ok = solver.solve(out, stats);
    if (ok != expectSolveable) {
        cout << "FAILED solve expected=" << expectSolveable << " got=" << ok << "\n";
        return;
    }
    cout << "OK (time " << stats.timeMs << " ms, calls " << stats.recursiveCalls << " bt " << stats.backtracks << ")\n";
}

int main() {
    // easy puzzle (should solve)
    string easy =
        "530070000"
        "600195000"
        "098000060"
        "800060003"
        "400803001"
        "700020006"
        "060000280"
        "000419005"
        "000080079";

    // invalid puzzle (duplicate in first row)
    string invalid =
        "113456789"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000";

    // immediate unsolvable: a cell has no candidates due to conflict placement
    string unsolvable =
        "120000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000";

    // multiple-solution (very under-constrained)
    string multiple =
        "100000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000002";

    run_case("Easy", easy, true, true);
    run_case("Invalid", invalid, false, false);
    run_case("Unsolvable", unsolvable, false, true);

    SudokuBoard b;
    if (!b.loadFromString(multiple)) { cout << "Multiple parse fail\n"; return 1; }
    SudokuSolver solver;
    solver.loadBoard(b);
    SolverStats stats;
    int cnt = solver.countSolutions(3, &stats);
    cout << "Multiple solutions test: found " << cnt << " solution(s) (time " << stats.timeMs << " ms)\n";

    cout << "All tests finished.\n";
    return 0;
}
