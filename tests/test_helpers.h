#ifndef TEST_HELPERS_H_
#define TEST_HELPERS_H_

#include <string>
#include <vector>

#include "leveldata.h"
#include "maze.h"
#include "pos.h"

namespace testutil {

inline mazerunner::Position pos(int row, int col) { return {row, col}; }

// A maze where ONLY the listed cells are open; everything else is wall.
inline mazerunner::Maze makeMaze(const std::vector<mazerunner::Position>& openCells) {
    mazerunner::Maze::Grid grid{};
    for (const mazerunner::Position& cell : openCells) {
        grid[cell.row][cell.col] = mazerunner::Cell::Unfilled;
    }
    return mazerunner::Maze(grid);
}

// Cells (row, firstCol) .. (row, lastCol), inclusive.
inline std::vector<mazerunner::Position> rowCells(int row, int firstCol, int lastCol) {
    std::vector<mazerunner::Position> cells;
    for (int col = firstCol; col <= lastCol; ++col) {
        cells.push_back({row, col});
    }
    return cells;
}

// Walls around the border, open floor everywhere inside.
inline mazerunner::Maze makeArenaMaze() {
    mazerunner::Maze::Grid grid{};
    for (int r = 1; r < mazerunner::kMazeSize - 1; ++r) {
        for (int c = 1; c < mazerunner::kMazeSize - 1; ++c) {
            grid[r][c] = mazerunner::Cell::Unfilled;
        }
    }
    return mazerunner::Maze(grid);
}

// Builds a level by hand, bypassing the loader.
inline mazerunner::LevelData makeLevel(const std::vector<mazerunner::Position>& openCells,
                                       mazerunner::Position player,
                                       const std::vector<mazerunner::Position>& enemies,
                                       const std::vector<mazerunner::Position>& treasures,
                                       mazerunner::Position exitPos) {
    return mazerunner::LevelData{makeMaze(openCells), player, enemies, treasures, exitPos};
}

// ---- Maze text for loader tests -------------------------------------------

using Lines = std::vector<std::string>;

// A valid 20x20 maze: wall border, open inside, with
// P(1,1)  X(18,18)  T(1,18) T(5,12) T(9,9) T(14,6) T(18,1)  E(3,3) E(10,15) E(16,10)
inline Lines validMazeLines() {
    const int n = mazerunner::kMazeSize;
    Lines lines(n, std::string(n, '.'));
    for (int i = 0; i < n; ++i) {
        lines[0][i] = '#';
        lines[n - 1][i] = '#';
        lines[i][0] = '#';
        lines[i][n - 1] = '#';
    }
    lines[1][1] = 'P';
    lines[18][18] = 'X';
    lines[1][18] = 'T';
    lines[5][12] = 'T';
    lines[9][9] = 'T';
    lines[14][6] = 'T';
    lines[18][1] = 'T';
    lines[3][3] = 'E';
    lines[10][15] = 'E';
    lines[16][10] = 'E';
    return lines;
}

inline std::string toText(const Lines& lines) {
    std::string text;
    for (const std::string& line : lines) {
        text += line;
        text += '\n';
    }
    return text;
}

inline std::string validMazeText() { return toText(validMazeLines()); }

}  // namespace testutil

#endif /* TEST_HELPERS_H_ */
