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
│   ├── maze_types.h       # Struct & interface chung cho cả 4 thành viên
│   ├── maze_io.h          # [TV1] Đọc file, kiểm tra hợp lệ, hiển thị bản đồ (* và +) [ĐÃ HOÀN THÀNH]
│   ├── bfs_solver.h       # [TV2] Thuật toán BFS [ĐÃ HOÀN THÀNH]
│   ├── benchmark.h        # [TV2] Đo thời gian thuần thuật toán (chrono) & đối chiếu expected.csv [ĐÃ HOÀN THÀNH]
│   ├── dfs_solver.h       # [TV3] Thuật toán DFS (std::stack) & so sánh 4 hướng [ĐÃ HOÀN THÀNH]
│   └── astar_solver.h     # [TV4] Thuật toán A* (Manhattan) & hàm validatePath() [ĐÃ HOÀN THÀNH]
├── src/
│   ├── main.cpp           # [TV1] Menu / CLI điều phối chương trình [ĐÃ HOÀN THÀNH]
│   ├── maze_io.cpp        # [TV1] [ĐÃ HOÀN THÀNH]
│   ├── bfs_solver.cpp     # [TV2] [ĐÃ HOÀN THÀNH]
│   ├── benchmark.cpp      # [TV2] [ĐÃ HOÀN THÀNH]
│   ├── dfs_solver.cpp     # [TV3] [ĐÃ HOÀN THÀNH]
│   └── astar_solver.cpp   # [TV4] [ĐÃ HOÀN THÀNH]
├── data/
│   ├── standard/          # Bộ dữ liệu chuẩn 02_Maze + expected.csv
│   └── custom/            # Các test case nhóm tự xây dựng (custom_multibranch.txt, custom_utrap.txt, loi_*.txt, khong_loi_ra.txt)
├── tests/
│   ├── test_io.cpp        # [TV1] Kiểm thử đọc file, báo lỗi và hiển thị (34/34 PASS) [ĐÃ HOÀN THÀNH]
│   ├── test_dfs.cpp       # [TV3] Bộ kiểm thử & benchmark 4 thứ tự hướng DFS [ĐÃ HOÀN THÀNH]
│   └── test_astar.cpp     # [TV4] Bộ kiểm thử A* (13/13 expected.csv + U-trap + validatePath) [ĐÃ HOÀN THÀNH]
├── Makefile               # Biên dịch nhanh toàn bộ dự án
└── README.md
```

---

## 2. Phân công thành viên & Tiến độ (4/4 Hoàn thành)

| Thành viên | GitHub | Nhánh phụ trách | File code & kiểm thử chính | Trạng thái |
| :--- | :--- | :--- | :--- | :---: |
| **TV1** | `@maverik00-a` | `feat/io-and-display` | `maze_io.h/.cpp`, `main.cpp`, `test_io.cpp`, `loi_*.txt`, `khong_loi_ra.txt` | **Hoàn thành (PR #5)** |
| **TV2** | `@vuongkhanhchi1401-web` | `feat/bfs-and-benchmark` | `bfs_solver.h/.cpp`, `benchmark.h/.cpp` | **Hoàn thành (PR #6)** |
| **TV3** | `@nguyenvanphongbgg1-collab` | `feat/dfs-and-order-analysis` | `maze_types.h`, `dfs_solver.h/.cpp`, `test_dfs.cpp`, `custom_multibranch.txt` | **Hoàn thành (PR #1)** |
| **TV4** | `@viethung0829-ai` | `feat/astar-and-validator` | `astar_solver.h/.cpp`, `test_astar.cpp`, `custom_utrap.txt` | **Hoàn thành (PR #7)** |

---

## 3. Hướng dẫn biên dịch & chạy

### Trên Windows (MinGW `g++`)
```powershell
# Biên dịch chương trình chính (tích hợp đủ BFS, DFS, A*, IO & Benchmark)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude src/main.cpp src/maze_io.cpp src/bfs_solver.cpp src/dfs_solver.cpp src/astar_solver.cpp src/benchmark.cpp -o build/maze_app.exe
.\build\maze_app.exe data/standard/sample.txt
.\build\maze_app.exe --benchmark

# Biên dịch & chạy bộ test của TV1 (đọc file, báo lỗi, hiển thị)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude src/maze_io.cpp src/dfs_solver.cpp tests/test_io.cpp -o build/test_io.exe
.\build\test_io.exe

# Biên dịch & chạy bộ test độc lập của TV3 (DFS + 4 thứ tự hướng)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude src/dfs_solver.cpp tests/test_dfs.cpp -o build/test_dfs.exe
.\build\test_dfs.exe

# Biên dịch & chạy bộ test của TV4 (A* + validatePath + custom_utrap)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude src/maze_io.cpp src/bfs_solver.cpp src/astar_solver.cpp tests/test_astar.cpp -o build/test_astar.exe
.\build\test_astar.exe
```

### Trên Linux / macOS / MSYS2 (có `make`)
```bash
make            # Biên dịch build/maze_app
make test_io    # Biên dịch và chạy kiểm thử đọc file, hiển thị
make test_dfs   # Biên dịch và chạy kiểm thử DFS
```

### Tham số của `maze_app`
```bash
./build/maze_app                                        # Menu tương tác
./build/maze_app data/standard/sample.txt               # Chạy cả 3 thuật toán (BFS, DFS, A*)
./build/maze_app data/standard/maze10_0.txt --algo bfs --steps 10 --color
./build/maze_app data/custom/custom_multibranch.txt --algo orders   # DFS với 4 thứ tự hướng
./build/maze_app data/custom/custom_utrap.txt           # So sánh BFS/DFS/A* trên bẫy chữ U
./build/maze_app --benchmark                            # Benchmark toàn bộ expected.csv (loại trừ I/O)
```

- `--algo`: `bfs`, `dfs`, `astar`, `all` (mặc định) hoặc `orders`.
- `--steps N`: in quá trình tìm đường, cứ N ô đã xét in một lần. `--color`: tô màu bản đồ.
- Trên bản đồ kết quả, `*` là đường đi cuối cùng, `+` là ô đã xét nhưng không thuộc đường đi.
- Mã thoát: `0` có lối ra, `1` sai tham số, `2` bản đồ sai dữ liệu, `3` hợp lệ nhưng không có lối ra.

---

## 4. Quy trình làm việc GitHub của nhóm

```bash
# 1. Clone repo về máy
git clone https://github.com/nguyenvanphongbgg1-collab/d-s-a.git
cd d-s-a

# 2. Chuyển sang nhánh tính năng phụ trách
git checkout <ten-nhanh>

# 3. Chia nhỏ commit rõ ràng và đẩy lên nhánh riêng
git add <cac-file-cua-ban>
git commit -m "feat(...): mo ta ngan gon thay doi"
git push -u origin <ten-nhanh>

# 4. Mở Pull Request vào main (merge bằng "Create a merge commit" để giữ nguyên lịch sử từng thành viên)
```
