#ifndef LEVELDATA_H_
#define LEVELDATA_H_

#include <vector>
#include "maze.h"
#include "pos.h"

namespace mazerunner {

    constexpr int kPlayerCount = 1;
    constexpr int kTreasureCount = 5;
    constexpr int kEnemyCount = 3;
    constexpr int kExitCount = 1;

    struct LevelData{
        Maze maze;
        Position playerStart;
        std::vector<Position> enemyStarts;
        std::vector<Position> treasures;
        Position exit;

    };
}

#endif /* LEVELDATA_H_ */
