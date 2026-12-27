#include "game.h"
#include "test_framework.h"
#include "test_helpers.h"

using namespace mazerunner;
using testutil::makeLevel;
using testutil::pos;
using testutil::rowCells;

// Game creates its own randomly seeded enemies, so the enemy scenarios below use
// corridors where every enemy move is forced, which keeps the tests deterministic.
// The exit is placed at (10,10), off the corridor, so nobody wins by accident.

TEST(game_starts_in_the_initial_state) {
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {}, {pos(1, 3), pos(1, 4)}, pos(1, 5)));
    CHECK(game.status() == GameStatus::Playing);
    CHECK(game.score() == 0);
    CHECK(game.turns() == 0);
    CHECK(game.lives() == kStartingLives);
    CHECK(game.treasuresRemaining() == 2);
    CHECK(game.treasuresCollected() == 0);
    CHECK(game.playerPosition() == pos(1, 1));
}

TEST(game_rejects_a_wall_move_without_using_a_turn) {
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {}, {}, pos(1, 5)));
    const StepResult result = game.step(Direction::Up);  // (0,1) is a wall
    CHECK(!result.accepted);
    CHECK(game.turns() == 0);
    CHECK(game.playerPosition() == pos(1, 1));
    CHECK(game.lives() == kStartingLives);
}

TEST(game_rejects_direction_none) {
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {}, {}, pos(1, 5)));
    CHECK(!game.step(Direction::None).accepted);
    CHECK(game.turns() == 0);
}

TEST(game_accepts_a_valid_move) {
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {}, {}, pos(1, 5)));
    const StepResult result = game.step(Direction::Right);
    CHECK(result.accepted);
    CHECK(game.playerPosition() == pos(1, 2));
    CHECK(game.turns() == 1);
}

TEST(game_scores_ten_points_per_treasure_and_wins_at_the_exit) {
    Game game(makeLevel(rowCells(1, 1, 4), pos(1, 1), {}, {pos(1, 2), pos(1, 3)}, pos(1, 4)));

    StepResult result = game.step(Direction::Right);
    CHECK(result.treasureCollected);
    CHECK(game.score() == 10);
    CHECK(game.treasuresRemaining() == 1);
    CHECK(game.treasuresCollected() == 1);

    result = game.step(Direction::Right);
    CHECK(result.treasureCollected);
    CHECK(game.score() == 20);
    CHECK(game.treasuresRemaining() == 0);
    CHECK(game.status() == GameStatus::Playing);  // all treasures, but not on the exit yet

    game.step(Direction::Right);
    CHECK(game.status() == GameStatus::Won);
    CHECK(game.turns() == 3);
}

TEST(game_exit_before_all_treasures_does_not_end_the_game) {
    // Player (1,1), exit (1,2), treasure (1,3)
    Game game(makeLevel(rowCells(1, 1, 3), pos(1, 1), {}, {pos(1, 3)}, pos(1, 2)));

    game.step(Direction::Right);  // onto the exit, treasure still left
    CHECK(game.status() == GameStatus::Playing);

    game.step(Direction::Right);  // collect the treasure
    CHECK(game.score() == 10);
    CHECK(game.status() == GameStatus::Playing);

    game.step(Direction::Left);  // back onto the exit with everything collected
    CHECK(game.status() == GameStatus::Won);
}

TEST(game_ignores_moves_after_the_game_is_over) {
    Game game(makeLevel(rowCells(1, 1, 3), pos(1, 1), {}, {pos(1, 3)}, pos(1, 2)));
    game.step(Direction::Right);
    game.step(Direction::Right);
    game.step(Direction::Left);
    CHECK(game.status() == GameStatus::Won);
    const int turnsAtEnd = game.turns();

    const StepResult result = game.step(Direction::Right);
    CHECK(!result.accepted);
    CHECK(game.turns() == turnsAtEnd);
}

TEST(game_rejected_move_does_not_trigger_the_enemy_phase) {
    // Enemy at (1,3) would be forced to move to (1,2) if a turn were used.
    Game game(makeLevel(rowCells(1, 1, 3), pos(1, 1), {pos(1, 3)}, {}, pos(10, 10)));
    game.step(Direction::Up);  // wall
    const std::vector<Position> enemies = game.enemyPositions();
    CHECK(!enemies.empty() && enemies[0] == pos(1, 3));
    CHECK(game.turns() == 0);
}

TEST(game_enemy_walking_into_the_player_costs_a_life) {
    // Corridor (1,1)-(1,3): player (1,1), enemy (1,3). After the player steps to (1,2),
    // the enemy's only move is onto the player.
    Game game(makeLevel(rowCells(1, 1, 3), pos(1, 1), {pos(1, 3)}, {}, pos(10, 10)));
    const StepResult result = game.step(Direction::Right);
    CHECK(result.accepted);
    CHECK(result.livesLost == 1);
    CHECK(game.lives() == kStartingLives - 1);
    CHECK(game.playerPosition() == pos(1, 1));  // sent back to start

    const std::vector<Position> enemies = game.enemyPositions();  // enemy stays where it hit
    CHECK(!enemies.empty() && enemies[0] == pos(1, 2));
    CHECK(game.status() == GameStatus::Playing);
}

TEST(game_player_walking_into_an_enemy_costs_a_life) {
    // Corridor (1,1)-(1,4): enemy starts at (1,4). Step 1: enemy is forced to (1,3).
    // Step 2: the player walks onto it.
    CHECK(kStartingLives == 3);  // the lives-based scenarios assume 3 lives
    Game game(makeLevel(rowCells(1, 1, 4), pos(1, 1), {pos(1, 4)}, {}, pos(10, 10)));

    StepResult result = game.step(Direction::Right);
    CHECK(result.livesLost == 0);
    CHECK(game.lives() == 3);

    result = game.step(Direction::Right);
    CHECK(result.livesLost == 1);
    CHECK(game.lives() == 2);
    CHECK(game.playerPosition() == pos(1, 1));
}

TEST(game_losing_all_lives_ends_the_game) {
    // Two-cell corridor: player (1,1), enemy (1,2). Every enemy move is forced.
    // Step 1: player hits the enemy (-1), respawns, enemy steps onto the start cell (-1).
    // That is TWO lives in one turn; the player may lose more than one life per turn here.
    CHECK(kStartingLives == 3);
    Game game(makeLevel(rowCells(1, 1, 2), pos(1, 1), {pos(1, 2)}, {}, pos(10, 10)));

    StepResult result = game.step(Direction::Right);
    CHECK(result.livesLost == 2);
    CHECK(game.lives() == 1);
    CHECK(game.status() == GameStatus::Playing);
    CHECK(game.playerPosition() == pos(1, 1));

    // Step 2: enemy (on the start cell) is forced to follow the player to (1,2): last life.
    game.step(Direction::Right);
    CHECK(game.lives() == 0);
    CHECK(game.status() == GameStatus::Lost);

    const int turnsAtEnd = game.turns();
    CHECK(!game.step(Direction::Right).accepted);
    CHECK(game.turns() == turnsAtEnd);
}
