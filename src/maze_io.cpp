#include "maze_io.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

// ============================================================================
// PHỤ TRÁCH: Thành viên 1 (@maverik00-a) — nhánh feat/io-and-display
// ============================================================================

namespace {

// Byte nối tiếp của một ký tự UTF-8 nhiều byte (ví dụ chữ có dấu)
bool isContinuationByte(char ch) {
    return (static_cast<unsigned char>(ch) & 0xC0) == 0x80;
}

// Số ký tự người dùng nhìn thấy, không phải số byte
int displayLength(const std::string& text) {
    int count = 0;
    for (char ch : text) {
        if (!isContinuationByte(ch)) {
            ++count;
        }
    }
    return count;
}

std::string padRight(const std::string& text, int width) {
    const int missing = width - displayLength(text);
    return missing > 0 ? text + std::string(static_cast<std::size_t>(missing), ' ') : text;
}

bool isBlank(const std::string& line) {
    return line.find_first_not_of(" \t") == std::string::npos;
}

// Đọc một dòng và bỏ '\r' ở cuối (file tạo trên Windows)
bool readLine(std::istream& in, std::string& line) {
    if (!std::getline(in, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return true;
}

// Trong mã nguồn tọa độ tính từ 0; khi in cho người dùng thì đếm từ 1
std::string pointToText(const Point& p) {
    return "(" + std::to_string(p.row + 1) + ", " + std::to_string(p.col + 1) + ")";
}

std::string pointsToText(const std::vector<Point>& points, const std::string& separator) {
    std::string text;
    for (std::size_t i = 0; i < points.size(); ++i) {
        text += (i > 0 ? separator : "") + pointToText(points[i]);
    }
    return text;
}

std::string describeChar(const std::string& line, std::size_t pos) {
    const auto first = static_cast<unsigned char>(line[pos]);
    if (first == ' ') {
        return "khoảng trắng";
    }
    if (first == '\t') {
        return "dấu tab";
    }
    if (first < 0x20 || first == 0x7F) {
        char code[8];
        std::snprintf(code, sizeof code, "0x%02X", static_cast<unsigned>(first));
        return std::string("ký tự điều khiển ") + code;
    }
    std::size_t end = pos + 1;
    while (end < line.size() && isContinuationByte(line[end])) {
        ++end;
    }
    return "'" + line.substr(pos, end - pos) + "'";
}

// Ghi thêm một lỗi: status giữ lỗi đầu tiên, errorMessage nối mọi lỗi
void addError(MazeLoadResult& result, MazeStatus status, const std::string& message) {
    if (result.status == MazeStatus::Valid) {
        result.status = status;
    } else {
        result.errorMessage += "\n";
    }
    result.errorMessage += message;
}

// Dòng đầu phải có đúng hai số nguyên dương
bool parseHeader(const std::string& line, int& rows, int& cols) {
    std::istringstream in(line);
    std::string extra;
    return (in >> rows >> cols) && !(in >> extra) && rows > 0 && cols > 0;
}

// Kiểm tra độ dài và từng ký tự của một hàng, ghi lại vị trí các điểm S, E
void checkRow(const std::string& line, int row, std::vector<Point>& starts,
              std::vector<Point>& ends, MazeLoadResult& result) {
    const int length = displayLength(line);
    if (length != result.maze.cols) {
        addError(result, MazeStatus::DimensionMismatch,
                 "Hàng " + std::to_string(row + 1) + " có " + std::to_string(length) +
                     " ký tự, khai báo là " + std::to_string(result.maze.cols) + ".");
    }
    int col = -1;
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (isContinuationByte(line[i])) {
            continue;
        }
        const Point here{row, ++col};
        const char ch = line[i];
        if (ch == 'S') {
            starts.push_back(here);
        } else if (ch == 'E') {
            ends.push_back(here);
        } else if (ch != '#' && ch != '.') {
            addError(result, MazeStatus::InvalidCharacter,
                     "Ký tự lạ " + describeChar(line, i) + " tại ô " + pointToText(here) +
                         ". Chỉ dùng S, E, # và dấu chấm.");
        }
    }
}

// Mỗi bản đồ phải có đúng một S và đúng một E
void checkSingle(const std::vector<Point>& found, const std::string& name, MazeStatus missing,
                 MazeStatus multiple, MazeLoadResult& result) {
    if (found.empty()) {
        addError(result, missing, "Thiếu " + name + ".");
    } else if (found.size() > 1) {
        addError(result, multiple,
                 "Có " + std::to_string(found.size()) + " " + name + " tại " +
                     pointsToText(found, ", ") + ". Chỉ được có một.");
    }
}

// Đọc phần lưới. Dòng trống ở cuối file được bỏ qua; dòng trống nằm giữa vẫn là một hàng sai.
void readGrid(std::istream& in, std::vector<Point>& starts, std::vector<Point>& ends,
              MazeLoadResult& result) {
    std::string line;
    int rowCount = 0;
    int pendingBlank = 0;

    const auto addRow = [&](const std::string& row) {
        if (rowCount < result.maze.rows) {
            checkRow(row, rowCount, starts, ends, result);
            result.maze.grid.push_back(row);
        }
        ++rowCount;
    };

    while (readLine(in, line)) {
        if (isBlank(line)) {
            ++pendingBlank;
            continue;
        }
        for (; pendingBlank > 0; --pendingBlank) {
            addRow("");
        }
        addRow(line);
    }

    if (rowCount != result.maze.rows) {
        addError(result, MazeStatus::DimensionMismatch,
                 "Bản đồ có " + std::to_string(rowCount) + " hàng, khai báo là " +
                     std::to_string(result.maze.rows) + ".");
    }
}

} // namespace

MazeLoadResult loadMazeFromFile(const std::string& filePath) {
    MazeLoadResult result;

    std::ifstream in(filePath);
    if (!in) {
        addError(result, MazeStatus::FileOpenError, "Không mở được tệp \"" + filePath + "\".");
        return result;
    }

    std::string header;
    readLine(in, header);
    // Notepad có thể thêm dấu BOM vào đầu file UTF-8
    if (header.compare(0, 3, "\xEF\xBB\xBF") == 0) {
        header.erase(0, 3);
    }
    if (!parseHeader(header, result.maze.rows, result.maze.cols)) {
        // Không biết kích thước thì không kiểm tra tiếp được
        addError(result, MazeStatus::InvalidHeader,
                 "Dòng đầu phải là hai số nguyên dương \"R C\", nhưng đọc được \"" + header +
                     "\".");
        result.maze = Maze{};
        return result;
    }

    std::vector<Point> starts;
    std::vector<Point> ends;
    readGrid(in, starts, ends, result);
    checkSingle(starts, "điểm xuất phát S", MazeStatus::MissingStart, MazeStatus::MultipleStarts,
                result);
    checkSingle(ends, "đích E", MazeStatus::MissingEnd, MazeStatus::MultipleEnds, result);

    if (result.status != MazeStatus::Valid) {
        result.maze = Maze{};  // Không để lộ bản đồ sai cho thuật toán dùng nhầm
        return result;
    }
    result.maze.start = starts.front();
    result.maze.end = ends.front();
    result.ok = true;
    return result;
}

std::vector<std::string> renderMazeResult(const Maze& maze, const SolveResult& result) {
    std::vector<std::string> canvas = maze.grid;
    const auto mark = [&](const std::vector<Point>& points, char symbol) {
        for (const Point& p : points) {
            char& cell = canvas[static_cast<std::size_t>(p.row)][static_cast<std::size_t>(p.col)];
            if (cell != 'S' && cell != 'E') {
                cell = symbol;
            }
        }
    };
    mark(result.exploredOrder, '+');
    mark(result.path, '*');  // Đè lên '+' ở những ô thuộc đường đi
    return canvas;
}

std::vector<Point> exploredJunctions(const Maze& maze, const SolveResult& result) {
    std::vector<Point> junctions;
    for (const Point& p : result.exploredOrder) {
        int exits = 0;
        for (const Direction dir : kDefaultDirectionOrder) {
            if (maze.isWalkable(p.row + directionDeltaRow(dir), p.col + directionDeltaCol(dir))) {
                ++exits;
            }
        }
        if (exits >= 3) {
            junctions.push_back(p);
        }
    }
    return junctions;
}

void printGrid(const std::vector<std::string>& grid, bool useColor) {
    for (const std::string& row : grid) {
        std::cout << "  ";
        for (const char ch : row) {
            const char* color = nullptr;
            if (useColor) {
                if (ch == '*') {
                    color = "\033[1;32m";  // xanh lá
                } else if (ch == '+') {
                    color = "\033[33m";    // vàng
                } else if (ch == 'S' || ch == 'E') {
                    color = "\033[1;36m";  // xanh lơ
                }
            }
            if (color != nullptr) {
                std::cout << color << ch << "\033[0m";
            } else {
                std::cout << ch;
            }
        }
        std::cout << "\n";
    }
}

void displayMazeResult(const Maze& maze, const SolveResult& result, bool useColor) {
    std::cout << "\n=== " << result.algorithmName << " ===\n";
    // S luôn đi vào được, nên thuật toán đã chạy thật phải xét ít nhất một ô
    if (result.exploredCount == 0) {
        std::cout << "Thuật toán chưa xét ô nào (có thể chưa được cài đặt).\n";
        return;
    }

    printGrid(renderMazeResult(maze, result), useColor);
    std::cout << "Chú thích: * đường đi cuối cùng, + đã xét nhưng không thuộc đường đi\n";

    if (result.found) {
        std::cout << "Số bước: " << result.steps << " (đường đi qua " << result.path.size()
                  << " ô, tính cả S và E)\n"
                  << "Hướng đi (U lên, R phải, D xuống, L trái): " << result.directions << "\n"
                  << "Tọa độ (hàng, cột), đếm từ 1: " << pointsToText(result.path, " -> ") << "\n";
    } else {
        std::cout << "Bản đồ hợp lệ nhưng KHÔNG CÓ LỐI RA từ S đến E (số bước = -1).\n";
    }

    std::cout << "Số ô đã xét: " << result.exploredCount;
    if (result.found) {
        std::cout << ", trong đó " << result.exploredCount - static_cast<int>(result.path.size())
                  << " ô không thuộc đường đi";
    }
    std::cout << "\n";

    const std::vector<Point> junctions = exploredJunctions(maze, result);
    std::cout << "Ngã rẽ đã xét (" << junctions.size() << "): "
              << (junctions.empty() ? "không có" : pointsToText(junctions, ", ")) << "\n";
}

void displaySearchProgress(const Maze& maze, const SolveResult& result, int every,
                           bool useColor) {
    if (every < 1) {
        return;
    }
    const std::size_t total = result.exploredOrder.size();
    std::cout << "\n--- Quá trình " << result.algorithmName << " ---\n";

    SolveResult partial;  // Khung hình chỉ có '+', chưa có đường đi
    for (std::size_t i = 0; i < total; ++i) {
        partial.exploredOrder.push_back(result.exploredOrder[i]);
        const std::size_t count = i + 1;
        if (count % static_cast<std::size_t>(every) == 0 || count == total) {
            std::cout << "Đã xét " << count << "/" << total << " ô, ô mới nhất "
                      << pointToText(result.exploredOrder[i]) << "\n";
            printGrid(renderMazeResult(maze, partial), useColor);
        }
    }
}

void displaySummary(const std::vector<SolveResult>& results) {
    std::cout << "\n=== So sánh ===\n"
              << padRight("Thuật toán", 20) << padRight("Lối ra", 12) << padRight("Số bước", 10)
              << "Số ô đã xét\n";
    for (const SolveResult& r : results) {
        const std::string status = r.exploredCount == 0 ? "chưa chạy" : (r.found ? "có" : "không");
        std::cout << padRight(r.algorithmName, 20) << padRight(status, 12)
                  << padRight(std::to_string(r.steps), 10) << r.exploredCount << "\n";
    }
}
