#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "astar_solver.h"
#include "benchmark.h"
#include "bfs_solver.h"
#include "dfs_solver.h"
#include "maze_io.h"
#include "maze_types.h"

// ============================================================================
// PHỤ TRÁCH TÍCH HỢP: Thành viên 1 (@maverik00-a) — nhánh feat/io-and-display
// ============================================================================

namespace {

// Mã thoát giúp phân biệt bản đồ sai dữ liệu với bản đồ không có lối ra
constexpr int kExitFound = 0;
constexpr int kExitUsage = 1;
constexpr int kExitInvalidMaze = 2;
constexpr int kExitNoPath = 3;

struct Options {
    std::string filePath;
    std::string algorithm = "all";  // bfs, dfs, astar, all, orders
    int progressEvery = 0;          // 0 = không in quá trình
    bool useColor = false;
};

void setUpConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // Để hiện đúng tiếng Việt
    const HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(console, &mode)) {
        SetConsoleMode(console, mode | 0x0004);  // Bật mã màu ANSI
    }
#endif
}

void printUsage() {
    std::cout << "Cách dùng:\n"
              << "  maze_app                       mở menu\n"
              << "  maze_app <tệp> [tùy chọn]      giải một mê cung\n"
              << "  maze_app --benchmark           chạy toàn bộ data/standard\n"
              << "Tùy chọn:\n"
              << "  --algo TÊN   bfs, dfs, astar, all (mặc định) hoặc orders (DFS với 4 thứ tự)\n"
              << "  --steps N    in quá trình tìm đường, cứ N ô đã xét in một lần\n"
              << "  --color      tô màu bản đồ\n"
              << "Mã thoát: 0 có lối ra, 1 sai tham số, 2 bản đồ sai dữ liệu, 3 không có lối ra.\n";
}

bool isKnownAlgorithm(const std::string& name) {
    return name == "bfs" || name == "dfs" || name == "astar" || name == "all" || name == "orders";
}

std::vector<SolveResult> solve(const Maze& maze, const std::string& algorithm) {
    if (algorithm == "orders") {
        return compareDFSDirectionOrders(maze);
    }
    std::vector<SolveResult> results;
    if (algorithm == "bfs" || algorithm == "all") {
        results.push_back(solveBFS(maze));
    }
    if (algorithm == "dfs" || algorithm == "all") {
        results.push_back(solveDFS(maze, kDefaultDirectionOrder));
    }
    if (algorithm == "astar" || algorithm == "all") {
        results.push_back(solveAStar(maze));
    }
    return results;
}

int runMaze(const Options& options) {
    const MazeLoadResult loaded = loadMazeFromFile(options.filePath);
    if (!loaded.ok) {
        std::cerr << "[LỖI] Bản đồ '" << options.filePath << "' sai dữ liệu:\n"
                  << loaded.errorMessage << "\n";
        return kExitInvalidMaze;
    }

    const Maze& maze = loaded.maze;
    std::cout << "Bản đồ " << maze.rows << " x " << maze.cols << " (" << options.filePath << ")\n";
    printGrid(maze.grid, options.useColor);

    const std::vector<SolveResult> results = solve(maze, options.algorithm);
    bool found = false;
    for (const SolveResult& result : results) {
        if (options.progressEvery > 0) {
            displaySearchProgress(maze, result, options.progressEvery, options.useColor);
        }
        displayMazeResult(maze, result, options.useColor);
        if (result.found) {
            found = true;
            const PathValidationResult check = validatePath(maze, result.path);
            // Bản khung của validatePath luôn trả về "[TODO...", đó không phải là đường đi sai
            const bool pending = check.message.compare(0, 5, "[TODO") == 0;
            const char* const verdict =
                pending ? "CHƯA KIỂM TRA" : (check.valid ? "HỢP LỆ" : "KHÔNG ĐẠT");
            std::cout << "Kiểm tra từng bước: " << verdict << " (" << check.message << ")\n";
        }
    }
    if (results.size() > 1) {
        displaySummary(results);
    }
    return found ? kExitFound : kExitNoPath;
}

