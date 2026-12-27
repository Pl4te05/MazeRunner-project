#ifndef BASICENEMY_H_
#define BASICENEMY_H_
#include "enemy.h"
#include <random>

namespace mazerunner {
class BasicEnemy:public Enemy{
    public:
        explicit BasicEnemy(Position start);
        BasicEnemy(Position start, unsigned int seed); //fixed seed to test
        Direction chooseDirection(const Maze& maze, Position playerPosition) override;
    private:
        std::mt19937 rng_; //

    };
}


#endif /*BASICENEMY_H_ */
