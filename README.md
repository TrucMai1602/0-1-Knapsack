# BTL PTTKTT — Bài toán cái túi 0/1 (0/1 Knapsack)

## 1. Giới thiệu
Dự án này triển khai và so sánh hiệu năng của 4 thuật toán giải bài toán cái túi 0/1:
- **Brute Force** (vét cạn)
- **Dynamic Programming** (quy hoạch động)
- **Branch and Bound** (phân nhánh và cận)
- **Greedy** (tham lam)

Chương trình sinh dữ liệu kiểm thử ngẫu nhiên, chạy thực nghiệm trên các kích thước khác nhau, đo thời gian chạy và các chỉ số hiệu năng (số lần so sánh, gán, gọi đệ quy, tổng thao tác), sau đó xuất kết quả ra file CSV và vẽ biểu đồ so sánh.

## 2. Yêu cầu hệ thống
- Hệ điều hành: Windows / Linux / macOS
- Trình biên dịch C++ hỗ trợ C++11 trở lên (g++, clang++, MSVC, ...)
- Python 3 (dùng để vẽ biểu đồ, tùy chọn)
- Thư viện Python: `matplotlib`, `pandas` (nếu chạy `plot_results.py`)

## 3. Cấu trúc kho mã
```
0-1-Knapsack-main/
├── README.md
├── main_test.cpp              # Chương trình chạy chính (chứa 4 thuật toán + kiểm thử + benchmark)
├── algorithms/
│   ├── branch_bound.cpp
│   ├── brute_force.cpp
│   ├── dynamic_programming.cpp
│   └── greedy.cpp
├── results.csv                # Kết quả thực nghiệm chi tiết (sinh ra bởi main_test.cpp)
├── summary.csv                # Bảng tóm tắt kết quả
├── plot_results.py            # Script vẽ biểu đồ từ results.csv
├── charts/                    # Thư mục chứa biểu đồ PNG sinh ra
│   ├── 01_execution_time.png
│   ├── 02_comparisons.png
│   ├── 03_assignments.png
│   ├── 04_total_operations.png
│   ├── 05_recursive_calls.png
│   ├── 06_greedy_error.png
│   └── 07_error_by_type.png
└── .gitignore
```

## 4. Cài đặt và biên dịch

### Bước 1: Clone hoặc sao chép kho mã
Đảm bảo bạn đang đứng ở thư mục gốc `0-1-Knapsack-main/`.

### Bước 2: Biên dịch chương trình
Sử dụng g++ (ví dụ trên Windows với MinGW, hoặc trên Linux/macOS):

```bash
g++ -std=c++11 -O2 main_test.cpp -o knapsack
```

Hoặc nếu bạn muốn tách các file thuật toán trong `algorithms/` ra, hãy đảm bảo các hàm có khai báo tương thích trước khi liên kết.

### Bước 3: Chạy chương trình
```bash
# Windows
knapsack.exe

# Linux / macOS
./knapsack
```

Chương trình sẽ:
1. In ra kết quả ví dụ với bộ dữ liệu nhỏ (4 món túi, sức chứa W = 7).
2. Chạy kiểm thử tự động 200 bộ dữ liệu ngẫu nhiên.
3. Chạy thực nghiệm chính và xuất file `results.csv` (241 bản ghi).
4. Thông báo hoàn thành thực nghiệm.

## 5. File đầu ra
| File | Mô tả |
|------|-------|
| `results.csv` | Chi tiết từng bản ghi: n, type, seed, W, thuật toán, best_value, thời gian, số lần so sánh, gán, đệ quy, tổng thao tác, sai số (%) |
| `summary.csv` | Tóm tắt trung bình theo kích thước n và thuật toán |
| `charts/*.png` | 7 biểu đồ so sánh thời gian, so sánh, gán, tổng thao tác, đệ quy, sai số Greedy, sai số theo loại dữ liệu |

## 6. Cách vẽ biểu đồ (tùy chọn)
Nếu muốn vẽ lại biểu đồ từ `results.csv`:

```bash
python plot_results.py
```

Cần cài đặt trước: `pip install matplotlib pandas`

Biểu đồ sẽ được lưu vào thư mục `charts/`.

## 7. Lưu ý khi chạy thực nghiệm (dùng cho video demo)
- Chương trình đã được kiểm tra và chạy ổn định.
- Thực nghiệm chính với n = 8, 12, 16, 20 có thể mất vài phút tuỳ theo cấu hình máy.
- Kết quả xuất ra `results.csv` là cơ sở để vẽ bảng số liệu trong báo cáo.
- Không chỉnh sửa file CSV sau khi sinh ra nếu dùng làm bằng chứng trong video demo.

## 8. Mã commit nộp bài
Hiển thị mã commit tại đầu video demo (chạy lệnh sau trong thư mục kho mã):

```bash
git log --oneline -1
```

## 9. Giấy phép
Dự án làm cho BTL môn Phân tích và Thiết kế Kỹ thuật Thuật toán (PTTKTT).