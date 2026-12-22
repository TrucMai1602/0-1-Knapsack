
import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

# Thiết lập đường dẫn file CSV và thư mục biểu đồ
BASE_DIR = Path(__file__).resolve().parent
CSV_FILE = BASE_DIR / "results.csv"
CHART_DIR = BASE_DIR / "charts"

CHART_DIR.mkdir(exist_ok=True)

# Đọc dữ liệu từ results.csv
df = pd.read_csv(CSV_FILE)

algorithms = [
    "Brute Force",
    "Dynamic Programming",
    "Branch and Bound",
    "Greedy"
]

colors = {
    "Brute Force": "#E74C3C",
    "Dynamic Programming": "#3498DB",
    "Branch and Bound": "#2ECC71",
    "Greedy": "#F39C12"
}

markers = ["o", "s", "^", "D"]

# Tính giá trị trung bình theo n và thuật toán
summary = df.groupby(
    ["n", "algorithm"]
).mean(numeric_only=True).reset_index()

summary.to_csv(
    BASE_DIR / "summary.csv",
    index=False
)

# Hàm vẽ biểu đồ đường cho một chỉ số
def plot_metric(column, title, ylabel,
                filename, selected=None):

    fig, ax = plt.subplots(figsize=(10, 6))

    if selected is None:
        selected = algorithms

    for i, name in enumerate(selected):
        data = summary[
            summary["algorithm"] == name
        ].sort_values("n")

        ax.plot(
            data["n"],
            data[column],
            label=name,
            color=colors[name],
            marker=markers[i],
            linewidth=2,
            markersize=7
        )

    ax.set_yscale("log")
    ax.set_title(title, fontsize=15, fontweight="bold")
    ax.set_xlabel("Số lượng vật phẩm (n)")
    ax.set_ylabel(ylabel)
    ax.set_xticks(sorted(df["n"].unique()))
    ax.grid(True, linestyle="--", alpha=0.3)
    ax.legend()

    fig.tight_layout()
    fig.savefig(CHART_DIR / filename, dpi=300)
    plt.close(fig)

    print("Da tao:", filename)


# Biểu đồ thời gian chạy
plot_metric(
    "time_us",
    "So sánh thời gian chạy",
    "Thời gian trung bình (µs)",
    "01_execution_time.png"
)

# Biểu đồ số phép so sánh
plot_metric(
    "comparisons",
    "So sánh số phép so sánh",
    "Số phép so sánh",
    "02_comparisons.png"
)

# Biểu đồ số phép gán
plot_metric(
    "assignments",
    "So sánh số phép gán",
    "Số phép gán",
    "03_assignments.png"
)

# Biểu đồ tổng số phép toán
plot_metric(
    "total_operations",
    "So sánh tổng số phép toán",
    "Số phép toán",
    "04_total_operations.png"
)

# Biểu đồ số lần gọi đệ quy
plot_metric(
    "recursive_calls",
    "So sánh số lần gọi đệ quy",
    "Số lần gọi đệ quy",
    "05_recursive_calls.png",
    ["Brute Force", "Branch and Bound"]
)

# Lọc dữ liệu Greedy để vẽ biểu đồ sai số
greedy = df[df["algorithm"] == "Greedy"]

# Ham ve bieu do cot
def plot_error(labels, values, title, filename):

    fig, ax = plt.subplots(figsize=(10, 6))

    bars = ax.bar(
        labels,
        values,
        color="#F39C12",
        width=0.55
    )

    ax.bar_label(bars, fmt="%.2f%%", padding=5)
    ax.set_title(title, fontsize=15, fontweight="bold")
    ax.set_ylabel("Sai số trung bình (%)")
    ax.set_ylim(0, max(1, max(values) * 1.25))
    ax.grid(axis="y", linestyle="--", alpha=0.3)

    fig.tight_layout()
    fig.savefig(CHART_DIR / filename, dpi=300)
    plt.close(fig)

    print("Da tao:", filename)


# Biểu đồ sai số Greedy theo số lượng vật phẩm
error_by_n = greedy.groupby("n")["error_percent"].mean()

plot_error(
    error_by_n.index.astype(str),
    error_by_n.values,
    "Sai số Greedy theo số lượng vật phẩm",
    "06_greedy_error.png"
)

# Biểu đồ sai số Greedy theo loại dữ liệu
error_by_type = greedy.groupby(
    "type"
)["error_percent"].mean().reindex([0, 1, 2])

plot_error(
    ["Không tương quan",
     "Có tương quan",
     "Giá trị = Trọng lượng"],
    error_by_type.values,
    "Sai số Greedy theo loại dữ liệu",
    "07_error_by_type.png"
)

# Thống kê và in ra kết quả thực nghiệm
print("\n=== THONG KE THUC NGHIEM ===")

print("Tong so ban ghi:", len(df))
print("So bo du lieu Greedy:", len(greedy))

print(
    "Sai so trung binh:",
    round(greedy["error_percent"].mean(), 3),
    "%"
)

print(
    "Sai so lon nhat:",
    round(greedy["error_percent"].max(), 3),
    "%"
)

print(
    "So lan Greedy dat toi uu:",
    (greedy["error_percent"] == 0).sum(),
    "/",
    len(greedy)
)

print("\nDa tao tat ca 7 bieu do!")
print("Thu muc:", CHART_DIR)
