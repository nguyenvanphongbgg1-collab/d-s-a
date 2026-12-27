#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "astar_solver.h"
#include "maze_types.h"

namespace {

// Hàm đọc bản đồ từ file .txt vào struct Maze
bool loadMazeFromFile(const std::string& filepath, Maze& maze) {
    std::ifstream fin(filepath);
    if (!fin.is_open()) {
        return false;
    }

    maze.grid.clear();
    std::string line;
    int r = 0;
    while (std::getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        for (int c = 0; c < static_cast<int>(line.size()); ++c) {
            if (line[c] == 'S') {
                maze.start = Point{r, c};
            } else if (line[c] == 'E') {
                maze.end = Point{r, c};
            }
        }
        maze.grid.push_back(line);
        ++r;
    }

    maze.rows = static_cast<int>(maze.grid.size());
    maze.cols = maze.rows > 0 ? static_cast<int>(maze.grid[0].size()) : 0;
    return maze.rows > 0 && maze.cols > 0;
}

} // namespace

int main() {
    // 1. Kiểm chứng trên bản đồ bẫy chữ U (custom_utrap.txt)
    Maze utrap;
    if (loadMazeFromFile("data/custom/custom_utrap.txt", utrap)) {
        SolveResult res = solveAStar(utrap);
        PathValidationResult val = validatePath(utrap, res.path);

        assert(res.found && "A* phai tim duoc duong tren custom_utrap.txt");
        assert(val.isValid && "Duong di A* tren custom_utrap.txt phai hop le");
        assert(res.steps == static_cast<int>(res.path.size()) - 1);

        std::cout << "[PASS] custom_utrap.txt | steps = " << res.steps
                  << " | explored = " << res.exploredCount << "\n";
    } else {
        std::cerr << "[WARN] Khong mo duoc data/custom/custom_utrap.txt\n";
    }

    // 2. Kiểm chứng với bộ expected.csv (bạn có thể đổi đường dẫn nếu repo đặt ở data/expected.csv)
    std::ifstream fCsv("data/expected.csv");
    if (!fCsv.is_open()) {
        fCsv.open("expected.csv");
    }

    if (fCsv.is_open()) {
        std::string line;
        std::getline(fCsv, line); // bỏ dòng tiêu đề CSV

        while (std::getline(fCsv, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) {
                continue;
            }

            std::stringstream ss(line);
            std::string mapPath, expectedStepsStr;
            std::getline(ss, mapPath, ',');
            std::getline(ss, expectedStepsStr, ',');

            Maze maze;
            if (!loadMazeFromFile(mapPath, maze)) {
                continue;
            }

            SolveResult res = solveAStar(maze);
            PathValidationResult val = validatePath(maze, res.path);

            int expectedSteps = std::stoi(expectedStepsStr);
            assert(res.found == (expectedSteps >= 0));
            if (res.found) {
                assert(res.steps == expectedSteps);
                assert(val.isValid);
            }

            std::cout << "[PASS] " << mapPath << " | steps = " << res.steps
                      << " | explored = " << res.exploredCount << "\n";
        }
    } else {
        std::cout << "[INFO] Chua tim thay file expected.csv tai data/expected.csv hoac expected.csv\n";
    }

    return 0;
}
