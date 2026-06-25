cmake_minimum_required(VERSION 3.8)
project(sudoku_solver VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sudoku
    src/main.cpp
    src/SudokuBoard.cpp
    src/SudokuSolver.cpp
)

target_include_directories(sudoku PRIVATE src)

add_executable(test_runner
    tests/test_runner.cpp
    src/SudokuBoard.cpp
    src/SudokuSolver.cpp
)

target_include_directories(test_runner PRIVATE src)
