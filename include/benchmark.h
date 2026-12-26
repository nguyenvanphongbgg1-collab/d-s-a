#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>
#include <vector>
#include "maze_types.h"

// ============================================================================
// PHỤ TRÁCH: Thành viên 2 (@vuongkhanhchi1401-web) — nhánh feat/bfs-and-benchmark
// ============================================================================

// Kết quả so sánh 3 thuật toán (BFS, DFS, A*) trên cùng một bản đồ
struct BenchmarkRow {
    std::string caseName;
    int expectedSteps = -1;
    SolveResult bfsResult;
    SolveResult dfsResult;
    SolveResult astarResult;
};

// Chạy so sánh cả 3 thuật toán trên cùng 1 mê cung đã nạp sẵn trong bộ nhớ.
// LƯU Ý BẮT BUỘC: Chỉ đo thời gian thuần thuật toán bằng std::chrono::steady_clock,
// loại trừ hoàn toàn thời gian đọc file và hiển thị kết quả.
BenchmarkRow benchmarkMaze(const std::string& caseName, const Maze& maze, int expectedSteps, int repeats = 100);

// Chạy benchmark toàn bộ bộ dữ liệu trong expected.csv (10x10, 30x30, 50x50, ...) và in bảng so sánh
void runFullBenchmark(const std::string& datasetDir, const std::string& expectedCsvPath);

#endif // BENCHMARK_H
