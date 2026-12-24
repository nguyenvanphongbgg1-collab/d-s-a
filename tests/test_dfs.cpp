#include <cassert>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "dfs_solver.h"
#include "maze_types.h"

namespace {

// Bộ đọc & kiểm tra hợp lệ độc lập cho test_dfs (không phụ thuộc main.cpp của TV1)
MazeLoadResult loadAndValidateMaze(const std::string& filePath) {
    MazeLoadResult res;
    std::ifstream fin(filePath);
    if (!fin.is_open()) {
        res.ok = false;
        res.status = MazeStatus::FileOpenError;
        res.errorMessage = "Cannot open file: " + filePath;
        return res;
    }

    std::string headerLine;
    if (!std::getline(fin, headerLine)) {
        res.ok = false;
        res.status = MazeStatus::InvalidHeader;
        res.errorMessage = "Empty file or missing R C header";
        return res;
    }

    std::istringstream headerStream(headerLine);
    int rows = 0;
    int cols = 0;
    std::string extraToken;
    if (!(headerStream >> rows >> cols) || rows <= 0 || cols <= 0 || (headerStream >> extraToken)) {
        res.ok = false;
        res.status = MazeStatus::InvalidHeader;
        res.errorMessage = "Invalid R C header declaration";
        return res;
    }

    res.maze.rows = rows;
    res.maze.cols = cols;

    int startCount = 0;
    int endCount = 0;
    std::string line;

    while (std::getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        // Bỏ qua dòng trống dư ở cuối file (nếu đã đủ số hàng)
        if (line.empty() && static_cast<int>(res.maze.grid.size()) == rows) {
            continue;
        }
        res.maze.grid.push_back(line);
    }

    if (static_cast<int>(res.maze.grid.size()) != rows) {
        res.ok = false;
        res.status = MazeStatus::DimensionMismatch;
        res.errorMessage = "Row count mismatch with header R";
        return res;
    }

    for (int r = 0; r < rows; ++r) {
        const std::string& rowStr = res.maze.grid[static_cast<std::size_t>(r)];
        if (static_cast<int>(rowStr.size()) != cols) {
            res.ok = false;
            res.status = MazeStatus::DimensionMismatch;
            res.errorMessage = "Column count mismatch at row " + std::to_string(r);
            return res;
        }

        for (int c = 0; c < cols; ++c) {
            const char ch = rowStr[static_cast<std::size_t>(c)];
            if (ch == 'S') {
                ++startCount;
                res.maze.start = Point{r, c};
            } else if (ch == 'E') {
                ++endCount;
                res.maze.end = Point{r, c};
            } else if (ch != '#' && ch != '.') {
                res.ok = false;
                res.status = MazeStatus::InvalidCharacter;
                res.errorMessage = std::string("Invalid character '") + ch + "'";
                return res;
            }
        }
    }

    if (startCount == 0) {
        res.ok = false;
        res.status = MazeStatus::MissingStart;
        res.errorMessage = "Missing start cell 'S'";
        return res;
    }
    if (startCount > 1) {
        res.ok = false;
        res.status = MazeStatus::MultipleStarts;
        res.errorMessage = "Multiple start cells 'S'";
        return res;
    }
    if (endCount == 0) {
        res.ok = false;
        res.status = MazeStatus::MissingEnd;
        res.errorMessage = "Missing end cell 'E'";
        return res;
    }
    if (endCount > 1) {
        res.ok = false;
        res.status = MazeStatus::MultipleEnds;
        res.errorMessage = "Multiple end cells 'E'";
        return res;
    }

    res.ok = true;
    res.status = MazeStatus::Valid;
    return res;
}

// Kiểm tra từng bước đường đi tìm được: không xuyên tường, không đi chéo, không ra ngoài biên
PathValidationResult verifySolutionPath(const Maze& maze, const SolveResult& result) {
    if (!result.found) {
        if (result.steps == -1 && result.path.empty() && result.directions.empty()) {
            return {true, "Valid no-path result (-1)"};
        }
        return {false, "Inconsistent no-path fields"};
    }

    if (result.path.empty()) {
        return {false, "Path is empty while found == true"};
    }
    if (result.path.front() != maze.start) {
        return {false, "Path does not start at S"};
    }
    if (result.path.back() != maze.end) {
        return {false, "Path does not end at E"};
    }
    if (result.steps != static_cast<int>(result.path.size()) - 1) {
        return {false, "steps != path.size() - 1"};
    }
    if (static_cast<int>(result.directions.size()) != result.steps) {
        return {false, "directions length != steps"};
    }

    std::vector<std::vector<bool>> seenOnPath(
        static_cast<std::size_t>(maze.rows),
        std::vector<bool>(static_cast<std::size_t>(maze.cols), false)
    );

    for (std::size_t i = 0; i < result.path.size(); ++i) {
        const Point p = result.path[i];
        if (!maze.isInside(p.row, p.col)) {
            return {false, "Path step goes out of bounds"};
        }
        if (!maze.isWalkable(p.row, p.col)) {
            return {false, "Path step passes through wall '#'"};
        }
        const auto r = static_cast<std::size_t>(p.row);
        const auto c = static_cast<std::size_t>(p.col);
        if (!result.visitedMask[r][c]) {
            return {false, "Path cell missing from visitedMask"};
        }
        if (seenOnPath[r][c]) {
            return {false, "Duplicate cell (cycle) detected in final path"};
        }
        seenOnPath[r][c] = true;

        if (i > 0) {
            const Point prev = result.path[i - 1];
            const int dr = p.row - prev.row;
            const int dc = p.col - prev.col;
            const int manhattan = (dr < 0 ? -dr : dr) + (dc < 0 ? -dc : dc);
            if (manhattan != 1) {
                return {false, "Invalid move (diagonal or jump detected)"};
            }
            const char expectedDir =
                (dr == -1) ? 'U' : (dr == 1) ? 'D' : (dc == -1) ? 'L' : 'R';
            if (result.directions[i - 1] != expectedDir) {
                return {false, "Direction char does not match coordinate step"};
            }
        }
    }

    return {true, "OK"};
}

// Đo thời gian thuần thuật toán solveDFS (loại trừ hoàn toàn đọc file & hiển thị)
SolveResult benchmarkPureDFS(const Maze& maze, const DirectionOrder& order, int iterations = 500) {
    // 1 lần chạy làm nóng cache (warm-up)
    SolveResult result = solveDFS(maze, order);

    const auto t0 = std::chrono::steady_clock::now();
    for (int it = 0; it < iterations; ++it) {
        result = solveDFS(maze, order);
    }
    const auto t1 = std::chrono::steady_clock::now();

    const double totalUs = std::chrono::duration<double, std::micro>(t1 - t0).count();
    result.elapsedMicroseconds = totalUs / static_cast<double>(iterations);
    return result;
}

// Dựng bản đồ ASCII phân biệt rõ: 'S', 'E', '*' (đường đi cuối cùng) và '+' (ô đã khảo sát nhưng ngõ cụt)
std::vector<std::string> renderAsciiSolution(const Maze& maze, const SolveResult& result) {
    std::vector<std::string> canvas = maze.grid;

    // Bước 1: Đánh dấu toàn bộ các ô đã khảo sát là '+'
    for (int r = 0; r < maze.rows; ++r) {
        for (int c = 0; c < maze.cols; ++c) {
            const auto ur = static_cast<std::size_t>(r);
            const auto uc = static_cast<std::size_t>(c);
            if (result.visitedMask[ur][uc] && canvas[ur][uc] == '.') {
                canvas[ur][uc] = '+';
            }
        }
    }

    // Bước 2: Ghi đè đường đi cuối cùng bằng '*', giữ nguyên 'S' và 'E'
    for (const Point& p : result.path) {
        const auto ur = static_cast<std::size_t>(p.row);
        const auto uc = static_cast<std::size_t>(p.col);
        if (canvas[ur][uc] != 'S' && canvas[ur][uc] != 'E') {
            canvas[ur][uc] = '*';
        }
    }

    return canvas;
}

void printAsciiMap(const Maze& maze, const SolveResult& result, const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
    std::cout << "Legend: S=Start, E=End, *=Final Path, +=Explored Dead-End, .=Unvisited, #=Wall\n";

    int deadEndCount = 0;
    const auto canvas = renderAsciiSolution(maze, result);
    for (const auto& row : canvas) {
        std::cout << "  " << row << "\n";
        for (char ch : row) {
            if (ch == '+') {
                ++deadEndCount;
            }
        }
    }

    std::cout << "  Found: " << (result.found ? "YES" : "NO")
              << " | Steps: " << result.steps
              << " | Explored: " << result.exploredCount
              << " | Dead-end cells (+): " << deadEndCount << "\n";
    if (result.found) {
        std::cout << "  Directions (" << result.directions.size() << "): "
                  << result.directions << "\n";
        std::cout << "  Coordinates: ";
        for (std::size_t i = 0; i < result.path.size(); ++i) {
            if (i > 0) {
                std::cout << " -> ";
            }
            std::cout << "(" << result.path[i].row << "," << result.path[i].col << ")";
        }
        std::cout << "\n";
    }
}

void runDirectionComparisonTable(const std::string& label, const Maze& maze) {
    const auto orders = getPresetDirectionOrders();
    std::cout << "\n========================================================================\n";
    std::cout << " DIRECTION ORDER COMPARISON ON: " << label
              << " (" << maze.rows << "x" << maze.cols << ")\n";
    std::cout << " (Pure algorithm time averaged over 500 runs; file I/O & printing excluded)\n";
    std::cout << "========================================================================\n";
    std::cout << std::left
              << std::setw(16) << "Direction Order"
              << "| " << std::setw(10) << "Found?"
              << "| " << std::setw(10) << "Steps"
              << "| " << std::setw(15) << "Explored Cells"
              << "| " << std::setw(14) << "Time (us)"
              << "\n";
    std::cout << "----------------+-----------+-----------+----------------+--------------\n";

    for (const auto& ord : orders) {
        const SolveResult res = benchmarkPureDFS(maze, ord, 500);
        const PathValidationResult check = verifySolutionPath(maze, res);
        assert(check.valid && "DFS produced an invalid path!");

        std::cout << std::left
                  << std::setw(16) << directionOrderToString(ord)
                  << "| " << std::setw(10) << (res.found ? "YES" : "NO (-1)")
                  << "| " << std::setw(10) << res.steps
                  << "| " << std::setw(15) << res.exploredCount
                  << "| " << std::fixed << std::setprecision(3) << res.elapsedMicroseconds
                  << "\n";
    }
}

} // namespace

