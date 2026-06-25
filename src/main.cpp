#include <iostream>
#include <iomanip>
#include <string>
#include "SudokuBoard.h"
#include "SudokuSolver.h"
#include "Utils.h"

using namespace std;

static void showMenu() {
    cout << "\nSudoku Solver - Menu\n";
    cout << "1) Enter puzzle manually (9 lines)\n";
    cout << "2) Enter puzzle manually (single 81-char line)\n";
    cout << "3) Load puzzle from file\n";
    cout << "4) Display current puzzle\n";
    cout << "5) Validate puzzle\n";
    cout << "6) Check immediate unsolvable (contradiction)\n";
    cout << "7) Solve puzzle\n";
    cout << "8) Check uniqueness (count up to 2 solutions)\n";
    cout << "9) Show last solve statistics\n";
    cout << "0) Exit\n";
    cout << "Choice: ";
}

// Read single-line board from stdin
static bool readSingleLine(SudokuBoard& b) {
    cout << "Enter a single line with 81 characters (digits 1-9, 0 or . for empty):\n";
    string line;
    if (!getline(cin, line)) return false;
    return b.loadFromString(line);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    SudokuBoard current;
    SudokuBoard solved;
    bool hasLoaded = false;
    bool lastSolved = false;
    SolverStats lastStats{};

    while (true) {
        showMenu();
        string choice;
        if (!getline(cin, choice)) break;
        if (choice.empty()) continue;
        int opt = -1;
        try { opt = stoi(choice); } catch (...) { cout << "Invalid option\n"; continue; }

        switch (opt) {
            case 0:
                cout << "Goodbye\n";
                return 0;

            case 1: {
                cout << "Enter 9 lines (press Enter after each line):\n";
                if (SudokuBoard::loadFrom9Lines(cin, current)) {
                    cout << "Puzzle loaded.\n"; hasLoaded = true; lastSolved = false;
                } else {
                    cout << "Failed to read 9 lines. Puzzle not loaded.\n";
                }
                break;
            }
            case 2: {
                if (readSingleLine(current)) {
                    cout << "Puzzle loaded.\n"; hasLoaded = true; lastSolved = false;
                } else {
                    cout << "Failed to read line.\n";
                }
                break;
            }
            case 3: {
                cout << "Enter filename: ";
                string fname;
                if (!getline(cin, fname)) break;
                if (SudokuBoard::loadFromFile(fname, current)) {
                    cout << "Puzzle loaded from file.\n"; hasLoaded = true; lastSolved = false;
                } else {
                    cout << "Failed to open/parse file: " << fname << "\n";
                }
                break;
            }
            case 4: {
                if (!hasLoaded) { cout << "No puzzle loaded.\n"; break; }
                cout << "Current puzzle:\n"; current.print(); break;
            }
            case 5: {
                if (!hasLoaded) { cout << "No puzzle loaded.\n"; break; }
                cout << (current.validate() ? "Valid puzzle (no duplicates, digits in range).\n" : "Invalid puzzle (duplicates or illegal digits detected).\n");
                break;
            }
            case 6: {
                if (!hasLoaded) { cout << "No puzzle loaded.\n"; break; }
                cout << (current.hasImmediateContradiction() ? "Immediate contradiction detected. Puzzle unsolvable as provided.\n" : "No immediate contradiction detected.\n");
                break;
            }
            case 7: {
                if (!hasLoaded) { cout << "No puzzle loaded.\n"; break; }
                SudokuSolver solver;
                solver.loadBoard(current);
                if (!solver.validateLoadedBoard()) { cout << "Puzzle invalid (duplicates or illegal digits). Aborting solve.\n"; break; }
                if (solver.hasImmediateContradiction()) { cout << "Immediate contradiction: puzzle unsolvable as-provided.\n"; break; }

                cout << "Solving...\n";
                SolverStats stats;
                SudokuBoard out;
                bool ok = solver.solve(out, stats);
                lastStats = stats;
                if (ok) {
                    cout << "Solved successfully:\n";
                    out.print();
                    solved = out; lastSolved = true;
                } else {
                    cout << "No solution found (unsolvable puzzle).\n";
                    lastSolved = false;
                }
                cout << fixed << setprecision(3);
                cout << "Time: " << stats.timeMs << " ms; recursive calls: " << stats.recursiveCalls
                     << "; assignments: " << stats.assignments << "; backtracks: " << stats.backtracks << "\n";
                break;
            }
            case 8: {
                if (!hasLoaded) { cout << "No puzzle loaded.\n"; break; }
                SudokuSolver solver;
                solver.loadBoard(current);
                SolverStats stats;
                int count = solver.countSolutions(2, &stats);
                if (count == 0) cout << "No solutions found.\n";
                else if (count == 1) cout << "Unique solution detected.\n";
                else cout << "Multiple solutions detected (>=2).\n";
                cout << "Time: " << stats.timeMs << " ms; recursive calls: " << stats.recursiveCalls << "\n";
                break;
            }
            case 9: {
                if (lastStats.timeMs <= 0.0) cout << "No solve statistics available.\n";
                else {
                    cout << fixed << setprecision(3);
                    cout << "Last solve time: " << lastStats.timeMs << " ms\n";
                    cout << "recursiveCalls: " << lastStats.recursiveCalls << "\n";
                    cout << "assignments: " << lastStats.assignments << "\n";
                    cout << "backtracks: " << lastStats.backtracks << "\n";
                }
                break;
            }
            default:
                cout << "Unknown menu option\n";
        }
    }

    return 0;
}
