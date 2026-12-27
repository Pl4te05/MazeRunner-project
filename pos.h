#ifndef POS_H_
#define POS_H_
#include<array>
namespace mazerunner{
struct Position {
    int row;
    int col;
    bool operator==(const Position& other) const {
        return row == other.row&&col==other.col;
    }
};

enum class Direction {Up, Down, Left, Right, None};
inline constexpr std::array<Direction,4>kMoveDirections = {Direction::Up, Direction::Down, Direction::Left, Direction::Right};

inline Position positionAhead(Position from, Direction dir){
    switch (dir){
        case Direction::Up: return {from.row-1,from.col};
        case Direction::Down: return {from.row+1, from.col};
        case Direction::Left: return {from.row, from.col-1};
        case Direction::Right: return {from.row, from.col+1};
        case Direction::None: return {from.row, from.col};

    }
    return from;
}

}

#endif /* POS_H_ */
