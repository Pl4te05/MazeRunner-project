#ifndef INPUT_H_
#define INPUT_H_

#include <istream>
#include <optional>
#include<ostream>
#include<string>

#include "mode.h"
#include "pos.h"

namespace mazerunner {
struct MoveInput{
    enum class Kind {Move, Quit, Invalid};
    Kind kind = Kind::Invalid;
    Direction direction = Direction::None;
};

MoveInput parseMoveInput(const std::string& line);
std::optional<Mode> parseMode(const std::string& line);


MoveInput promptForMove(std::istream& in, std::ostream& out);
std::optional<Mode> promptForMode(std::istream& in, std::ostream& out);
}
#endif /*INPUT_H_ */
