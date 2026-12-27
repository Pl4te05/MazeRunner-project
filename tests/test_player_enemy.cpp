#include <memory>
#include <set>

#include "enemy.h"
#include "basicEnemy.h"
#include "player.h"
#include "test_framework.h"
#include "test_helpers.h"

using namespace mazerunner;
using testutil::makeArenaMaze;
using testutil::makeMaze;
using testutil::pos;
using testutil::rowCells;

// ---- Player ---------------------------------------------------------------

TEST(player_starts_at_start_with_full_lives) {
    Player player(pos(1, 1));
    CHECK(player.position() == pos(1, 1));
    CHECK(player.start() == pos(1, 1));
    CHECK(player.lives() == kStartingLives);
    CHECK(player.isAlive());
}

TEST(player_move_changes_position_but_not_start) {
    Player player(pos(1, 1));
    player.moveTo(pos(1, 2));
    CHECK(player.position() == pos(1, 2));
    CHECK(player.start() == pos(1, 1));
}

TEST(player_loses_a_life_and_returns_to_start) {
    Player player(pos(1, 1));
    player.moveTo(pos(5, 5));
    player.loseLifeAndRespawn();
    CHECK(player.position() == pos(1, 1));
    CHECK(player.lives() == kStartingLives - 1);
}

TEST(player_dies_when_lives_run_out) {
    Player player(pos(1, 1), 2);
    player.loseLifeAndRespawn();
    CHECK(player.isAlive());
    player.loseLifeAndRespawn();
    CHECK(player.lives() == 0);
    CHECK(!player.isAlive());
}

// ---- BasicEnemy -----------------------------------------------------------

TEST(basic_enemy_only_picks_valid_directions) {
    const Maze maze = makeArenaMaze();
    BasicEnemy enemy(pos(5, 5), 42);
    for (int i = 0; i < 200; ++i) {
        const Direction dir = enemy.chooseDirection(maze, pos(1, 1));
        CHECK(dir != Direction::None);
        CHECK(maze.isWalkable(positionAhead(enemy.position(), dir)));
    }
}

TEST(basic_enemy_uses_all_four_directions_in_open_space) {
    const Maze maze = makeArenaMaze();
    BasicEnemy enemy(pos(5, 5), 42);
    std::set<Direction> seen;
    for (int i = 0; i < 200; ++i) {
        seen.insert(enemy.chooseDirection(maze, pos(1, 1)));
    }
    CHECK(seen.size() == 4);
}

TEST(basic_enemy_in_a_corner_never_walks_into_walls) {
    const Maze maze = makeArenaMaze();
    BasicEnemy enemy(pos(1, 1), 42);  // only Down and Right are open
    for (int i = 0; i < 100; ++i) {
        const Direction dir = enemy.chooseDirection(maze, pos(10, 10));
        CHECK(dir == Direction::Down || dir == Direction::Right);
    }
}

TEST(basic_enemy_with_one_option_always_takes_it) {
    const Maze maze = makeMaze(rowCells(5, 5, 6));  // enemy at (5,5), only Right is open
    BasicEnemy enemy(pos(5, 5), 42);
    for (int i = 0; i < 50; ++i) {
        CHECK(enemy.chooseDirection(maze, pos(5, 6)) == Direction::Right);
    }
}

TEST(basic_enemy_with_no_valid_move_stays_in_place) {
    const Maze maze = makeMaze({pos(5, 5)});  // completely walled in
    BasicEnemy enemy(pos(5, 5), 42);
    for (int i = 0; i < 50; ++i) {
        CHECK(enemy.chooseDirection(maze, pos(1, 1)) == Direction::None);
    }
}

TEST(basic_enemy_with_the_same_seed_makes_the_same_choices) {
    const Maze maze = makeArenaMaze();
    BasicEnemy a(pos(5, 5), 7);
    BasicEnemy b(pos(5, 5), 7);
    for (int i = 0; i < 50; ++i) {
        CHECK(a.chooseDirection(maze, pos(1, 1)) == b.chooseDirection(maze, pos(1, 1)));
    }
}

TEST(enemy_works_through_a_base_class_pointer) {
    const Maze maze = makeArenaMaze();
    std::unique_ptr<Enemy> enemy = std::make_unique<BasicEnemy>(pos(5, 5), 1);
    const Direction dir = enemy->chooseDirection(maze, pos(1, 1));
    CHECK(maze.isWalkable(positionAhead(enemy->position(), dir)));
    enemy->moveTo(pos(6, 5));
    CHECK(enemy->position() == pos(6, 5));
}
