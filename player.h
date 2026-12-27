#ifndef PLAYER_H_
#define PLAYER_H_
#include "pos.h"
namespace mazerunner {
constexpr int kStartingLives = 3;
class Player{
public:
    explicit Player(Position start, int lives = kStartingLives);
    Position position() const;
    Position start() const;
    int lives() const;
    bool isAlive() const;
    void moveTo(Position target);
    void loseLifeAndRespawn();
private:
    Position position_;
    Position start_;
    int lives_;
};





}
#endif /*PLAYER_H_ */
