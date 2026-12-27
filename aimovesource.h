#ifndef AIMOVESOURCE_H_
#define AIMOVESOURCE_H_

#include <chrono>
#include <optional>
#include "game.h"
#include "movesource.h"
#include "pos.h"

namespace mazerunner{
constexpr int kDefaultMaxAiMoves = 5000;
std::optional<Direction>planAiMove(const Game& game);

class AiMoveSource: public MoveSource{
    public:
        explicit AiMoveSource(std::chrono::milliseconds delay = std::chrono::milliseconds(0),
            int maxMoves = kDefaultMaxAiMoves);
        std::optional<Direction>nextMove(const Game& game)override;

    private:
        std::chrono::milliseconds delay_;
        int maxMoves_;
        int movesMade_ = 0;



};
}

#endif /*AIMOVESOURCE_H_ */
