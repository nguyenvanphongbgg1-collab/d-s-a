#include "maze_io.h"

#include <iostream>

// ============================================================================
// PHỤ TRÁCH: Thành viên 1 (@maverik00-a) — nhánh feat/io-and-display
// ============================================================================

MazeLoadResult loadMazeFromFile(const std::string& filePath) {
    MazeLoadResult result;
    result.ok = false;
    result.status = MazeStatus::FileOpenError;
    result.errorMessage = "[TODO - TV1] Chua cai dat loadMazeFromFile cho: " + filePath;

    // TODO (TV1):
    // 1. Mở file bằng std::ifstream, kiểm tra mở thành công (FileOpenError).
    // 2. Đọc dòng đầu gồm R và C, kiểm tra R > 0, C > 0 (InvalidHeader).
    // 3. Đọc từng dòng lưới (nhớ loại bỏ '\r' nếu file dùng CRLF của Windows).
    // 4. Kiểm tra đủ R dòng và mỗi dòng đủ C ký tự (DimensionMismatch).
    // 5. Duyệt từng ký tự: chỉ chấp nhận '#', '.', 'S', 'E' (InvalidCharacter).
    // 6. Đếm số lượng 'S' và 'E', lưu tọa độ maze.start và maze.end.
    //    Nếu thiếu/thừa 'S' hoặc 'E' thì gán status và errorMessage tương ứng.
    // 7. Nếu hợp lệ hoàn toàn: đặt result.ok = true, result.status = MazeStatus::Valid.

    return result;
}

void displayMazeResult(const Maze& maze, const SolveResult& result) {
    (void)maze;

    // TODO (TV1):
    // 1. In tên thuật toán (result.algorithmName).
    // 2. Nếu !result.found: thông báo rõ bản đồ hợp lệ nhưng không có lối ra (steps = -1),
    //    in tổng số ô đã xét (result.exploredCount) và bản đồ với các ô đã khảo sát đánh dấu '+'.
    // 3. Nếu result.found:
    //    - Tạo bản sao canvas = maze.grid.
    //    - Đánh dấu '+' cho mọi ô có result.visitedMask[r][c] == true và canvas[r][c] == '.'.
    //    - Ghi đè '*' cho các ô thuộc result.path (giữ nguyên 'S' và 'E').
    //    - In bản đồ kèm chú thích ký hiệu, dãy hướng (result.directions), dãy tọa độ,
    //      số bước (result.steps) và số ô đã xét (result.exploredCount).

    std::cout << "[TODO - TV1] Chua cai dat displayMazeResult cho: "
              << result.algorithmName << "\n";
}
