#include "aimovesource.h"
#include "maze.h"
#include "pos.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <queue>
#include <thread>
#include <vector>

namespace mazerunner {
namespace{

using Mask = std::array<std::array<bool,kMazeSize>,kMazeSize>;

Mask enemyCells(const Game& game){
    Mask cells{}; //all false
    for (const Position& enemy:game.enemyPositions()){
        cells[enemy.row][enemy.col] = true;
    }
    return cells;
}
Mask dangerousCells(const Game& game){
    Mask danger = enemyCells(game);
    for (const Position&enemy:game.enemyPositions()){
        for (Direction dir:kMoveDirections){
            const Position next = positionAhead(enemy, dir);
            if (game.maze().isWalkable(next)){
                danger[next.row][next.col] = true;
            }
        }
    }
    return danger;
}
//BFS
std::optional<Direction> firstStepToward(const Maze& maze, Position from,
                                         const std::vector<Position>& targets,
                                         const Mask& blocked) {
    Mask isTarget{};
    for (const Position& target:targets){
        isTarget[target.row][target.col] = true;
    }
    struct Node {
        Position pos;
        Direction firstStep;
    };

    Mask visited{};
    visited[from.row][from.col] = true;
    std::queue<Node> frontier;

    auto tryEnqueue = [&](Position next, Direction firstStep){
        if (!maze.isWalkable(next)||visited[next.row][next.col]||blocked[next.row][next.col]){
            return;
        }
        visited[next.row][next.col] = true;
        frontier.push({next, firstStep});
    };
    for (Direction dir:kMoveDirections){
        tryEnqueue(positionAhead(from, dir), dir);
    }
    while (!frontier.empty()){
        const Node current = frontier.front();
        frontier.pop();
        if (isTarget[current.pos.row][current.pos.col]){
            return current.firstStep;
        }
        for (Direction dir:kMoveDirections){
            tryEnqueue(positionAhead(current.pos, dir), current.firstStep);
        }
    }
    return std::nullopt;

    }
int manhattan(Position a, Position b){
    return std::abs(a.row-b.row)+std::abs(a.col-b.col);
}
int nearestEnemyDistance(Position pos, const std::vector<Position>& enemies){
    int best = 2*kMazeSize; //very far away
    for (const Position& enemy:enemies){
        best = std::min(best,manhattan(pos, enemy));
    }
    return best;
}
// if no other options it goes to walkable neighbor where the enemy is the furthest
std:: optional<Direction>safestWalkableStep(const Game& game){
    const std::vector<Position>enemies = game.enemyPositions();
    std::optional<Direction>best;
    int bestDistance = -1;
    for (Direction dir: kMoveDirections){
        const Position next = positionAhead( game.playerPosition(),dir);
        if(!game.maze().isWalkable(next)){
            continue;
        }
        const int distance = nearestEnemyDistance(next, enemies);
        if (distance>bestDistance){
            best = dir;
            bestDistance = distance;
        }

    }
    return best;
}
}

std::optional<Direction>planAiMove(const Game& game){
    if (game.status()!=GameStatus::Playing){
        return std::nullopt;
    }

    std::vector<Position> targets = game.treasures();
    if (targets.empty()){
        targets.push_back(game.exitPosition());
    }
    const Position from = game.playerPosition();
    if (const auto step = firstStepToward(game.maze(), from, targets, enemyCells(game))){
        return step;
    }
    if (const auto step = firstStepToward(game.maze(), from, targets, enemyCells(game))){
        return step;
    }
    return safestWalkableStep(game);
}

AiMoveSource::AiMoveSource(std::chrono::milliseconds delay, int maxMoves)
: delay_(delay), maxMoves_(maxMoves){}

std::optional<Direction>AiMoveSource::nextMove(const Game& game){
    if (movesMade_>=maxMoves_){
        return std::nullopt;
    }
    const std::optional<Direction>move = planAiMove(game);
    if (!move){
        return std::nullopt;
    }
    ++movesMade_;
    if (delay_.count()>0){
        std::this_thread::sleep_for(delay_);
    }
    return move;
}


}
