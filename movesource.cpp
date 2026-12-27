#include "movesource.h"
#include "input.h"

namespace mazerunner{
HumanMoveSource::HumanMoveSource(std::istream& in, std::ostream& out)
:in_(in),out_(out){}

std::optional<Direction> HumanMoveSource::nextMove(const Game& /*game */){
    const MoveInput input = promptForMove(in_, out_);
    if (input.kind==MoveInput::Kind::Move){
        return input.direction;
    }
    return std::nullopt;
}
}
