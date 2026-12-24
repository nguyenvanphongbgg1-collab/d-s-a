#include "dfs_solver.h"

#include <algorithm>
#include <chrono>
#include <stack>

namespace {

// Một trạng thái lưu trong ngăn xếp DFS (khử đệ quy)
struct DfsStackFrame {
    Point current;
    Point parent;
    char moveFromParent;
};

} // namespace

SolveResult solveDFS(const Maze& maze, const DirectionOrder& order) {
    SolveResult result;
    result.algorithmName = "DFS (" + directionOrderToString(order) + ")";
    result.found = false;
    result.steps = -1;
    result.exploredCount = 0;

    // Kiểm tra an toàn dữ liệu đầu vào trước khi duyệt
    if (maze.rows <= 0 || maze.cols <= 0 ||
        static_cast<int>(maze.grid.size()) != maze.rows) {
        return result;
    }

    const auto rows = static_cast<std::size_t>(maze.rows);
    const auto cols = static_cast<std::size_t>(maze.cols);
    result.visitedMask.assign(rows, std::vector<bool>(cols, false));

    if (!maze.isWalkable(maze.start.row, maze.start.col) ||
        !maze.isWalkable(maze.end.row, maze.end.col)) {
        return result;
    }

    // Bảng lưu cha và hướng đi tới từng ô để truy vết đường đi cuối cùng
    std::vector<std::vector<Point>> parent(rows, std::vector<Point>(cols, Point{-1, -1}));
    std::vector<std::vector<char>> moveTaken(rows, std::vector<char>(cols, '\0'));

    // Khử đệ quy bằng std::stack nhằm tránh tràn bộ nhớ ngăn xếp trên bản đồ lớn
    std::stack<DfsStackFrame> st;
    st.push(DfsStackFrame{maze.start, Point{-1, -1}, '\0'});

    while (!st.empty()) {
        const DfsStackFrame frame = st.top();
        st.pop();

        const auto r = static_cast<std::size_t>(frame.current.row);
        const auto c = static_cast<std::size_t>(frame.current.col);

        // Nếu ô đã được thăm ở nhánh sâu hơn trước đó thì bỏ qua (tránh lặp vô hạn khi có chu trình)
        if (result.visitedMask[r][c]) {
            continue;
        }

        // Đánh dấu ô đã khảo sát và ghi nhận cha thực sự trên cây DFS
        result.visitedMask[r][c] = true;
        parent[r][c] = frame.parent;
        moveTaken[r][c] = frame.moveFromParent;
        result.exploredOrder.push_back(frame.current);
        ++result.exploredCount;

        // Dừng ngay khi chạm đích E
        if (frame.current == maze.end) {
            result.found = true;
            break;
        }

        // Vì std::stack hoạt động theo cơ chế LIFO (Vào sau - Ra trước),
        // cần đẩy các hướng theo thứ tự NGƯỢC LẠI để hướng ưu tiên số 1 nằm ở đỉnh stack
        for (int i = static_cast<int>(order.size()) - 1; i >= 0; --i) {
            const Direction dir = order[static_cast<std::size_t>(i)];
            const int nextRow = frame.current.row + directionDeltaRow(dir);
            const int nextCol = frame.current.col + directionDeltaCol(dir);

            if (maze.isWalkable(nextRow, nextCol) &&
                !result.visitedMask[static_cast<std::size_t>(nextRow)][static_cast<std::size_t>(nextCol)]) {
                st.push(DfsStackFrame{
                    Point{nextRow, nextCol},
                    frame.current,
                    directionToChar(dir)
                });
            }
        }
    }

    // Truy vết ngược từ E về S để dựng đường đi cuối cùng (phân biệt với các ô ngõ cụt trong visitedMask)
    if (result.found) {
        Point cur = maze.end;
        while (cur != maze.start) {
            result.path.push_back(cur);
            const auto r = static_cast<std::size_t>(cur.row);
            const auto c = static_cast<std::size_t>(cur.col);
            result.directions.push_back(moveTaken[r][c]);
            cur = parent[r][c];
        }
        result.path.push_back(maze.start);

        std::reverse(result.path.begin(), result.path.end());
        std::reverse(result.directions.begin(), result.directions.end());
        result.steps = static_cast<int>(result.path.size()) - 1;
    }

    return result;
}

std::vector<DirectionOrder> getPresetDirectionOrders() {
    return {
        {Direction::Up,    Direction::Right, Direction::Down,  Direction::Left},  // U-R-D-L
        {Direction::Right, Direction::Down,  Direction::Left,  Direction::Up},    // R-D-L-U
        {Direction::Down,  Direction::Left,  Direction::Up,    Direction::Right}, // D-L-U-R
        {Direction::Left,  Direction::Up,    Direction::Right, Direction::Down}   // L-U-R-D
    };
}

std::vector<SolveResult> compareDFSDirectionOrders(
    const Maze& maze,
    const std::vector<DirectionOrder>& orders
) {
    std::vector<SolveResult> results;
    results.reserve(orders.size());

    for (const auto& order : orders) {
        const auto startTime = std::chrono::steady_clock::now();
        SolveResult res = solveDFS(maze, order);
        const auto endTime = std::chrono::steady_clock::now();

        res.elapsedMicroseconds =
            std::chrono::duration<double, std::micro>(endTime - startTime).count();
        results.push_back(std::move(res));
    }

    return results;
}
