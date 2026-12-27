#ifndef MODE_H_
#define MODE_H_

namespace mazerunner{
enum class Mode {Human, Ai};

inline const char* modeName(Mode mode){
    return mode == Mode::Human?"Human":"AI";
}

}
#endif /*MODE_H_ */
