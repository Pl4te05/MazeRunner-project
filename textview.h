#ifndef TEXTVIEW_H_
#define TEXTVIEW_H_

#include <ostream>
#include "game.h"
#include "mode.h"

namespace mazerunner {
class TextView{
    private:
        std::ostream& out_;
    public:
        explicit TextView(std::ostream& out);
        void showGame(const Game& game) const;
        void showFeedback(const StepResult& result) const;
        void showSummary(const Game& game, Mode mode) const;

    };
}
#endif /*TEXTVIEW_H_ */
