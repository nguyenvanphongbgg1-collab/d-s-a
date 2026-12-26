#ifndef ASTAR_SOLVER_H
#define ASTAR_SOLVER_H

#include <vector>
#include "maze_types.h"

// ============================================================================
// PHỤ TRÁCH: Thành viên 4 (@viethung0829-ai) — nhánh feat/astar-and-validator
// ============================================================================

// Thuật toán cải tiến: A* (A-Star) sử dụng heuristic khoảng cách Manhattan
// h(r, c) = |r - end.row| + |c - end.col|
SolveResult solveAStar(const Maze& maze);

// Kiểm tra lại từng bước của đường đi tìm được:
// - Bắt đầu tại maze.start và kết thúc tại maze.end
// - Không đi ra ngoài biên bản đồ
// - Không đi xuyên tường '#'
// - Mỗi bước chỉ di chuyển đúng 1 ô theo 4 hướng (không đi chéo, không nhảy cóc)
PathValidationResult validatePath(const Maze& maze, const std::vector<Point>& path);

#endif // ASTAR_SOLVER_H
