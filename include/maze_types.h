#ifndef MAZE_TYPES_H
#define MAZE_TYPES_H

#include <array>
#include <cstddef>
#include <string>
#include <vector>

// Tọa độ ô trên lưới mê cung (chỉ số hàng và cột tính từ 0)
struct Point {
    int row = 0;
    int col = 0;

    bool operator==(const Point& other) const {
        return row == other.row && col == other.col;
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }
};

// 4 hướng di chuyển hợp lệ trên lưới mê cung
enum class Direction : int {
    Up = 0,
    Right = 1,
    Down = 2,
    Left = 3
};

// Thứ tự ưu tiên duyệt 4 hướng
using DirectionOrder = std::array<Direction, 4>;

inline constexpr DirectionOrder kDefaultDirectionOrder = {
    Direction::Up,
    Direction::Right,
    Direction::Down,
    Direction::Left
};

inline char directionToChar(Direction dir) {
    switch (dir) {
        case Direction::Up:    return 'U';
        case Direction::Right: return 'R';
        case Direction::Down:  return 'D';
        case Direction::Left:  return 'L';
    }
    return '?';
}

inline int directionDeltaRow(Direction dir) {
    switch (dir) {
        case Direction::Up:    return -1;
        case Direction::Right: return 0;
        case Direction::Down:  return 1;
        case Direction::Left:  return 0;
    }
    return 0;
}

inline int directionDeltaCol(Direction dir) {
    switch (dir) {
        case Direction::Up:    return 0;
        case Direction::Right: return 1;
        case Direction::Down:  return 0;
        case Direction::Left:  return -1;
    }
    return 0;
}

inline std::string directionOrderToString(const DirectionOrder& order) {
    std::string text;
    text.reserve(7);
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (i > 0) {
            text.push_back('-');
        }
        text.push_back(directionToChar(order[i]));
    }
    return text;
}

// Mã trạng thái đọc và kiểm tra tính hợp lệ của dữ liệu bản đồ (dành cho TV1)
enum class MazeStatus {
    Valid = 0,
    FileOpenError,
    InvalidHeader,
    DimensionMismatch,
    InvalidCharacter,
    MissingStart,
    MultipleStarts,
    MissingEnd,
    MultipleEnds
};

// Cấu trúc biểu diễn bản đồ mê cung trong bộ nhớ
struct Maze {
    int rows = 0;
    int cols = 0;
    std::vector<std::string> grid;
    Point start{-1, -1};
    Point end{-1, -1};

    bool isInside(int r, int c) const {
        return r >= 0 && r < rows && c >= 0 && c < cols;
    }

    bool isWalkable(int r, int c) const {
        return isInside(r, c) && grid[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] != '#';
    }
};

// Kết quả nạp và kiểm tra file bản đồ (TV1: maze_io.h)
struct MazeLoadResult {
    bool ok = false;
    MazeStatus status = MazeStatus::Valid;
    std::string errorMessage;
    Maze maze;
};

// Kết quả chung cho mọi thuật toán tìm đường (TV2: BFS, TV3: DFS, TV4: A*)
struct SolveResult {
    std::string algorithmName;
    bool found = false;
    int steps = -1;                                // Số bước = path.size() - 1; bằng -1 nếu không có đường
    std::vector<Point> path;                       // Dãy tọa độ từ S đến E
    std::string directions;                        // Chuỗi hướng di chuyển ('U', 'D', 'L', 'R')
    std::vector<std::vector<bool>> visitedMask;    // Đánh dấu mọi ô đã khảo sát (gồm cả ngõ cụt)
    std::vector<Point> exploredOrder;              // Thứ tự các ô được lấy ra khảo sát
    int exploredCount = 0;                         // Tổng số ô đã xét
    double elapsedMicroseconds = 0.0;              // Thời gian chạy thuần thuật toán (micro-giây)
};

// Kết quả kiểm chứng tính hợp lệ của đường đi (TV4: astar_solver.h)
struct PathValidationResult {
    bool valid = false;
    std::string message;
};

/*
 * Chữ ký hàm thống nhất giữa 4 thành viên:
 * - TV1 (maze_io.h):      MazeLoadResult loadMazeFromFile(const std::string& filePath);
 * - TV2 (bfs_solver.h):   SolveResult solveBFS(const Maze& maze);
 * - TV3 (dfs_solver.h):   SolveResult solveDFS(const Maze& maze, const DirectionOrder& order = kDefaultDirectionOrder);
 * - TV4 (astar_solver.h): SolveResult solveAStar(const Maze& maze);
 *                         PathValidationResult validatePath(const Maze& maze, const std::vector<Point>& path);
 */

#endif // MAZE_TYPES_H
