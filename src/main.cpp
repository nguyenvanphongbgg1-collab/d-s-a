#include <iostream>
#include <string>

#include "astar_solver.h"
#include "benchmark.h"
#include "bfs_solver.h"
#include "dfs_solver.h"
#include "maze_io.h"
#include "maze_types.h"

// ============================================================================
// PHỤ TRÁCH TÍCH HỢP: Thành viên 1 (@maverik00-a) — nhánh feat/io-and-display
// ============================================================================

int main(int argc, char* argv[]) {
    std::cout << "========================================================\n";
    std::cout << "  BTL CTDL & GT — DE TAI 02: TIM DUONG DI TRONG ME CUNG\n";
    std::cout << "========================================================\n";

    if (argc >= 2 && std::string(argv[1]) == "--benchmark") {
        runFullBenchmark("data/standard", "data/standard/expected.csv");
        return 0;
    }

    const std::string filePath = (argc >= 2) ? argv[1] : "data/standard/sample.txt";
    const MazeLoadResult loaded = loadMazeFromFile(filePath);
    if (!loaded.ok) {
        std::cerr << "[ERROR] Khong the nap ban do '" << filePath << "': "
                  << loaded.errorMessage << "\n";
        return 1;
    }

    // TODO (TV1): Mở rộng menu cho phép người dùng chọn chạy từng thuật toán,
    // chạy so sánh 4 thứ tự hướng DFS (compareDFSDirectionOrders) hoặc chạy benchmark.
    const SolveResult bfsRes = solveBFS(loaded.maze);
    const SolveResult dfsRes = solveDFS(loaded.maze, kDefaultDirectionOrder);
    const SolveResult astarRes = solveAStar(loaded.maze);

    displayMazeResult(loaded.maze, bfsRes);
    displayMazeResult(loaded.maze, dfsRes);
    displayMazeResult(loaded.maze, astarRes);

    if (astarRes.found) {
        const PathValidationResult check = validatePath(loaded.maze, astarRes.path);
        std::cout << "A* Path Validation: " << (check.valid ? "VALID" : "INVALID")
                  << " (" << check.message << ")\n";
    }

    return 0;
}
