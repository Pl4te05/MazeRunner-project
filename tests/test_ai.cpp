#include <chrono>
#include <optional>
#include <vector>

#include "aimovesource.h"
#include "game.h"
#include "loader.h"  // use the real name of your loader header
#include "test_framework.h"
#include "test_helpers.h"

using namespace mazerunner;
using testutil::makeLevel;
using testutil::pos;
using testutil::rowCells;

namespace {

std::vector<Position> joined(std::vector<Position> a, const std::vector<Position>& b) {
    a.insert(a.end(), b.begin(), b.end());
    return a;
}

}  // namespace

TEST(ai_walks_toward_the_only_treasure) {
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {}, {pos(1, 5)}, pos(1, 2)));
    CHECK(planAiMove(game) == Direction::Right);
}

TEST(ai_chooses_the_nearest_treasure) {
    Game game(makeLevel(rowCells(1, 1, 7), pos(1, 3), {}, {pos(1, 1), pos(1, 7)}, pos(1, 2)));
    CHECK(planAiMove(game) == Direction::Left);  // 2 steps away instead of 4
}

TEST(ai_heads_for_the_exit_once_all_treasures_are_collected) {
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {}, {}, pos(1, 5)));
    CHECK(planAiMove(game) == Direction::Right);
}

TEST(ai_routes_around_walls) {
    // A U-shaped path: the treasure is two cells away, but the walk is six steps.
    const std::vector<Position> open = {pos(1, 1), pos(2, 1), pos(3, 1), pos(3, 2),
                                        pos(3, 3), pos(2, 3), pos(1, 3)};
    Game game(makeLevel(open, pos(1, 1), {}, {pos(1, 3)}, pos(10, 10)));
    CHECK(planAiMove(game) == Direction::Down);
}

TEST(ai_takes_the_safe_route_when_one_exists) {
    // A ring corridor: both routes to the treasure at (3,5) are 6 steps long.
    // The enemy sits on the bottom route, so the AI must go the other way (Right).
    const std::vector<Position> ring =
        joined(joined(rowCells(1, 1, 5), rowCells(3, 1, 5)), {pos(2, 1), pos(2, 5)});
    Game game(makeLevel(ring, pos(1, 1), {pos(3, 3)}, {pos(3, 5)}, pos(10, 10)));
    CHECK(planAiMove(game) == Direction::Right);
}

TEST(ai_never_steps_onto_an_enemy_when_it_can_step_back) {
    // Corridor with the enemy blocking the way to the treasure.
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 3), {pos(1, 4)}, {pos(1, 5)}, pos(10, 10)));
    CHECK(planAiMove(game) == Direction::Left);
}

TEST(ai_has_no_move_once_the_game_is_over) {
    Game game(makeLevel(rowCells(1, 1, 3), pos(1, 1), {}, {pos(1, 2)}, pos(1, 3)));
    game.step(Direction::Right);
    game.step(Direction::Right);
    CHECK(game.status() == GameStatus::Won);
    CHECK(!planAiMove(game).has_value());
}

TEST(ai_move_source_gives_up_after_its_move_limit) {
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {}, {pos(1, 5)}, pos(1, 2)));
    AiMoveSource source(std::chrono::milliseconds(0), 2);
    CHECK(source.nextMove(game).has_value());
    CHECK(source.nextMove(game).has_value());
    CHECK(!source.nextMove(game).has_value());
}

TEST(ai_only_ever_makes_legal_moves_across_many_games) {
    // Enemies are random, so this checks an invariant rather than an outcome:
    // every move the AI picks must be accepted by Game.
    for (int run = 0; run < 20; ++run) {
        Game game(loadLevelFromFile("maze.txt"));
        for (int i = 0; i < 3000 && game.status() == GameStatus::Playing; ++i) {
            const std::optional<Direction> move = planAiMove(game);
            CHECK(move.has_value());
            if (!move) {
                break;
            }
            CHECK(game.step(*move).accepted);
        }
    }
}
