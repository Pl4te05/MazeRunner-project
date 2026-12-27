#include <optional>
#include <sstream>
#include <string>

#include "input.h"
#include "test_framework.h"

using namespace mazerunner;

namespace {

bool isMove(const std::string& line, Direction expected) {
    const MoveInput input = parseMoveInput(line);
    return input.kind == MoveInput::Kind::Move && input.direction == expected;
}

bool isQuit(const std::string& line) {
    return parseMoveInput(line).kind == MoveInput::Kind::Quit;
}

bool isInvalid(const std::string& line) {
    return parseMoveInput(line).kind == MoveInput::Kind::Invalid;
}

}  // namespace

TEST(input_parses_wasd_in_either_case) {
    CHECK(isMove("w", Direction::Up));
    CHECK(isMove("a", Direction::Left));
    CHECK(isMove("s", Direction::Down));
    CHECK(isMove("d", Direction::Right));
    CHECK(isMove("W", Direction::Up));
    CHECK(isMove("A", Direction::Left));
    CHECK(isMove("S", Direction::Down));
    CHECK(isMove("D", Direction::Right));
}

TEST(input_ignores_surrounding_whitespace_and_carriage_returns) {
    CHECK(isMove("  d  ", Direction::Right));
    CHECK(isMove("w\r", Direction::Up));
    CHECK(isMove("\ts\n", Direction::Down));
}

TEST(input_recognises_quit) {
    CHECK(isQuit("q"));
    CHECK(isQuit("Q"));
    CHECK(isQuit(" q "));
}

TEST(input_rejects_everything_else) {
    CHECK(isInvalid(""));
    CHECK(isInvalid("   "));
    CHECK(isInvalid("x"));
    CHECK(isInvalid("ww"));
    CHECK(isInvalid("wasd"));
    CHECK(isInvalid("up"));
    CHECK(isInvalid("5"));
}

TEST(prompt_for_move_skips_invalid_lines_until_a_valid_one) {
    std::istringstream in("x\n\nW\n");
    std::ostringstream out;
    const MoveInput input = promptForMove(in, out);
    CHECK(input.kind == MoveInput::Kind::Move);
    CHECK(input.direction == Direction::Up);
    CHECK(out.str().find("Unknown key") != std::string::npos);
}

TEST(prompt_for_move_returns_quit_at_end_of_input) {
    std::istringstream empty("");
    std::ostringstream out1;
    CHECK(promptForMove(empty, out1).kind == MoveInput::Kind::Quit);

    std::istringstream onlyGarbage("x\n");
    std::ostringstream out2;
    CHECK(promptForMove(onlyGarbage, out2).kind == MoveInput::Kind::Quit);
}

TEST(parse_mode_accepts_numbers_letters_and_words) {
    CHECK(parseMode("1") == Mode::Human);
    CHECK(parseMode("h") == Mode::Human);
    CHECK(parseMode("Human") == Mode::Human);
    CHECK(parseMode("2") == Mode::Ai);
    CHECK(parseMode("a") == Mode::Ai);
    CHECK(parseMode(" AI ") == Mode::Ai);
    CHECK(!parseMode("").has_value());
    CHECK(!parseMode("3").has_value());
    CHECK(!parseMode("robot").has_value());
}

TEST(prompt_for_mode_retries_until_valid) {
    std::istringstream in("9\n\nhuman\n");
    std::ostringstream out;
    CHECK(promptForMode(in, out) == Mode::Human);
    CHECK(out.str().find("Please enter 1 or 2") != std::string::npos);
}

TEST(prompt_for_mode_gives_up_at_end_of_input) {
    std::istringstream in("nonsense\n");
    std::ostringstream out;
    CHECK(!promptForMode(in, out).has_value());
}
