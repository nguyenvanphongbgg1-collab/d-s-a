#ifndef MAZE_IO_H
#define MAZE_IO_H

#include <string>
#include <vector>
#include "maze_types.h"

// ============================================================================
// PHỤ TRÁCH: Thành viên 1 (@maverik00-a) — nhánh feat/io-and-display
// ============================================================================

// Đọc kích thước (R C) và ma trận mê cung từ file, kiểm tra hợp lệ toàn diện:
// - Không mở được file / sai header R C
// - Số hàng hoặc số cột không khớp khai báo R C
// - Chứa ký tự lạ (chỉ cho phép '#', '.', 'S', 'E')
// - Thiếu hoặc thừa điểm bắt đầu 'S' / điểm kết thúc 'E' (phải có ĐÚNG 1 'S' và ĐÚNG 1 'E')
// Nếu file có nhiều lỗi: status là lỗi đầu tiên, errorMessage liệt kê mọi lỗi, mỗi lỗi một dòng.
MazeLoadResult loadMazeFromFile(const std::string& filePath);

// Bản đồ kết quả: '*' là đường đi cuối cùng, '+' là ô đã xét nhưng không thuộc đường đi.
// Lấy '+' từ exploredOrder chứ không từ visitedMask, vì BFS đánh dấu visitedMask ngay khi
// đưa ô vào hàng đợi. Nhờ vậy số ô được đánh dấu luôn khớp với exploredCount.
std::vector<std::string> renderMazeResult(const Maze& maze, const SolveResult& result);

// Các ngã rẽ (ô có từ 3 lối đi trở lên) theo thứ tự thuật toán đã xét.
std::vector<Point> exploredJunctions(const Maze& maze, const SolveResult& result);

// In một bản đồ; useColor = true thì tô màu các ký hiệu *, +, S, E.
void printGrid(const std::vector<std::string>& grid, bool useColor = false);

// Hiển thị kết quả lên màn hình: bản đồ, hướng đi (U/R/D/L), tọa độ, số bước, số ô đã xét
// và các ngã rẽ. Phân biệt rõ trường hợp bản đồ hợp lệ nhưng không có lối ra (-1).
void displayMazeResult(const Maze& maze, const SolveResult& result, bool useColor = false);

// Phát lại quá trình tìm đường: cứ thêm `every` ô đã xét thì in bản đồ một lần.
void displaySearchProgress(const Maze& maze, const SolveResult& result, int every,
                           bool useColor = false);

// Bảng so sánh số bước và số ô đã xét của nhiều kết quả trên cùng một bản đồ.
void displaySummary(const std::vector<SolveResult>& results);

#endif // MAZE_IO_H
