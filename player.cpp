#include "player.h"

namespace mazerunner{
    Player::Player(Position start, int lives):position_(start), start_(start), lives_(lives){}
Position Player::position() const {
    return position_;
}

Position Player::start() const {
    return start_;
}

int Player::lives() const {
    return lives_;
}

bool Player::isAlive() const {
    return lives_>0;
}
void Player::moveTo(Position target) {
    position_ = target;
}
void Player::loseLifeAndRespawn(){
    --lives_;
    position_ = start_;
}
}
