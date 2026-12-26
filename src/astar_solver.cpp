#include "astar_solver.h"

// ============================================================================
// PHỤ TRÁCH: Thành viên 4 (@viethung0829-ai) — nhánh feat/astar-and-validator
// ============================================================================

SolveResult solveAStar(const Maze& maze) {
    SolveResult result;
    result.algorithmName = "A* (Manhattan)";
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

    // TODO (TV4):
    // 1. Định nghĩa hàm heuristic Manhattan: h(p) = |p.row - end.row| + |p.col - end.col|.
    // 2. Dùng min-heap std::priority_queue sắp theo f = g + h (ưu tiên f nhỏ hơn).
    // 3. Lưu mảng gScore[R][C] khởi tạo INF, parent[R][C], moveTaken[R][C].
    // 4. Khi pop ô có f nhỏ nhất: nếu đã đóng (visitedMask[r][c]) thì bỏ qua;
    //    ngược lại đánh dấu visitedMask[r][c] = true, tăng exploredCount, lưu exploredOrder.
    //    Nếu chạm maze.end -> đặt found = true và truy vết đường đi + hướng đi.
    // 5. Cập nhật 4 ô kề nếu gScore mới nhỏ hơn gScore hiện tại và đẩy vào priority_queue.

    return result;
}

PathValidationResult validatePath(const Maze& maze, const std::vector<Point>& path) {
    (void)maze;
    (void)path;

    // TODO (TV4):
    // 1. Kiểm tra path không rỗng, path.front() == maze.start, path.back() == maze.end.
    // 2. Với từng ô p trong path: kiểm tra maze.isInside(p.row, p.col) và maze.isWalkable(p.row, p.col).
    // 3. Với mỗi cặp liên tiếp (path[i-1], path[i]): kiểm tra |dr| + |dc| == 1 (không đi chéo, không nhảy cóc).
    // 4. Trả về {true, "Valid path"} nếu hợp lệ, hoặc {false, "<lý do cụ thể>"} nếu phát hiện lỗi.

    return PathValidationResult{false, "[TODO - TV4] Chua cai dat validatePath"};
}
