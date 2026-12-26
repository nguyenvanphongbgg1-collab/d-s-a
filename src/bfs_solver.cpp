#include "bfs_solver.h"

#include <algorithm>
#include <queue>
#include <vector>

//khanhchi


//Khởi tạo và kiển tra dữ liệu đầu vào
SolveResult solveBFS(const Maze& maze) {
    //result lưu kết quả và trả về hàm
    SolveResult result;
    //tên thuật toán BFS 
    result.algorithmName = "BFS";
    //mặc định chưa tìm được đường
    result.found = false;
    //đặt bước đầu =-1 tránh nhầm ) điểm bắt đầu trùng kết thúc
    result.steps = -1;
    //số lượng ô duyệt  =0 
    result.exploredCount = 0;


    if (maze.rows <= 0 || maze.cols <= 0 ||
        static_cast<int>(maze.grid.size()) != maze.rows)
        //số lượng dòng thực tế có trong bảng maze.grid
        // không khớp với con số ghi ở maze.rows
        {
        return result;
    }

    const auto rows = static_cast<std::size_t>(maze.rows);
    const auto cols = static_cast<std::size_t>(maze.cols);
    //auto : bảo trình ép kiểu std::size_t

    // Tránh truy cập ngoài giới hạn nếu Maze được tạo thủ công không hợp lệ.
    for (const std::string& row : maze.grid) {
        if (row.size() != cols) {
            return result;
        }
    }

    //rows x cols = kích thước mê cung
    //gtri false để chưa đi qua ô nào
    //asign : xóa sạch dữ liệu cũ và gán lạ toàn bộ gtri mới 
    result.visitedMask.assign(rows, std::vector<bool>(cols, false));

    //ktra đường đi
    
    if (!maze.isWalkable(maze.start.row, maze.start.col) ||
        !maze.isWalkable(maze.end.row, maze.end.col)) {
        return result;
    }

    // parent lưu ô đứng trước; moveTaken lưu hướng từ parent tới ô hiện tại.

    //tọa độ giả chưa có cha
    const Point noParent{-1, -1};
    //parent =kích thước rows x cols
    //noParent: khi BFS đi từ ô A sang ô B, ta sẽ ghi parent[B] = A để lát nữa lần ngược tìm lại đường đi.
    std::vector<std::vector<Point>> parent(rows, std::vector<Point>(cols, noParent));
    //moveTaken:('U', 'R', 'D', 'L') kí tự hướng
    std::vector<std::vector<char>> moveTaken(rows, std::vector<char>(cols, '\0'));
    //frontier hàng đợi queue (FIFO)
    std::queue<Point> frontier;

    //đánh dấu để kh qlai ô đã thăm
    const auto startRow = static_cast<std::size_t>(maze.start.row);
    const auto startCol = static_cast<std::size_t>(maze.start.col);
    result.visitedMask[startRow][startCol] = true;
    frontier.push(maze.start);

    while (!frontier.empty()) {
        const Point current = frontier.front();
        //frontier.front(): xem ô đã xếp đầu hàng
        frontier.pop();
        //frontier.pop(): lấy ra khỏi làm đợi

        result.exploredOrder.push_back(current);
        ++result.exploredCount;
        //current vào danh sách thứ tự đã duyệt (exploredOrder)
        //tăng bộ đếm exploredCount lên 1

        if (current == maze.end) {
            result.found = true;
            break;
        }// bật cờ là thoát khỏi vòng lặp

        // Duyệt đúng thứ tự U, R, D, L để kết quả ổn định khi có nhiều đường ngắn nhất.
        //kDefaultDirectionOrder= (U, R, D, L)
        //directionDeltaRow và directionDeltaCol trả về độ lệch (Δdòng, Δcột)
        //Lên (U): (-1, 0) → dòng giảm 1, cột giữ nguyên
        //Phải (R): (0, +1) → dòng giữ nguyên, cột tăng 1
        //Xuống (D): (+1, 0) → dòng tăng 1, cột giữ nguyên
        //Trái (L): (0, -1) → dòng giữ nguyên, cột giảm 1
        for (const Direction direction : kDefaultDirectionOrder) {
            const int nextRow = current.row + directionDeltaRow(direction);
            const int nextCol = current.col + directionDeltaCol(direction);

            if (!maze.isWalkable(nextRow, nextCol)) {
                continue;
            }

            const auto r = static_cast<std::size_t>(nextRow);
            const auto c = static_cast<std::size_t>(nextCol);
            if (result.visitedMask[r][c]) {
                continue;
            }

            // Đánh dấu ngay lúc enqueue để mỗi ô chỉ vào queue một lần.
            result.visitedMask[r][c] = true;
            parent[r][c] = current;
            moveTaken[r][c] = directionToChar(direction);
            frontier.push(Point{nextRow, nextCol});
        }
    }

    if (result.found) {
        Point current = maze.end;
        while (current != maze.start) {
            result.path.push_back(current);
            const auto r = static_cast<std::size_t>(current.row);
            const auto c = static_cast<std::size_t>(current.col);
            result.directions.push_back(moveTaken[r][c]);
            current = parent[r][c];
        }
        result.path.push_back(maze.start);

        std::reverse(result.path.begin(), result.path.end());
        std::reverse(result.directions.begin(), result.directions.end());
        result.steps = static_cast<int>(result.path.size()) - 1;
    }

    return result;
}
