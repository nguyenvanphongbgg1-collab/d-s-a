#include "astar_solver.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>
#include <string>
#include <vector>

namespace {

struct AStarNode {
    Point pos;
    int g; // Số bước thực tế từ maze.start
    int f; // f = g + h

    // Min-heap: ưu tiên f nhỏ nhất; nếu f bằng nhau, ưu tiên h (f - g) nhỏ hơn
    bool operator>(const AStarNode& other) const {
        if (f != other.f) {
            return f > other.f;
        }
        return (f - g) > (other.f - other.g);
    }
};

// Heuristic Manhattan: h(r, c) = |r - end.row| + |c - end.col|
int manhattan(const Point& a, const Point& b) {
    return std::abs(a.row - b.row) + std::abs(a.col - b.col);
}

} // namespace

SolveResult solveAStar(const Maze& maze) {
    SolveResult result;
    result.algorithmName = "A* (Manhattan)";
    result.found = false;
    result.steps = -1;
    result.exploredCount = 0;

    if (maze.rows <= 0 || maze.cols <= 0) {
        return result;
    }

    if (!maze.isInside(maze.start.row, maze.start.col) ||
        !maze.isInside(maze.end.row, maze.end.col) ||
        !maze.isWalkable(maze.start.row, maze.start.col) ||
        !maze.isWalkable(maze.end.row, maze.end.col)) {
        return result;
    }

    const int rows = maze.rows;
    const int cols = maze.cols;
    const int INF = std::numeric_limits<int>::max();

    result.visitedMask.assign(
        static_cast<std::size_t>(rows),
        std::vector<bool>(static_cast<std::size_t>(cols), false)
    );

    std::vector<std::vector<int>> gScore(
        static_cast<std::size_t>(rows),
        std::vector<int>(static_cast<std::size_t>(cols), INF)
    );
    std::vector<std::vector<Point>> parent(
        static_cast<std::size_t>(rows),
        std::vector<Point>(static_cast<std::size_t>(cols), Point{-1, -1})
    );
    std::vector<std::vector<char>> moveTaken(
        static_cast<std::size_t>(rows),
        std::vector<char>(static_cast<std::size_t>(cols), '\0')
    );

    // Min-heap sắp xếp theo f = g + h tăng dần
    std::priority_queue<AStarNode, std::vector<AStarNode>, std::greater<AStarNode>> pq;

    gScore[maze.start.row][maze.start.col] = 0;
    pq.push(AStarNode{maze.start, 0, manhattan(maze.start, maze.end)});

    // 4 hướng: Lên (U), Xuống (D), Trái (L), Phải (R)
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    const char dirChar[4] = {'U', 'D', 'L', 'R'};

    while (!pq.empty()) {
        AStarNode cur = pq.top();
        pq.pop();

        const int r = cur.pos.row;
        const int c = cur.pos.col;

        // Bỏ qua nếu ô đã đóng (tránh xử lý lặp bản sao cũ trong priority_queue)
        if (result.visitedMask[r][c]) {
            continue;
        }
        result.visitedMask[r][c] = true;
        result.exploredCount++;
        result.exploredOrder.push_back(cur.pos);

        // Chạm đích -> truy vết đường đi và hướng đi
        if (r == maze.end.row && c == maze.end.col) {
            result.found = true;

            std::vector<Point> revPath;
            std::string revMoves;
            Point p = maze.end;

            while (!(p.row == maze.start.row && p.col == maze.start.col)) {
                revPath.push_back(p);
                revMoves.push_back(moveTaken[p.row][p.col]);
                p = parent[p.row][p.col];
            }
            revPath.push_back(maze.start);

            std::reverse(revPath.begin(), revPath.end());
            std::reverse(revMoves.begin(), revMoves.end());

            result.path = std::move(revPath);
            result.steps = static_cast<int>(result.path.size()) - 1;
            result.directions = revMoves; // Lưu ý: đổi tên nếu SolveResult dùng tên khác (vd: moves)
            return result;
        }

        // Duyệt 4 ô kề
        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (!maze.isInside(nr, nc) || !maze.isWalkable(nr, nc)) {
                continue;
            }
            if (result.visitedMask[nr][nc]) {
                continue;
            }

            int tentativeG = cur.g + 1;
            if (tentativeG < gScore[nr][nc]) {
                gScore[nr][nc] = tentativeG;
                parent[nr][nc] = cur.pos;
                moveTaken[nr][nc] = dirChar[i];
                Point nextPos{nr, nc};
                int f = tentativeG + manhattan(nextPos, maze.end);
                pq.push(AStarNode{nextPos, tentativeG, f});
            }
        }
    }

    return result;
}

PathValidationResult validatePath(const Maze& maze, const std::vector<Point>& path) {
    // 1. Kiểm tra path không rỗng, path.front() == maze.start, path.back() == maze.end
    if (path.empty()) {
        return PathValidationResult{false, "Duong di rong"};
    }
    if (path.front().row != maze.start.row || path.front().col != maze.start.col) {
        return PathValidationResult{false, "Khong bat dau tai maze.start"};
    }
    if (path.back().row != maze.end.row || path.back().col != maze.end.col) {
        return PathValidationResult{false, "Khong ket thuc tai maze.end"};
    }

    // 2. Duyệt từng ô để kiểm tra biên, tường '#' và tính hợp lệ của từng bước đi
    for (std::size_t i = 0; i < path.size(); ++i) {
        const Point& p = path[i];

        if (!maze.isInside(p.row, p.col)) {
            return PathValidationResult{false, "Co o nam ngoai bien ban do"};
        }
        if (!maze.isWalkable(p.row, p.col)) {
            return PathValidationResult{false, "Co o di xuyen tuong '#'"};
        }

        // 3. Kiểm tra bước liên tiếp (không đi chéo, không nhảy cóc: |dr| + |dc| == 1)
        if (i > 0) {
            const Point& prev = path[i - 1];
            int dr = std::abs(p.row - prev.row);
            int dc = std::abs(p.col - prev.col);
            if (dr + dc != 1) {
                return PathValidationResult{false, "Buoc di khong hop le (khong phai 1 o theo 4 huong)"};
            }
        }
    }

    // 4. Hợp lệ
    return PathValidationResult{true, "Valid path"};
}
