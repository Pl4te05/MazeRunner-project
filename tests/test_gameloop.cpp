#include <cstddef>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "game.h"
#include "gameloop.h"
#include "movesource.h"
#include "test_framework.h"
#include "test_helpers.h"
#include "textview.h"

using namespace mazerunner;
using testutil::makeLevel;
using testutil::pos;
using testutil::rowCells;

namespace {

// Plays back a fixed list of moves, then stops (like a player who quits).
class ScriptedMoveSource : public MoveSource {
public:
    explicit ScriptedMoveSource(std::vector<Direction> moves) : moves_(std::move(moves)) {}

    std::optional<Direction> nextMove(const Game& /*game*/) override {
        if (next_ >= moves_.size()) {
            return std::nullopt;
        }
        return moves_[next_++];
    }

    std::size_t consumed() const { return next_; }

private:
    std::vector<Direction> moves_;
    std::size_t next_ = 0;
};

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

// Corridor (1,1)-(1,3): player (1,1), treasure (1,2), exit (1,3).
Game makeWinnableGame() {
    return Game(makeLevel(rowCells(1, 1, 3), pos(1, 1), {}, {pos(1, 2)}, pos(1, 3)));
}

}  // namespace

TEST(loop_plays_a_scripted_game_to_a_win) {
    Game game = makeWinnableGame();
    ScriptedMoveSource moves({Direction::Right, Direction::Right});
    std::ostringstream out;
    runGame(game, moves, TextView(out));

    CHECK(game.status() == GameStatus::Won);
    CHECK(game.turns() == 2);
    CHECK(game.score() == 10);
    CHECK(contains(out.str(), "Turn: 2"));
}

TEST(loop_stops_when_the_move_source_runs_out) {
    Game game = makeWinnableGame();
    ScriptedMoveSource moves({});
    std::ostringstream out;
    runGame(game, moves, TextView(out));

    CHECK(game.status() == GameStatus::Playing);
    CHECK(game.turns() == 0);
    CHECK(contains(out.str(), "Turn: 0"));  // the starting position was still shown
}

TEST(loop_does_not_count_rejected_moves) {
    Game game = makeWinnableGame();
    ScriptedMoveSource moves({Direction::Up, Direction::Right, Direction::Right});  // Up is a wall
    std::ostringstream out;
    runGame(game, moves, TextView(out));

    CHECK(game.status() == GameStatus::Won);
    CHECK(game.turns() == 2);
    CHECK(contains(out.str(), "can't move there"));
    CHECK(moves.consumed() == 3);
}

TEST(loop_stops_asking_once_the_game_is_won) {
    Game game = makeWinnableGame();
    ScriptedMoveSource moves(
        {Direction::Right, Direction::Right, Direction::Right, Direction::Right});
    std::ostringstream out;
    runGame(game, moves, TextView(out));

    CHECK(game.status() == GameStatus::Won);
    CHECK(moves.consumed() == 2);
}

TEST(loop_ends_when_all_lives_are_lost) {
    // Two-cell corridor with a forced enemy, as in the Game tests (assumes 3 lives).
    Game game(makeLevel(rowCells(1, 1, 2), pos(1, 1), {pos(1, 2)}, {}, pos(10, 10)));
    ScriptedMoveSource moves({Direction::Right, Direction::Right, Direction::Right});
    std::ostringstream out;
    runGame(game, moves, TextView(out));

    CHECK(game.status() == GameStatus::Lost);
    CHECK(game.turns() == 2);
    CHECK(moves.consumed() == 2);
}

TEST(human_move_source_translates_keys_and_stops_on_quit) {
    Game game = makeWinnableGame();
    std::istringstream in("x\nD\nq\n");
    std::ostringstream out;
    HumanMoveSource human(in, out);

    CHECK(human.nextMove(game) == Direction::Right);  // "x" was skipped, "D" accepted
    CHECK(!human.nextMove(game).has_value());         // "q"
    CHECK(!human.nextMove(game).has_value());         // end of input
}

TEST(loop_works_end_to_end_with_typed_input) {
    Game game = makeWinnableGame();
    std::istringstream in("d\nd\n");
    std::ostringstream out;
    HumanMoveSource human(in, out);
    runGame(game, human, TextView(out));

    CHECK(game.status() == GameStatus::Won);
    CHECK(contains(out.str(), "Move (W/A/S/D"));
}
