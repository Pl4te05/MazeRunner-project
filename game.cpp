#include "game.h"
#include "basicEnemy.h"
#include "leveldata.h"
#include "maze.h"
#include "pos.h"

#include <algorithm>
namespace mazerunner{
Game::Game(const LevelData& level):
maze_(level.maze),
player_(level.playerStart),
treasures_(level.treasures),
exit_(level.exit),
totalTreasures_(static_cast<int>(level.treasures.size())){
    for(const Position& start: level.enemyStarts){
        enemies_.push_back(std::make_unique<BasicEnemy>(start));
    }
}

StepResult Game:: step(Direction direction){
    StepResult result;
    if (status_!=GameStatus::Playing ||direction ==Direction::None){
        return result;
    }
    const Position target = positionAhead(player_.position(), direction);
    if (!maze_.isWalkable(target)){
        return result;
    }
    result.accepted = true;
    ++turns_;
    player_.moveTo(target);
    resolveCollision(result);
    if (status_==GameStatus::Lost){
        return result;
    }
    collectTreasureIfPresent(result);
    updateWinStatus();
    if(status_==GameStatus::Won){
        return result;
    }
    moveEnemies(result);
    return result;
}

bool Game::playerCollidesWithEnemy() const{
    for (const auto& enemy:enemies_){
        if (enemy->position()==player_.position()){
            return true;
        }
    }
    return false;
}

void Game::resolveCollision(StepResult &result){
    if(!playerCollidesWithEnemy()){
        return;
    }
    player_.loseLifeAndRespawn();
    ++result.livesLost;
    if(!player_.isAlive()){
        status_ = GameStatus::Lost;
    }
}

void Game::collectTreasureIfPresent(StepResult &result){
    const auto found =
        std::find(treasures_.begin(),treasures_.end(),player_.position());
    if (found==treasures_.end()){
        return;
    }
    treasures_.erase(found);
    score_+=kTreasureScore;
    result.treasureCollected = true;
}

void Game::updateWinStatus(){
    if(treasures_.empty()&&player_.position()==exit_){
        status_ = GameStatus::Won;
    }
}
void Game::moveEnemies(StepResult &result){
    for (auto& enemy:enemies_){
        const Direction direction =
            enemy->chooseDirection(maze_, player_.position());
        const Position target = positionAhead(enemy->position(), direction);
        if (maze_.isWalkable(target)){
            enemy->moveTo(target);
        }
        resolveCollision(result);
        if (status_==GameStatus::Lost){
            return;
        }
    }
}
const Maze& Game::maze() const {
    return maze_;
}

Position Game::playerPosition() const{
    return player_.position();
}

int Game::lives() const{
    return player_.lives();
}

std::vector<Position>Game::enemyPositions() const{
    std::vector<Position>positions;
    positions.reserve(enemies_.size());
    for(const auto& enemy:enemies_){
        positions.push_back(enemy->position());

    }
    return positions;
}

const std::vector<Position>& Game::treasures()const{
    return treasures_;
}
Position Game::exitPosition()const{
    return exit_;
}

int Game::score()const{
    return score_;
}

int Game::turns()const{
    return turns_;
}

int Game::treasuresRemaining() const{
    return static_cast<int>(treasures_.size());
}

int Game::treasuresCollected() const{
    return totalTreasures_-treasuresRemaining();
}

GameStatus Game::status()const{
    return status_;
}
}