int main() {
    std::cout << "========================================================================\n";
    std::cout << " [MEMBER 3] DFS SOLVER & 4-DIRECTION ORDER ANALYSIS TEST SUITE\n";
    std::cout << "========================================================================\n\n";

    // 0. Kiểm tra phân biệt bản đồ lỗi dữ liệu (invalid.txt) với bản đồ không có lối ra (blocked.txt)
    {
        const MazeLoadResult inv = loadAndValidateMaze("data/standard/invalid.txt");
        assert(!inv.ok && inv.status == MazeStatus::MissingStart);
        std::cout << "[PASS] invalid.txt -> Rejected as INVALID DATA (" << inv.errorMessage << ")\n";
    }

    // 1. Chạy kiểm thử DFS mặc định (U-R-D-L) trên các bộ dữ liệu chuẩn & custom
    struct TestCaseInfo {
        std::string name;
        std::string path;
        bool expectFound;
    };

    const std::vector<TestCaseInfo> cases = {
        {"sample.txt",             "data/standard/sample.txt",             true},
        {"cycle.txt",              "data/standard/cycle.txt",              true},
        {"blocked.txt",            "data/standard/blocked.txt",            false},
        {"custom_multibranch.txt", "data/custom/custom_multibranch.txt",   true},
        {"maze10_0.txt",           "data/standard/maze10_0.txt",           true},
        {"maze30_0.txt",           "data/standard/maze30_0.txt",           true},
        {"maze50_0.txt",           "data/standard/maze50_0.txt",           true}
    };

    std::cout << "\n--------------------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(24) << "Dataset"
              << "| " << std::setw(8)  << "Size"
              << "| " << std::setw(9)  << "Found?"
              << "| " << std::setw(8)  << "Steps"
              << "| " << std::setw(10) << "Explored"
              << "| " << std::setw(10) << "Time (us)"
              << "| Path Check\n";
    std::cout << "------------------------+---------+----------+---------+-----------+-----------+-----------\n";

    for (const auto& tc : cases) {
        const MazeLoadResult loaded = loadAndValidateMaze(tc.path);
        if (!loaded.ok) {
            std::cerr << "[FAIL] Could not load " << tc.path << ": " << loaded.errorMessage << "\n";
            return 1;
        }

        const SolveResult res = benchmarkPureDFS(loaded.maze, kDefaultDirectionOrder, 500);
        const PathValidationResult check = verifySolutionPath(loaded.maze, res);

        assert(res.found == tc.expectFound);
        assert(check.valid);
        if (!tc.expectFound) {
            assert(res.steps == -1);
        }

        const std::string sizeStr =
            std::to_string(loaded.maze.rows) + "x" + std::to_string(loaded.maze.cols);

        std::cout << std::left
                  << std::setw(24) << tc.name
                  << "| " << std::setw(8)  << sizeStr
                  << "| " << std::setw(9)  << (res.found ? "YES" : "NO (-1)")
                  << "| " << std::setw(8)  << res.steps
                  << "| " << std::setw(10) << res.exploredCount
                  << "| " << std::setw(10) << std::fixed << std::setprecision(3) << res.elapsedMicroseconds
                  << "| PASS\n";
    }

    // 2. Thực nghiệm so sánh 4 thứ tự duyệt hướng trên custom_multibranch.txt, maze10_0, maze30_0, maze50_0
    const MazeLoadResult customLoaded = loadAndValidateMaze("data/custom/custom_multibranch.txt");
    const MazeLoadResult maze10Loaded = loadAndValidateMaze("data/standard/maze10_0.txt");
    const MazeLoadResult maze30Loaded = loadAndValidateMaze("data/standard/maze30_0.txt");
    const MazeLoadResult maze50Loaded = loadAndValidateMaze("data/standard/maze50_0.txt");
    assert(customLoaded.ok && maze10Loaded.ok && maze30Loaded.ok && maze50Loaded.ok);

    runDirectionComparisonTable("custom_multibranch.txt", customLoaded.maze);
    runDirectionComparisonTable("maze10_0.txt", maze10Loaded.maze);
    runDirectionComparisonTable("maze30_0.txt", maze30Loaded.maze);
    runDirectionComparisonTable("maze50_0.txt", maze50Loaded.maze);

    // 3. In minh họa ASCII bản đồ custom_multibranch.txt ở cả 4 thứ tự hướng để đối chiếu trực quan
    const auto orders = getPresetDirectionOrders();
    for (const auto& ord : orders) {
        const SolveResult res = solveDFS(customLoaded.maze, ord);
        printAsciiMap(
            customLoaded.maze,
            res,
            "custom_multibranch.txt with DFS Order [" + directionOrderToString(ord) + "]"
        );
    }

    std::cout << "\n[ALL DFS TESTS PASSED SUCCESSFULLY]\n";
    return 0;
}
