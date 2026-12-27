CXX        := g++
BASE_FLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g -I.
CXXFLAGS   := $(BASE_FLAGS)
BUILD      ?= build

# Game logic shared by the real game and the tests (everything except main.cpp).
# Add TextView.cpp etc. here as you write them.
LIB_SRCS  := maze.cpp loader.cpp player.cpp enemy.cpp game.cpp textview.cpp input.cpp movesource.cpp gameloop.cpp aimovesource.cpp
LIB_OBJS  := $(LIB_SRCS:%.cpp=$(BUILD)/%.o)

TEST_SRCS := $(wildcard tests/*.cpp)
TEST_OBJS := $(TEST_SRCS:%.cpp=$(BUILD)/%.o)

.PHONY: all test test-asan clean
.DEFAULT_GOAL := all

all: MazeRunner

MazeRunner: $(BUILD)/main.o $(LIB_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(BUILD)/run_tests
	./$(BUILD)/run_tests

$(BUILD)/run_tests: $(TEST_OBJS) $(LIB_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Same tests, built with AddressSanitizer + UndefinedBehaviorSanitizer
test-asan:
	$(MAKE) BUILD=build-asan CXXFLAGS="$(BASE_FLAGS) -fsanitize=address,undefined" test

clean:
	rm -rf build build-asan MazeRunner

-include $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d) $(BUILD)/main.d
