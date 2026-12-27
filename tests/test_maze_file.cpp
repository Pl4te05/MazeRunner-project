#include "loader.h"  // use the real name of your loader header
#include "test_framework.h"
#include "test_helpers.h"

using namespace mazerunner;
using testutil::pos;

TEST(shipped_maze_file_is_valid) {
    const LevelData level = loadLevelFromFile("maze.txt");
    CHECK(level.playerStart == pos(1, 1));
    CHECK(level.exit == pos(18, 18));
    CHECK(level.treasures.size() == 5);
    CHECK(level.enemyStarts.size() == 3);
}