bool parseArguments(int argc, char* argv[], Options& options) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--color") {
            options.useColor = true;
        } else if (arg == "--algo" && i + 1 < argc) {
            options.algorithm = argv[++i];
        } else if (arg == "--steps" && i + 1 < argc) {
            options.progressEvery = std::atoi(argv[++i]);
            if (options.progressEvery < 1) {
                return false;
            }
        } else if (arg.compare(0, 2, "--") != 0 && options.filePath.empty()) {
            options.filePath = arg;
        } else {
            return false;
        }
    }
    return !options.filePath.empty() && isKnownAlgorithm(options.algorithm);
}

void runBenchmark() {
    runFullBenchmark("data/standard", "data/standard/expected.csv");
}

// Hỏi một dòng; Enter thì giữ giá trị hiện tại. Trả về false khi hết dữ liệu nhập.
bool ask(const std::string& question, std::string& value) {
    std::cout << question << " [" << value << "]: ";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return false;
    }
    if (!line.empty()) {
        value = line;
    }
    return true;
}

int runMenu() {
    Options options;
    options.filePath = "data/standard/sample.txt";
    options.useColor = true;

    while (true) {
        std::cout << "\n========================================================\n"
                  << "  BTL CTDL & GT - ĐỀ TÀI 02: TÌM ĐƯỜNG ĐI TRONG MÊ CUNG\n"
                  << "========================================================\n"
                  << "Tệp đang chọn: " << options.filePath << "\n"
                  << "  1. Chọn tệp mê cung\n"
                  << "  2. Chạy BFS\n"
                  << "  3. Chạy DFS\n"
                  << "  4. Chạy A*\n"
                  << "  5. So sánh cả ba thuật toán\n"
                  << "  6. So sánh DFS với 4 thứ tự hướng\n"
                  << "  7. Xem từng giai đoạn tìm đường\n"
                  << "  8. Benchmark toàn bộ data/standard\n"
                  << "  0. Thoát\n"
                  << "Chọn: ";
        std::string choice;
        if (!std::getline(std::cin, choice) || choice == "0") {
            return kExitFound;
        }

        options.progressEvery = 0;
        if (choice == "1") {
            if (!ask("Đường dẫn tệp", options.filePath)) {
                return kExitFound;
            }
            continue;
        }
        if (choice == "2") {
            options.algorithm = "bfs";
        } else if (choice == "3") {
            options.algorithm = "dfs";
        } else if (choice == "4") {
            options.algorithm = "astar";
        } else if (choice == "5") {
            options.algorithm = "all";
        } else if (choice == "6") {
            options.algorithm = "orders";
        } else if (choice == "7") {
            std::string algorithm = "bfs";
            std::string every = "10";
            if (!ask("Thuật toán (bfs, dfs, astar)", algorithm) ||
                !ask("In sau mỗi mấy ô đã xét", every)) {
                return kExitFound;
            }
            options.progressEvery = std::atoi(every.c_str());
            if (!isKnownAlgorithm(algorithm) || options.progressEvery < 1) {
                std::cout << "Lựa chọn không hợp lệ.\n";
                continue;
            }
            options.algorithm = algorithm;
        } else if (choice == "8") {
            runBenchmark();
            continue;
        } else {
            std::cout << "Lựa chọn không hợp lệ.\n";
            continue;
        }
        runMaze(options);
    }
}

} // namespace

int main(int argc, char* argv[]) {
    setUpConsole();
    if (argc == 1) {
        return runMenu();
    }
    if (argc == 2 && std::string(argv[1]) == "--benchmark") {
        runBenchmark();
        return kExitFound;
    }

    Options options;
    if (!parseArguments(argc, argv, options)) {
        printUsage();
        return kExitUsage;
    }
    return runMaze(options);
}
