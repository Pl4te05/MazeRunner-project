#include "input.h"
#include "pos.h"
#include <algorithm>
#include <cctype>
#include<cstddef>

namespace mazerunner {
namespace {

std::string trimmed(const std::string& text){
    const char* whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos){
        return "";
    }
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last-first+1);


}
std::string toLower(std::string text){
std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c){
    return static_cast<char>(std::tolower(c));
});
return text;
}
}



MoveInput parseMoveInput(const std::string& line){
    using Kind = MoveInput::Kind;
    const std::string text = toLower(trimmed(line));
    if (text == "w") return MoveInput{Kind::Move, Direction::Up};
    if (text == "a") return MoveInput{Kind::Move, Direction::Left};
    if (text == "s") return MoveInput{Kind::Move, Direction::Down};
    if (text == "d") return MoveInput{Kind::Move, Direction::Right};
    if (text == "q") return MoveInput{Kind::Quit, Direction::None};
    return MoveInput{};

}
std::optional<Mode>parseMode(const std::string &line){
const std::string text = toLower(trimmed(line));
if (text=="1"||text=="h"||text=="human"){
    return Mode::Human;
}
if (text=="2"||text=="a"||text=="ai"){
    return Mode::Ai;
}
return std::nullopt;

}
MoveInput promptForMove(std::istream& in, std::ostream&out){
    std::string line;
while (true){
    out<<"Move (W/A/S/D, Q to quit)";
    if (!std::getline(in, line)){
        return MoveInput{MoveInput::Kind::Quit, Direction::None};
    }
    const MoveInput input = parseMoveInput(line);
    if (input.kind!=MoveInput::Kind::Invalid){
        return input;
    }
    out<<"Unknown key. Use W (up), A (left), S (down), D (right) or Q (quit).\n";
}
}
std::optional<Mode>promptForMode(std::istream &in, std::ostream &out){
    std::string line;
while(true){
    out << "Choose a mode:\n  1) Human\n  2) AI\n> ";
    if (!std::getline(in,line)){
        return std::nullopt;
    }
    const std::optional<Mode> mode = parseMode(line);
    if (mode){
        return mode;
    }
    out<<"Please enter 1 or 2.\n";
}
}
}
