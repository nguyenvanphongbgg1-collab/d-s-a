#include "benchmark.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "astar_solver.h"
#include "bfs_solver.h"
#include "dfs_solver.h"
#include "maze_io.h"


namespace {

std::string trim(const std::string& value) {
    const std::size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

bool parseExpectedRow(const std::string& line, std::string& caseName, int& steps) {
    const std::size_t comma = line.find(',');
    if (comma == std::string::npos || line.find(',', comma + 1) != std::string::npos) {
        return false;
    }

    caseName = trim(line.substr(0, comma));
    const std::string stepText = trim(line.substr(comma + 1));
    if (caseName.empty() || stepText.empty()) {
        return false;
    }

    try {
        std::size_t parsed = 0;
        steps = std::stoi(stepText, &parsed);
        return parsed == stepText.size();
    } catch (const std::exception&) {
        return false;
    }
}

template <typename Solver>
void measureSolver(const Maze& maze, int repeats, Solver solver, SolveResult& output) {
    // Warm-up riêng để giảm ảnh hưởng của lần chạy đầu tiên.
    (void)solver(maze);

    const int runCount = std::max(1, repeats);
    double totalMicroseconds = 0.0;
    for (int i = 0; i < runCount; ++i) {
        const auto startTime = std::chrono::steady_clock::now();
        SolveResult current = solver(maze);
        const auto endTime = std::chrono::steady_clock::now();

        totalMicroseconds +=
            std::chrono::duration<double, std::micro>(endTime - startTime).count();
        output = std::move(current);
    }

    output.elapsedMicroseconds = totalMicroseconds / static_cast<double>(runCount);
}

void printAlgorithmResult(const SolveResult& result, int expectedSteps) {
    std::cout << std::setw(5) << result.steps << "/"
              << std::setw(3) << result.exploredCount << "/"
              << std::fixed << std::setprecision(2) << std::setw(9)
              << result.elapsedMicroseconds << " us"
              << (result.steps == expectedSteps ? " OK" : " MISMATCH");
}

} // namespace

BenchmarkRow benchmarkMaze(
    const std::string& caseName,
    const Maze& maze,
    int expectedSteps,
    int repeats
) {
    BenchmarkRow row;
    row.caseName = caseName;
    row.expectedSteps = expectedSteps;

    measureSolver(maze, repeats, solveBFS, row.bfsResult);
    measureSolver(
        maze,
        repeats,
        [](const Maze& input) { return solveDFS(input, kDefaultDirectionOrder); },
        row.dfsResult
    );
    measureSolver(maze, repeats, solveAStar, row.astarResult);

    return row;
}

void runFullBenchmark(const std::string& datasetDir, const std::string& expectedCsvPath) {
    std::ifstream csvFile(expectedCsvPath);
    if (!csvFile) {
        std::cerr << "[ERROR] Khong mo duoc file expected: " << expectedCsvPath << '\n';
        return;
    }

    std::string line;
    if (!std::getline(csvFile, line)) {
        std::cerr << "[ERROR] File expected.csv rong.\n";
        return;
    }

    std::vector<std::pair<std::string, int>> cases;
    std::size_t lineNumber = 1;
    while (std::getline(csvFile, line)) {
        ++lineNumber;
        if (trim(line).empty()) {
            continue;
        }

        std::string caseName;
        int expectedSteps = -1;
        if (!parseExpectedRow(line, caseName, expectedSteps)) {
            std::cerr << "[WARN] Bo qua dong CSV khong hop le " << lineNumber << ".\n";
            continue;
        }
        cases.emplace_back(caseName, expectedSteps);
    }

    if (cases.empty()) {
        std::cerr << "[ERROR] expected.csv khong co case hop le.\n";
        return;
    }

    std::cout << "\n=== BENCHMARK MAZE (trung binh 100 lan; khong tinh I/O) ===\n";
    std::cout << "steps / explored / microseconds; OK so voi expected\n\n";
    std::cout << std::left << std::setw(15) << "Case"
              << std::setw(10) << "Expected"
              << std::setw(34) << "BFS steps/explored/time"
              << std::setw(34) << "DFS steps/explored/time"
              << "A* steps/explored/time\n";
    std::cout << std::string(127, '-') << '\n';

    const std::filesystem::path dataDirectory(datasetDir);
    for (const auto& testCase : cases) {
        const std::string& caseName = testCase.first;
        const int expectedSteps = testCase.second;
        const std::filesystem::path mazePath = dataDirectory / (caseName + ".txt");
        const MazeLoadResult loaded = loadMazeFromFile(mazePath.string());
        if (!loaded.ok) {
            std::cout << std::left << std::setw(15) << caseName
                      << std::setw(10) << expectedSteps
                      << "LOAD ERROR: " << loaded.errorMessage << '\n';
            continue;
        }

        const BenchmarkRow row = benchmarkMaze(caseName, loaded.maze, expectedSteps, 100);
        std::cout << std::left << std::setw(15) << row.caseName
                  << std::setw(10) << row.expectedSteps;
        printAlgorithmResult(row.bfsResult, row.expectedSteps);
        std::cout << "  ";
        printAlgorithmResult(row.dfsResult, row.expectedSteps);
        std::cout << "  ";
        printAlgorithmResult(row.astarResult, row.expectedSteps);
        std::cout << '\n';
    }
}
