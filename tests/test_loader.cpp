#include <sstream>
#include <string>

#include "loader.h"
#include "test_framework.h"
#include "test_helpers.h"


using namespace mazerunner;
using testutil::Lines;
using testutil::pos;
using testutil::toText;
using testutil::validMazeLines;
using testutil::validMazeText;

namespace {

// Loads `text` and returns the LevelError message, or "" if it loaded fine.
std::string loadError(const std::string& text) {
    std::istringstream in(text);
    try {
        loadLevel(in);
    } catch (const LevelError& e) {
        return e.what();
    }
    return "";
}

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

}  // namespace

TEST(loader_accepts_a_valid_maze) {
    std::istringstream in(validMazeText());
    const LevelData level = loadLevel(in);
    CHECK(level.playerStart == pos(1, 1));
    CHECK(level.exit == pos(18, 18));
    CHECK(level.treasures.size() == 5);
    CHECK(level.enemyStarts.size() == 3);
    CHECK(level.maze.isWalkable(level.playerStart));  // P/T/E/X become open floor
    CHECK(level.maze.isWalkable(level.exit));
    CHECK(!level.maze.isWalkable(pos(0, 0)));
}

TEST(loader_tolerates_windows_line_endings) {
    std::string crlf;
    for (char ch : validMazeText()) {
        if (ch == '\n') {
            crlf += '\r';
        }
        crlf += ch;
    }
    CHECK(loadError(crlf).empty());
}

TEST(loader_tolerates_trailing_blank_lines) {
    CHECK(loadError(validMazeText() + "\n\n").empty());
}

TEST(loader_rejects_empty_input) {
    CHECK(contains(loadError(""), "empty"));
}

TEST(loader_rejects_wrong_row_count) {
    Lines tooFew = validMazeLines();
    tooFew.pop_back();
    CHECK(contains(loadError(toText(tooFew)), "rows"));

    Lines tooMany = validMazeLines();
    tooMany.push_back(std::string(kMazeSize, '#'));
    CHECK(contains(loadError(toText(tooMany)), "rows"));
}

TEST(loader_rejects_rows_of_the_wrong_length) {
    Lines shortRow = validMazeLines();
    shortRow[7].pop_back();


    CHECK(contains(loadError(toText(shortRow)), "Row 8"));

    Lines longRow = validMazeLines();
    longRow[7] += '.';
    CHECK(contains(loadError(toText(longRow)), "Row 8"));
}

TEST(loader_rejects_unknown_symbols_and_reports_where) {
    Lines lines = validMazeLines();
    lines[4][4] = 'Z';
    const std::string message = loadError(toText(lines));
    CHECK(contains(message, "Unknown symbol 'Z'"));
    CHECK(contains(message, "row 5, column 5"));
}

TEST(loader_rejects_wrong_player_count) {
    Lines none = validMazeLines();
    none[1][1] = '.';
    CHECK(contains(loadError(toText(none)), "player"));

    Lines two = validMazeLines();
    two[2][2] = 'P';
    CHECK(contains(loadError(toText(two)), "player"));
}

TEST(loader_rejects_wrong_treasure_count) {
    Lines four = validMazeLines();
    four[1][18] = '.';
    CHECK(contains(loadError(toText(four)), "treasures"));

    Lines six = validMazeLines();
    six[2][2] = 'T';
    CHECK(contains(loadError(toText(six)), "treasures"));
}

TEST(loader_rejects_wrong_enemy_count) {
    Lines two = validMazeLines();
    two[3][3] = '.';
    CHECK(contains(loadError(toText(two)), "enemies"));

    Lines four = validMazeLines();
    four[2][2] = 'E';
    CHECK(contains(loadError(toText(four)), "enemies"));
}

TEST(loader_rejects_wrong_exit_count) {
    Lines none = validMazeLines();
    none[18][18] = '.';
    CHECK(contains(loadError(toText(none)), "exits"));

    Lines two = validMazeLines();
    two[2][2] = 'X';
    CHECK(contains(loadError(toText(two)), "exits"));
}

TEST(loader_rejects_an_unreachable_exit) {
    Lines lines = validMazeLines();
    lines[17][18] = '#';  // wall off the exit at (18,18)
    lines[18][17] = '#';
    CHECK(contains(loadError(toText(lines)), "exit cannot be reached"));
}

TEST(loader_rejects_an_unreachable_treasure) {
    Lines lines = validMazeLines();
    lines[2][18] = '#';  // wall off the treasure at (1,18)
    lines[1][17] = '#';
    CHECK(contains(loadError(toText(lines)), "Treasure at row 2, column 19"));
}

TEST(loader_reports_a_missing_file) {
    try {
        loadLevelFromFile("definitely_not_a_real_file.txt");
        CHECK(false);  // should have thrown
    } catch (const LevelError& e) {
        CHECK(contains(e.what(), "Cannot open"));
    }
}
