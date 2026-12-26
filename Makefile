CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude
BUILD_DIR := build

APP_SRCS := src/main.cpp \
            src/maze_io.cpp \
            src/bfs_solver.cpp \
            src/dfs_solver.cpp \
            src/astar_solver.cpp \
            src/benchmark.cpp

.PHONY: all test_dfs clean

all: $(BUILD_DIR)/maze_app

$(BUILD_DIR)/maze_app: $(APP_SRCS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(APP_SRCS) -o $(BUILD_DIR)/maze_app

test_dfs: src/dfs_solver.cpp tests/test_dfs.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/dfs_solver.cpp tests/test_dfs.cpp -o $(BUILD_DIR)/test_dfs
	./$(BUILD_DIR)/test_dfs

clean:
	rm -rf $(BUILD_DIR)
