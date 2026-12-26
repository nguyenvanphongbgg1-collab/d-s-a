# BTL Cấu trúc dữ liệu & Giải thuật — Đề tài 02: Tìm đường đi trong mê cung (`02_Maze`)

Dự án C++17 cài đặt và so sánh 3 thuật toán tìm đường trên lưới mê cung 4 hướng:
- **BFS** (Tìm kiếm theo chiều rộng — đảm bảo đường đi ngắn nhất)
- **DFS** (Tìm kiếm theo chiều sâu khử đệ quy bằng `std::stack` — hỗ trợ phân tích thứ tự duyệt 4 hướng)
- **A\*** (Cải tiến sử dụng heuristic khoảng cách Manhattan — đảm bảo tối ưu và giảm số ô khảo sát) kèm hàm kiểm chứng từng bước đường đi `validatePath()`.

---

## 1. Cấu trúc thư mục

```text
d-s-a/
├── include/
│   ├── maze_types.h       # Struct & interface chung cho cả 4 thành viên (KHÔNG tự ý đổi chữ ký)
│   ├── maze_io.h          # [TV1] Đọc file, kiểm tra hợp lệ, hiển thị bản đồ (* và +)
│   ├── bfs_solver.h       # [TV2] Thuật toán BFS
│   ├── benchmark.h        # [TV2] Đo thời gian thuần thuật toán (chrono) & đối chiếu expected.csv
│   ├── dfs_solver.h       # [TV3] Thuật toán DFS (std::stack) & so sánh 4 hướng [ĐÃ HOÀN THÀNH]
│   └── astar_solver.h     # [TV4] Thuật toán A* (Manhattan) & hàm validatePath()
├── src/
│   ├── main.cpp           # [TV1] Menu / CLI điều phối chương trình
│   ├── maze_io.cpp        # [TV1]
│   ├── bfs_solver.cpp     # [TV2]
│   ├── benchmark.cpp      # [TV2]
│   ├── dfs_solver.cpp     # [TV3] [ĐÃ HOÀN THÀNH]
│   └── astar_solver.cpp   # [TV4]
├── data/
│   ├── standard/          # Bộ dữ liệu chuẩn 02_Maze + expected.csv
│   └── custom/            # Các test case nhóm tự xây dựng (custom_multibranch.txt, ...)
├── tests/
│   ├── test_dfs.cpp       # [TV3] Bộ kiểm thử & benchmark DFS [ĐÃ HOÀN THÀNH]
│   └── test_io.cpp        # [TV1] Kiểm thử đọc file, báo lỗi và hiển thị [ĐÃ HOÀN THÀNH]
├── Makefile               # Biên dịch nhanh toàn bộ dự án
└── README.md
```

---

## 2. Phân công thành viên & Nhánh GitHub

| Thành viên | GitHub | Nhánh phụ trách | File code chính | Trạng thái |
| :--- | :--- | :--- | :--- | :---: |
| **TV1** | `@maverik00-a` | `feat/io-and-display` | `maze_io.h/.cpp`, `main.cpp`, `test_io.cpp`, `loi_*.txt`, `khong_loi_ra.txt` | **Hoàn thành** |
| **TV2** | `@vuongkhanhchi1401-web` | `feat/bfs-and-benchmark` | `bfs_solver.h/.cpp`, `benchmark.h/.cpp` | Đang chờ |
| **TV3** | `@nguyenvanphongbgg1-collab` | `feat/dfs-and-order-analysis` | `maze_types.h`, `dfs_solver.h/.cpp`, `test_dfs.cpp`, `custom_multibranch.txt` | **Hoàn thành** |
| **TV4** | `@viethung0829-ai` | `feat/astar-and-validator` | `astar_solver.h/.cpp` | Đang chờ |

> **Deadline nộp code (Pull Request vào `main`):** Tối ngày **27/12/2026**.

---

## 3. Hướng dẫn biên dịch & chạy

### Trên Windows (MinGW `g++`)
```powershell
# Biên dịch chương trình chính
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude src/main.cpp src/maze_io.cpp src/bfs_solver.cpp src/dfs_solver.cpp src/astar_solver.cpp src/benchmark.cpp -o build/maze_app.exe
.\build\maze_app.exe data/standard/sample.txt

# Biên dịch & chạy bộ test độc lập của TV3 (DFS + 4 thứ tự hướng)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude src/dfs_solver.cpp tests/test_dfs.cpp -o build/test_dfs.exe
.\build\test_dfs.exe

# Biên dịch & chạy bộ test của TV1 (đọc file, báo lỗi, hiển thị)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude src/maze_io.cpp src/dfs_solver.cpp tests/test_io.cpp -o build/test_io.exe
.\build\test_io.exe
```

### Trên Linux / macOS / MSYS2 (có `make`)
```bash
make            # Biên dịch build/maze_app
make test_dfs   # Biên dịch và chạy kiểm thử DFS
make test_io    # Biên dịch và chạy kiểm thử đọc file, hiển thị
```

### Tham số của `maze_app`
```bash
./build/maze_app                                        # Menu
./build/maze_app data/standard/sample.txt               # Chạy cả 3 thuật toán
./build/maze_app data/standard/maze10_0.txt --algo bfs --steps 10 --color
./build/maze_app data/custom/custom_multibranch.txt --algo orders   # DFS với 4 thứ tự hướng
./build/maze_app --benchmark
```

- `--algo`: `bfs`, `dfs`, `astar`, `all` (mặc định) hoặc `orders`.
- `--steps N`: in quá trình tìm đường, cứ N ô đã xét in một lần. `--color`: tô màu bản đồ.
- Trên bản đồ kết quả, `*` là đường đi cuối cùng, `+` là ô đã xét nhưng không thuộc đường đi.
- Mã thoát: `0` có lối ra, `1` sai tham số, `2` bản đồ sai dữ liệu, `3` hợp lệ nhưng không có lối ra.

---

## 4. Quy trình làm việc GitHub cho từng thành viên (tránh xung đột)

```bash
# 1. Clone repo về máy
git clone https://github.com/nguyenvanphongbgg1-collab/d-s-a.git
cd d-s-a

# 2. Chuyển sang nhánh đã tạo sẵn của bạn (thay <ten-nhanh> theo bảng trên)
git checkout <ten-nhanh>

# 3. Code đúng phần // TODO trong các file bạn phụ trách, tạo file test riêng trong tests/
#    KHÔNG sửa trực tiếp lên nhánh main và KHÔNG tự ý đổi struct trong include/maze_types.h

# 4. Chia nhỏ thành 2-3 commit rõ ràng và đẩy lên nhánh của bạn
git add <cac-file-cua-ban>
git commit -m "feat(...): mo ta ngan gon thay doi"
git push -u origin <ten-nhanh>

# 5. Lên GitHub mở Pull Request từ <ten-nhanh> -> main (merge bằng "Create a merge commit")
```
