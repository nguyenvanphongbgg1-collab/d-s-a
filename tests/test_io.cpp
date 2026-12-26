// Kiểm thử đọc file, kiểm tra lỗi và hiển thị (TV1).
// Chạy từ thư mục gốc của dự án: make test_io
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "dfs_solver.h"
#include "maze_io.h"

namespace {

int passed = 0;
int failed = 0;

void check(const std::string& name, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
    ++(ok ? passed : failed);
}

MazeLoadResult loadText(const std::string& text) {
    const std::string path = "build/test_io_tmp.txt";
    {
        std::ofstream out(path, std::ios::binary);
        out << text;
    }
    const MazeLoadResult result = loadMazeFromFile(path);
    std::remove(path.c_str());
    return result;
}

// Đúng mã lỗi, đúng một thông báo có chứa cụm từ mong đợi, và không trả về bản đồ sai
void checkError(const std::string& name, const MazeLoadResult& result, MazeStatus status,
                const std::string& expected) {
    const bool ok = !result.ok && result.status == status &&
                    result.errorMessage.find(expected) != std::string::npos &&
                    result.errorMessage.find('\n') == std::string::npos && result.maze.rows == 0;
    check(name, ok);
    if (!ok) {
        std::cout << "       nhận: " << result.errorMessage << "\n";
    }
}

std::string captureDisplay(const Maze& maze, const SolveResult& result) {
    std::ostringstream captured;
    std::streambuf* const original = std::cout.rdbuf(captured.rdbuf());
    displayMazeResult(maze, result);
    std::cout.rdbuf(original);
    return captured.str();
}

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

void testValidFiles() {
    const MazeLoadResult sample = loadMazeFromFile("data/standard/sample.txt");
    check("sample.txt đọc được, đúng 3 x 4",
          sample.ok && sample.status == MazeStatus::Valid && sample.maze.rows == 3 &&
              sample.maze.cols == 4);
    check("sample.txt đúng vị trí S và E",
          sample.maze.start == Point{0, 0} && sample.maze.end == Point{2, 3});

    std::ifstream csv("data/standard/expected.csv");
    std::string line;
    std::getline(csv, line);  // bỏ dòng tiêu đề
    int total = 0;
    int valid = 0;
    while (std::getline(csv, line)) {
        const std::string name = line.substr(0, line.find(','));
        ++total;
        valid += loadMazeFromFile("data/standard/" + name + ".txt").ok ? 1 : 0;
    }
    check("13 bản đồ trong expected.csv đều hợp lệ", total == 13 && valid == 13);
    check("custom_multibranch.txt hợp lệ",
          loadMazeFromFile("data/custom/custom_multibranch.txt").ok);

    check("File Windows (CRLF)", loadText("1 3\r\nS.E\r\n").ok);
    check("File UTF-8 có BOM", loadText("\xEF\xBB\xBF" "1 3\nS.E\n").ok);
    check("Dòng trống cuối file được bỏ qua", loadText("1 3\nS.E\n\n\n").ok);
    check("Thiếu xuống dòng cuối file", loadText("1 3\nS.E").ok);
}

void testInvalidFiles() {
    const std::string custom = "data/custom/";
    checkError("invalid.txt: thiếu S", loadMazeFromFile("data/standard/invalid.txt"),
               MazeStatus::MissingStart, "Thiếu điểm xuất phát S");
    checkError("loi_hai_diem_S.txt", loadMazeFromFile(custom + "loi_hai_diem_S.txt"),
               MazeStatus::MultipleStarts, "Có 2 điểm xuất phát S tại (1, 1), (3, 4)");
    checkError("loi_ky_tu_la.txt", loadMazeFromFile(custom + "loi_ky_tu_la.txt"),
               MazeStatus::InvalidCharacter, "Ký tự lạ '@' tại ô (2, 3)");
    checkError("loi_thieu_cot.txt", loadMazeFromFile(custom + "loi_thieu_cot.txt"),
               MazeStatus::DimensionMismatch, "Hàng 2 có 4 ký tự, khai báo là 5");
    checkError("loi_thieu_dich.txt", loadMazeFromFile(custom + "loi_thieu_dich.txt"),
               MazeStatus::MissingEnd, "Thiếu đích E");
    checkError("File không tồn tại", loadMazeFromFile("khong_ton_tai.txt"),
               MazeStatus::FileOpenError, "Không mở được tệp");

    const std::string header = "Dòng đầu phải là";
    checkError("File rỗng", loadText(""), MazeStatus::InvalidHeader, header);
    checkError("Dòng đầu không phải số", loadText("abc\nS.E\n"), MazeStatus::InvalidHeader, header);
    checkError("Dòng đầu thừa số", loadText("1 3 5\nS.E\n"), MazeStatus::InvalidHeader, header);
    checkError("Kích thước âm", loadText("-1 3\nS.E\n"), MazeStatus::InvalidHeader, header);
    checkError("Kích thước vượt int", loadText("99999999999 3\nS.E\n"), MazeStatus::InvalidHeader,
               header);
    checkError("Hai E", loadText("1 4\nSE.E\n"), MazeStatus::MultipleEnds, "Có 2 đích E");
    checkError("Hàng quá dài", loadText("1 3\nS..E\n"), MazeStatus::DimensionMismatch,
               "Hàng 1 có 4 ký tự");
    checkError("Thiếu hàng", loadText("3 3\nS..\n..E\n"), MazeStatus::DimensionMismatch,
               "Bản đồ có 2 hàng, khai báo là 3");
    checkError("Thừa hàng", loadText("1 3\nS.E\n...\n"), MazeStatus::DimensionMismatch,
               "Bản đồ có 2 hàng, khai báo là 1");
    checkError("Dòng trống giữa bản đồ", loadText("3 3\nS..\n\n..E\n"),
               MazeStatus::DimensionMismatch, "Hàng 2 có 0 ký tự");
    checkError("Khoảng trắng trong hàng", loadText("1 3\nS E\n"), MazeStatus::InvalidCharacter,
               "khoảng trắng tại ô (1, 2)");
    checkError("Chữ có dấu tính là một ký tự", loadText("1 3\nSđE\n"),
               MazeStatus::InvalidCharacter, "'đ' tại ô (1, 2)");

    const MazeLoadResult many = loadText("2 3\nS@.\n..\n");
    check("Nhiều lỗi: status là lỗi đầu, errorMessage có đủ 3 dòng",
          many.status == MazeStatus::InvalidCharacter &&
              contains(many.errorMessage, "'@'") && contains(many.errorMessage, "Hàng 2") &&
              contains(many.errorMessage, "Thiếu đích E"));
}

void testDisplay() {
    const Maze maze = loadMazeFromFile("data/standard/sample.txt").maze;
    SolveResult result;
    result.algorithmName = "Thử";
    result.found = true;
    result.steps = 5;
    result.directions = "RRDRD";
    result.exploredOrder = {{0, 0}, {1, 0}, {0, 1}, {2, 0}, {0, 2}, {1, 2}, {1, 3}, {2, 3}};
    result.exploredCount = 8;
    result.path = {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 3}};

