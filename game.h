#ifndef GAME_H_
#define GAME_H_

#include <memory>
#include <vector>
#include "enemy.h"
#include "basicEnemy.h"
#include "player.h"
#include "leveldata.h"
#include "maze.h"
#include "pos.h"

namespace mazerunner{
constexpr int kTreasureScore = 10;
enum class GameStatus {Playing, Won, Lost};

struct StepResult{
    bool accepted = false;
    bool treasureCollected = false;
    int livesLost  = 0;
};

class Game {//knows nothing about display

    private:
        bool playerCollidesWithEnemy()const;
        void resolveCollision(StepResult& result);
        void collectTreasureIfPresent(StepResult& result);
        void updateWinStatus();
        void moveEnemies(StepResult& result);
        Maze maze_;
        Player player_;
        std::vector<std::unique_ptr<Enemy>>enemies_;
        std::vector<Position>treasures_;
        Position exit_;
        int totalTreasures_;
        int score_ = 0;
        int turns_ = 0;
        GameStatus status_ = GameStatus::Playing;

    public:
        explicit Game(const LevelData& level);
        StepResult step(Direction direction); //runs 1 full turn for the given player move
        const Maze& maze()const;
        Position playerPosition()const;
        int lives()const;
        std::vector<Position>enemyPositions()const;
        const std::vector<Position>& treasures()const;
        Position exitPosition() const;
        int score()const;
        int turns()const;
        int treasuresRemaining()const;
        int treasuresCollected()const;
        GameStatus status()const;



};

}

#endif /* GAME_H_ */
