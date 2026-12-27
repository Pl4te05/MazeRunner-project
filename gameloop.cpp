#include "gameloop.h"
#include "game.h"
#include <optional>

namespace mazerunner{
void runGame(Game& game, MoveSource& moves, const TextView& view){
    view.showGame(game);
    while(game.status()==GameStatus::Playing){
        const std::optional<Direction> move = moves.nextMove(game);
        if(!move){
            break;
        }
        const StepResult result = game.step(*move);
        view.showFeedback(result);
        if (result.accepted){
            view.showGame(game);
        }
    }
}

}
