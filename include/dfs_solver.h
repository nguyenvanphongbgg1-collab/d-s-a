#ifndef DFS_SOLVER_H
#define DFS_SOLVER_H

#include <vector>
#include "maze_types.h"

// Tìm đường đi trong mê cung bằng DFS khử đệ quy (std::stack), hỗ trợ tùy chỉnh thứ tự 4 hướng
SolveResult solveDFS(const Maze& maze, const DirectionOrder& order = kDefaultDirectionOrder);

// Trả về 4 cấu hình thứ tự duyệt 4 hướng tiêu chuẩn (U-R-D-L, R-D-L-U, D-L-U-R, L-U-R-D)
std::vector<DirectionOrder> getPresetDirectionOrders();

// Chạy thực nghiệm so sánh DFS trên cùng một mê cung với nhiều thứ tự duyệt 4 hướng
std::vector<SolveResult> compareDFSDirectionOrders(
    const Maze& maze,
    const std::vector<DirectionOrder>& orders = getPresetDirectionOrders()
);

#endif // DFS_SOLVER_H
