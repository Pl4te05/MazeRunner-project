#include "basicEnemy.h"
#include "pos.h"
#include "enemy.h"
#include <array>
#include <cstddef>
#include <random>
#include <vector>

namespace mazerunner {
    Enemy::Enemy(Position start): position_(start) {}
    Position Enemy::position()const{
        return position_;
    }

    void Enemy::moveTo(Position target){
        position_ = target;
    }

    BasicEnemy::BasicEnemy(Position start):Enemy(start), rng_(std::random_device{}()){}
    BasicEnemy::BasicEnemy(Position start, unsigned int seed):Enemy(start), rng_(seed){}
    Direction BasicEnemy::chooseDirection(const Maze &maze, Position /*playerPosition*/){
        static const std::array<Direction, 4> kDirections = {
            Direction::Up, Direction::Down, Direction::Left, Direction::Right};

        std::vector<Direction> validMoves;
        for (Direction dir:kDirections){
            if(maze.isWalkable(positionAhead(position(), dir))){
                validMoves.push_back(dir);
            }
        }

        if (validMoves.empty()){
            return Direction::None;
        }

        std::uniform_int_distribution<std::size_t> pick(0, validMoves.size()-1);
        return validMoves[pick(rng_)];
        }

    }
