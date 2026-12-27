#include "maze.h"
#include "test_framework.h"
#include "test_helpers.h"

using namespace mazerunner;
using testutil::makeArenaMaze;
using testutil::pos;

TEST(maze_reports_dimensions) {
    const Maze maze = makeArenaMaze();
    CHECK(maze.rows() == kMazeSize);
    CHECK(maze.cols() == kMazeSize);
}

TEST(maze_in_bounds_check) {
    const Maze maze = makeArenaMaze();
    CHECK(maze.isInBounds(pos(0, 0)));
    CHECK(maze.isInBounds(pos(19, 19)));
    CHECK(!maze.isInBounds(pos(-1, 0)));
    CHECK(!maze.isInBounds(pos(0, -1)));
    CHECK(!maze.isInBounds(pos(20, 0)));
    CHECK(!maze.isInBounds(pos(0, 20)));
}

TEST(maze_cell_lookup) {
    const Maze maze = makeArenaMaze();
    CHECK(maze.cellAt(pos(1, 1)) == Cell::Unfilled);
    CHECK(maze.cellAt(pos(18, 18)) == Cell::Unfilled);
    CHECK(maze.cellAt(pos(0, 0)) == Cell::Filled);
    CHECK(maze.cellAt(pos(19, 19)) == Cell::Filled);
}

TEST(maze_walkability_inside_and_on_border) {
    const Maze maze = makeArenaMaze();
    CHECK(maze.isWalkable(pos(1, 1)));
    CHECK(maze.isWalkable(pos(10, 10)));
    CHECK(maze.isWalkable(pos(18, 18)));
    CHECK(!maze.isWalkable(pos(0, 10)));
    CHECK(!maze.isWalkable(pos(10, 0)));
    CHECK(!maze.isWalkable(pos(19, 5)));
    CHECK(!maze.isWalkable(pos(5, 19)));
}

TEST(maze_out_of_bounds_is_a_wall_and_never_crashes) {
    const Maze maze = makeArenaMaze();
    CHECK(maze.cellAt(pos(-1, 5)) == Cell::Filled);
    CHECK(maze.cellAt(pos(5, 20)) == Cell::Filled);
    CHECK(!maze.isWalkable(pos(-1, 5)));
    CHECK(!maze.isWalkable(pos(20, 5)));
    CHECK(!maze.isWalkable(pos(5, -1)));
    CHECK(!maze.isWalkable(pos(5, 20)));
    CHECK(!maze.isWalkable(pos(1000, 1000)));
    CHECK(!maze.isWalkable(pos(-1000, -1000)));
}
