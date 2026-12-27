#ifndef ENEMY_H_
#define ENEMY_H_
#include <random>
#include "maze.h"
#include "pos.h"

namespace mazerunner {
class Enemy{
public:
explicit Enemy(Position start);
virtual ~Enemy() = default;

Enemy(const Enemy&) = delete;
Enemy& operator =(const Enemy&) = delete;
Position position() const;
void moveTo(Position target);
virtual Direction chooseDirection(const Maze& maze, Position playerPosition) = 0;

private:
    Position position_;

};

}
#endif /* ENEMY_H_ */
