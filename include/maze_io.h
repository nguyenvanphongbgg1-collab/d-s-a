#ifndef MAZE_IO_H
#define MAZE_IO_H

#include <string>
#include "maze_types.h"

// ============================================================================
// PHỤ TRÁCH: Thành viên 1 (@maverik00-a) — nhánh feat/io-and-display
// ============================================================================

// Đọc kích thước (R C) và ma trận mê cung từ file, kiểm tra hợp lệ toàn diện:
// - Không mở được file / sai header R C
// - Số hàng hoặc số cột không khớp khai báo R C
// - Chứa ký tự lạ (chỉ cho phép '#', '.', 'S', 'E')
// - Thiếu hoặc thừa điểm bắt đầu 'S' / điểm kết thúc 'E' (phải có ĐÚNG 1 'S' và ĐÚNG 1 'E')
MazeLoadResult loadMazeFromFile(const std::string& filePath);

// Hiển thị bản đồ kết quả lên màn hình:
// - Giữ nguyên 'S' và 'E'
// - Đánh dấu đường đi cuối cùng bằng '*'
// - Phân biệt rõ ô đã khảo sát nhưng là ngõ cụt (visitedMask == true, không thuộc path) bằng '+'
// - In dãy tọa độ hoặc chuỗi hướng (U/D/L/R), số bước (steps) và số ô đã xét (exploredCount)
// - Phân biệt rõ trường hợp không có lối ra (-1)
void displayMazeResult(const Maze& maze, const SolveResult& result);

#endif // MAZE_IO_H
