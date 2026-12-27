#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "astar_solver.h"
#include "bfs_solver.h"
#include "maze_io.h"
#include "maze_types.h"

int main() {
    std::cout << "=== [TV4] A* (MANHATTAN) & PATH VALIDATOR TEST SUITE ===\n";

    // 1. Kiểm chứng trên bản đồ bẫy chữ U (custom_utrap.txt) và so sánh số ô xét với BFS
    {
        const MazeLoadResult loaded = loadMazeFromFile("data/custom/custom_utrap.txt");
        assert(loaded.ok && "custom_utrap.txt phai hop le");

        const SolveResult astarRes = solveAStar(loaded.maze);
        const SolveResult bfsRes = solveBFS(loaded.maze);
        const PathValidationResult val = validatePath(loaded.maze, astarRes.path);

        assert(astarRes.found && "A* phai tim duoc duong tren custom_utrap.txt");
        assert(val.valid && "Duong di A* tren custom_utrap.txt phai hop le");
        assert(astarRes.steps == bfsRes.steps);
        assert(astarRes.steps == static_cast<int>(astarRes.path.size()) - 1);

        std::cout << "[PASS] custom_utrap.txt | steps = " << astarRes.steps
                  << " | A* explored = " << astarRes.exploredCount
                  << " | BFS explored = " << bfsRes.exploredCount << "\n";
    }

    // 2. Kiểm chứng toàn bộ 13 case chuẩn trong data/standard/expected.csv
    {
        std::ifstream fCsv("data/standard/expected.csv");
        assert(fCsv.is_open() && "Khong mo duoc data/standard/expected.csv");

        std::string line;
        std::getline(fCsv, line); // bỏ dòng tiêu đề CSV

        int passedCases = 0;
        while (std::getline(fCsv, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) {
                continue;
            }

            std::stringstream ss(line);
            std::string caseName;
            std::string expectedStepsStr;
            std::getline(ss, caseName, ',');
            std::getline(ss, expectedStepsStr, ',');

            const std::string mapPath = "data/standard/" + caseName + ".txt";
            const MazeLoadResult loaded = loadMazeFromFile(mapPath);
            assert(loaded.ok && "Ban do trong expected.csv phai hop le");

            const SolveResult res = solveAStar(loaded.maze);
            const int expectedSteps = std::stoi(expectedStepsStr);

            assert(res.found == (expectedSteps >= 0));
            assert(res.steps == expectedSteps);
            if (res.found) {
                const PathValidationResult val = validatePath(loaded.maze, res.path);
                assert(val.valid && "Duong di A* phai vuot qua validatePath");
            }

            ++passedCases;
            std::cout << "[PASS] " << caseName << " | steps = " << res.steps
                      << " | explored = " << res.exploredCount << "\n";
        }
        assert(passedCases == 13);
    }

    // 3. Kiểm chứng âm tính cho validatePath (đường rỗng, đi chéo, xuyên tường)
    {
        const MazeLoadResult loaded = loadMazeFromFile("data/standard/sample.txt");
        assert(loaded.ok);

        assert(!validatePath(loaded.maze, {}).valid);
        assert(!validatePath(loaded.maze, {loaded.maze.start, Point{1, 1}, loaded.maze.end}).valid);
        assert(!validatePath(loaded.maze, {loaded.maze.start, Point{0, 1}, Point{0, 2}, Point{0, 3}, loaded.maze.end}).valid);
        std::cout << "[PASS] validatePath negative checks (empty, wall, diagonal/jump)\n";
    }

    std::cout << "[ALL A* & VALIDATOR TESTS PASSED]\n";
    return 0;
}
