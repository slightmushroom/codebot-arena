# Fallback build for machines without CMake.
#   make          - build the app
#   make test     - build and run the tests
#   make run      - build and run the app
#   make clean    - remove build artifacts

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
BUILD    := build

CORE_SRC := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
CORE_OBJ := $(patsubst src/%.cpp,$(BUILD)/%.o,$(CORE_SRC))

.PHONY: all run test clean

all: $(BUILD)/codebot_arena

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/codebot_arena: $(CORE_OBJ) src/main.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $(CORE_OBJ) src/main.cpp -o $@

$(BUILD)/codebot_tests: $(CORE_OBJ) tests/test_main.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $(CORE_OBJ) tests/test_main.cpp -o $@

run: $(BUILD)/codebot_arena
	./$(BUILD)/codebot_arena

test: $(BUILD)/codebot_tests
	./$(BUILD)/codebot_tests

clean:
	rm -rf $(BUILD)
