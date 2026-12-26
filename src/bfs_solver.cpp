#include "bfs_solver.h"

// ============================================================================
// PHỤ TRÁCH: Thành viên 2 (@vuongkhanhchi1401-web) — nhánh feat/bfs-and-benchmark
// ============================================================================

SolveResult solveBFS(const Maze& maze) {
    SolveResult result;
    result.algorithmName = "BFS";
    result.found = false;
    result.steps = -1;
    result.exploredCount = 0;

    if (maze.rows <= 0 || maze.cols <= 0) {
        return result;
    }

    result.visitedMask.assign(
        static_cast<std::size_t>(maze.rows),
        std::vector<bool>(static_cast<std::size_t>(maze.cols), false)
    );

    // TODO (TV2):
    // 1. Khởi tạo hàng đợi std::queue<Point>, mảng parent[R][C] và moveTaken[R][C].
    // 2. Đánh dấu visitedMask[start] = true, đưa maze.start vào queue.
    // 3. Lặp khi !q.empty():
    //    - Lấy ô đầu hàng đợi, tăng result.exploredCount và lưu vào result.exploredOrder.
    //    - Nếu chạm maze.end -> đặt result.found = true và break.
    //    - Duyệt 4 hướng trong kDefaultDirectionOrder: nếu ô kề đi được và chưa visited,
    //      đánh dấu visited, lưu parent + ký tự hướng, đẩy vào queue.
    // 4. Nếu result.found == true: truy vết ngược từ maze.end về maze.start để điền
    //    result.path, result.directions và result.steps = path.size() - 1.

    return result;
}