    const std::vector<std::string> expected = {"S**#", "+#**", "+..E"};
    check("Phân biệt * và +, giữ nguyên S, E, #", renderMazeResult(maze, result) == expected);

    const std::vector<Point> junctions = exploredJunctions(maze, result);
    check("Nhận ra ngã rẽ (2, 3)", junctions.size() == 1 && junctions[0] == Point{1, 2});

    const std::string text = captureDisplay(maze, result);
    check("In số bước, hướng, tọa độ, số ô đã xét",
          contains(text, "Số bước: 5") && contains(text, "RRDRD") &&
              contains(text, "(1, 1) -> (1, 2)") && contains(text, "Số ô đã xét: 8, trong đó 2"));

    // Chạy cùng DFS thật của TV3
    const SolveResult dfs = solveDFS(maze);
    int marked = 2;  // S và E đã xét nhưng giữ nguyên ký hiệu
    for (const std::string& row : renderMazeResult(maze, dfs)) {
        for (const char ch : row) {
            marked += (ch == '*' || ch == '+') ? 1 : 0;
        }
    }
    check("Số ô được đánh dấu khớp exploredCount của DFS", dfs.found && marked == dfs.exploredCount);

    for (const char* const file : {"data/standard/blocked.txt", "data/custom/khong_loi_ra.txt"}) {
        const MazeLoadResult closed = loadMazeFromFile(file);
        check(std::string(file) + ": hợp lệ nhưng không có lối ra",
              closed.ok && contains(captureDisplay(closed.maze, solveDFS(closed.maze)),
                                    "KHÔNG CÓ LỐI RA"));
    }

    SolveResult notRun;
    notRun.algorithmName = "Chưa cài đặt";
    check("Thuật toán chưa cài đặt không bị báo nhầm là không có lối ra",
          !contains(captureDisplay(maze, notRun), "KHÔNG CÓ LỐI RA"));
}

} // namespace

int main() {
    testValidFiles();
    testInvalidFiles();
    testDisplay();
    std::cout << "\nĐạt " << passed << ", hỏng " << failed << ".\n";
    return failed == 0 ? 0 : 1;
}
