#include <sstream>
#include <string>
#include <vector>

#include "game.h"
#include "test_framework.h"
#include "test_helpers.h"
#include "textview.h"

using namespace mazerunner;
using testutil::makeLevel;
using testutil::pos;
using testutil::rowCells;

namespace {

std::string renderGame(const Game& game) {
    std::ostringstream out;
    TextView(out).showGame(game);
    return out.str();
}

std::string renderSummary(const Game& game, Mode mode) {
    std::ostringstream out;
    TextView(out).showSummary(game, mode);
    return out.str();
}

std::string renderFeedback(const StepResult& result) {
    std::ostringstream out;
    TextView(out).showFeedback(result);
    return out.str();
}

std::vector<std::string> splitLines(const std::string& text) {
    std::vector<std::string> lines;
    std::istringstream in(text);
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(line);
    }
    return lines;
}

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

}  // namespace

TEST(view_draws_walls_floor_and_every_object_in_place) {
    // Row 1 is open from column 1 to 5: Player, Treasure, Enemy, eXit, floor.
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {pos(1, 3)}, {pos(1, 2)}, pos(1, 4)));
    const std::vector<std::string> lines = splitLines(renderGame(game));

    CHECK(lines.size() > 20);
    CHECK(lines[0] == std::string(kMazeSize, '#'));
    CHECK(lines[1] == std::string("#PTEX.") + std::string(14, '#'));
    CHECK(lines[2] == std::string(kMazeSize, '#'));
}

TEST(view_layers_enemies_above_treasures_and_the_exit) {
    // Enemy on a treasure, enemy on the exit, and a plain treasure.
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {pos(1, 3), pos(1, 4)},
                        {pos(1, 3), pos(1, 5)}, pos(1, 4)));
    const std::vector<std::string> lines = splitLines(renderGame(game));
    CHECK(lines[1] == std::string("#P.EET") + std::string(14, '#'));
}

TEST(view_shows_the_status_line) {
    Game game(makeLevel(rowCells(1, 1, 5), pos(1, 1), {}, {pos(1, 3), pos(1, 4)}, pos(1, 5)));
    const std::string text = renderGame(game);
    CHECK(contains(text, "Score: 0"));
    CHECK(contains(text, "Lives: " + std::to_string(kStartingLives)));
    CHECK(contains(text, "Treasures: 0/2 (2 remaining)"));
    CHECK(contains(text, "Turn: 0"));
}

TEST(view_reflects_changes_after_a_step) {
    Game game(makeLevel(rowCells(1, 1, 4), pos(1, 1), {}, {pos(1, 2)}, pos(1, 4)));
    game.step(Direction::Right);  // collects the treasure
    const std::string text = renderGame(game);
    const std::vector<std::string> lines = splitLines(text);
    CHECK(lines[1] == std::string("#.P.X") + std::string(15, '#'));  // treasure is gone
    CHECK(contains(text, "Score: 10"));
    CHECK(contains(text, "Treasures: 1/1 (0 remaining)"));
    CHECK(contains(text, "Turn: 1"));
}

TEST(view_feedback_for_a_rejected_move) {
    StepResult result;  // accepted defaults to false
    CHECK(contains(renderFeedback(result), "can't move"));
}

TEST(view_feedback_for_treasure_and_lives) {
    StepResult result;
    result.accepted = true;
    result.treasureCollected = true;
    result.livesLost = 2;
    const std::string text = renderFeedback(result);
    CHECK(contains(text, "treasure"));
    CHECK(contains(text, "Lives lost: 2"));
    CHECK(!contains(text, "can't move"));
}

TEST(view_summary_for_a_win) {
    Game game(makeLevel(rowCells(1, 1, 3), pos(1, 1), {}, {pos(1, 2)}, pos(1, 3)));
    game.step(Direction::Right);
    game.step(Direction::Right);
    CHECK(game.status() == GameStatus::Won);

    const std::string text = renderSummary(game, Mode::Human);
    CHECK(contains(text, "GAME OVER"));
    CHECK(contains(text, "Mode: Human"));
    CHECK(contains(text, "Result: WIN"));
    CHECK(contains(text, "Score: 10"));
    CHECK(contains(text, "Treasures collected: 1/1"));
    CHECK(contains(text, "Lives remaining: " + std::to_string(kStartingLives)));
    CHECK(contains(text, "Turns: 2"));
}

TEST(view_summary_for_a_loss) {
    // Two-cell corridor with a forced enemy: the same scenario as the Game tests.
    // Assumes 3 starting lives (two lost on the first turn, the last on the second).
    Game game(makeLevel(rowCells(1, 1, 2), pos(1, 1), {pos(1, 2)}, {}, pos(10, 10)));
    game.step(Direction::Right);
    game.step(Direction::Right);
    CHECK(game.status() == GameStatus::Lost);

    const std::string text = renderSummary(game, Mode::Ai);
    CHECK(contains(text, "Mode: AI"));
    CHECK(contains(text, "Result: LOSS"));
    CHECK(contains(text, "Lives remaining: 0"));
    CHECK(contains(text, "Turns: 2"));
}

TEST(view_summary_for_a_game_that_was_quit) {
    Game game(makeLevel(rowCells(1, 1, 3), pos(1, 1), {}, {pos(1, 2)}, pos(1, 3)));
    const std::string text = renderSummary(game, Mode::Human);
    CHECK(contains(text, "Result: QUIT"));
    CHECK(contains(text, "Turns: 0"));
}
