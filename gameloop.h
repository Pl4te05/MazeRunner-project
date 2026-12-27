#ifndef GAMELOOP_H_
#define GAMELOOP_H_

#include "game.h"
#include "movesource.h"
#include "textview.h"

namespace mazerunner {
void runGame(Game& game, MoveSource& moves, const TextView& view);
}
#endif /*GAMELOOP_H_ */
