#ifndef MOVESOURCE_H_
#define MOVESOURCE_H_

#include <istream>
#include <optional>
#include <ostream>

#include "game.h"
#include "pos.h"

namespace mazerunner{
class MoveSource{
public:
    MoveSource() = default;
    virtual ~MoveSource()= default;
    MoveSource(const MoveSource&) = delete;
    MoveSource& operator=(const MoveSource&) = delete;
    virtual std::optional<Direction>nextMove(const Game& game)=0;

};

class HumanMoveSource:public MoveSource{
    public:
        HumanMoveSource(std::istream& in, std::ostream& out);
        std::optional<Direction>nextMove(const Game& game)override;
    private:
        std::istream& in_;
        std::ostream& out_;
};
}


#endif /*MOVESOURCE_H_ */
