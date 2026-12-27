#include "pos.h"
#include "test_framework.h"
#include "test_helpers.h"

using namespace mazerunner;
using testutil::pos;

TEST(position_equality) {
    CHECK(pos(3, 4) == pos(3, 4));
    CHECK(!(pos(3, 4) == pos(4, 3)));
    CHECK(!(pos(3, 4) == pos(3, 5)));
}

TEST(position_ahead_moves_one_cell) {
    const Position start = pos(5, 5);
    CHECK(positionAhead(start, Direction::Up) == pos(4, 5));
    CHECK(positionAhead(start, Direction::Down) == pos(6, 5));
    CHECK(positionAhead(start, Direction::Left) == pos(5, 4));
    CHECK(positionAhead(start, Direction::Right) == pos(5, 6));
}

TEST(position_ahead_none_stays_in_place) {
    CHECK(positionAhead(pos(5, 5), Direction::None) == pos(5, 5));
}
