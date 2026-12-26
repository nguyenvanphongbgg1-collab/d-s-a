#include "benchmark.h"

#include <iostream>
#include "astar_solver.h"
#include "bfs_solver.h"
#include "dfs_solver.h"
#include "maze_io.h"

// ============================================================================
// PHỤ TRÁCH: Thành viên 2 (@vuongkhanhchi1401-web) — nhánh feat/bfs-and-benchmark
// ============================================================================

BenchmarkRow benchmarkMaze(
    const std::string& caseName,
    const Maze& maze,
    int expectedSteps,
    int repeats
) {
    (void)maze;
    (void)repeats;

    BenchmarkRow row;
    row.caseName = caseName;
    row.expectedSteps = expectedSteps;

    // TODO (TV2):
    // 1. Với từng thuật toán (solveBFS, solveDFS, solveAStar):
    //    - Chạy 1 lần warm-up.
    //    - Bấm giờ std::chrono::steady_clock lặp `repeats` lần CHỈ quanh lời gọi hàm giải.
    //    - Tính trung bình micro-giây và lưu vào result.elapsedMicroseconds.
    // 2. Gán kết quả vào row.bfsResult, row.dfsResult, row.astarResult.

    return row;
}

void runFullBenchmark(const std::string& datasetDir, const std::string& expectedCsvPath) {
    (void)datasetDir;
    (void)expectedCsvPath;

    // TODO (TV2):
    // 1. Đọc danh sách case và số bước mong đợi từ expectedCsvPath (bỏ dòng tiêu đề "case,steps").
    // 2. Nạp từng file <datasetDir>/<case>.txt bằng loadMazeFromFile().
    // 3. Gọi benchmarkMaze() cho từng bản đồ hợp lệ và đối chiếu số bước BFS / A* với expectedSteps.
    // 4. In bảng so sánh (Case | Expected | BFS steps/explored/us | DFS steps/explored/us | A* steps/explored/us).

    std::cout << "[TODO - TV2] Chua cai dat runFullBenchmark.\n";
}
