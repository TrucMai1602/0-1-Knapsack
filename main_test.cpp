#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <string>
#include <random>
#include <fstream>

using namespace std;

// Cấu trúc dữ liệu: Item và Result
struct Item {
    int id;
    int weight;
    int value;
};

struct Result {
    int best_value;
    vector<int> selected_items;
    long long comparisons;
    long long assignments;
    long long recursive_calls;
};

// Thuật toán vét cạn: duyệt nhị phân đệ quy 2^n
void bruteForceHelper(int index, int current_weight, int current_value,
                      const vector<Item>& items, int W,
                      vector<int>& current_selected,
                      Result& res) {
    res.recursive_calls++;
    res.comparisons++;
    if (index == (int)items.size()) {
        res.comparisons++;
        if (current_value > res.best_value) {
            res.best_value = current_value;
            res.selected_items = current_selected;
            res.assignments += 2;
        }
        return;
    }

    // Nhánh 1: Không chọn đồ vật index
    bruteForceHelper(index + 1, current_weight, current_value, items, W, current_selected, res);

    // Nhánh 2: Có chọn đồ vật index
    res.comparisons++;
    if (current_weight + items[index].weight <= W) {
        current_selected.push_back(items[index].id);
        res.assignments++;

        bruteForceHelper(index + 1, current_weight + items[index].weight,
                         current_value + items[index].value, items, W, current_selected, res);

        current_selected.pop_back();
    }
}

Result solveBruteForce(const vector<Item>& items, int W) {
    Result res = {0, {}, 0, 0, 0};
    vector<int> current_selected;
    bruteForceHelper(0, 0, 0, items, W, current_selected, res);
    return res;
}

// Thuật toán quy hoạch động: bảng dp[i][w]
Result solveDynamicProgramming(const vector<Item>& items, int W) {
    int n = items.size();
    Result res = {0, {}, 0, 0, 0};

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    res.assignments += (n + 1) * (W + 1);

    for (int i = 1; i <= n; ++i) {
        int w_i = items[i - 1].weight;
        int v_i = items[i - 1].value;
        res.assignments += 2;

        for (int w = 0; w <= W; ++w) {
            res.comparisons++;
            if (w_i <= w) {
                res.comparisons++;
                if (dp[i - 1][w] < dp[i - 1][w - w_i] + v_i) {
                    dp[i][w] = dp[i - 1][w - w_i] + v_i;
                } else {
                    dp[i][w] = dp[i - 1][w];
                }
                res.assignments++;
            } else {
                dp[i][w] = dp[i - 1][w];
                res.assignments++;
            }
        }
    }

    res.best_value = dp[n][W];

    // Truy vết các đồ vật được chọn
    int curr_w = W;
    for (int i = n; i > 0; --i) {
        res.comparisons++;
        if (dp[i][curr_w] != dp[i - 1][curr_w]) {
            res.selected_items.push_back(items[i - 1].id);
            curr_w -= items[i - 1].weight;
            res.assignments += 2;
        }
    }
    reverse(res.selected_items.begin(), res.selected_items.end());

    return res;
}


// Thuật toán tham lam: sắp xếp theo tỷ lệ value/weight
Result solveGreedy(const vector<Item>& items, int W) {
    Result res = {0, {}, 0, 0, 0};

    vector<Item> sorted_items = items;

    // Sắp xếp giảm dần theo tỷ lệ value/weight
    stable_sort(sorted_items.begin(), sorted_items.end(),
        [&](const Item& a, const Item& b) {
            res.comparisons++;

            return 1LL * a.value * b.weight >
                   1LL * b.value * a.weight;
        }
    );

    int remaining = W;

    for (const Item& item : sorted_items) {
        res.comparisons++;

        if (item.weight <= remaining) {
            remaining -= item.weight;
            res.best_value += item.value;
            res.selected_items.push_back(item.id);

            res.assignments += 3;
        }
    }

    return res;
}


// Hàm tính cận trên cho Branch and Bound
long long calculateBound(int index,int current_weight,int current_value,const vector<Item>& items,int W, Result& res) {
    long long bound = current_value;
    int remaining = W - current_weight;

    res.assignments += 2;

    for (int i = index; i < (int)items.size(); i++) {
        res.comparisons++;

        if (items[i].weight <= remaining) {
            remaining -= items[i].weight;
            bound += items[i].value;

            res.assignments += 2;
        } else {
            bound += 1LL * remaining *
                     items[i].value / items[i].weight;

            res.assignments++;
            break;
        }
    }

    return bound;
}


// Hàm đệ quy phân nhánh và cắt nhánh
void branchAndBoundHelper(int index,int current_weight,int current_value,const vector<Item>& items,int W,vector<int>& current_selected,Result& res) {
    res.recursive_calls++;

    // Cập nhật nghiệm tốt nhất
    res.comparisons++;

    if (current_value > res.best_value) {
        res.best_value = current_value;
        res.selected_items = current_selected;

        res.assignments += 2;
    }

    // Điều kiện dừng
    res.comparisons++;

    if (index == (int)items.size()) {
        return;
    }

    // Tính cận trên
    long long bound = calculateBound(index,current_weight,current_value,items,W,res);

    res.assignments++;
    res.comparisons++;

    // Cắt nhánh
    if (bound <= res.best_value) {
        return;
    }

    // Nhánh 1: Chọn vật phẩm
    res.comparisons++;

    if (items[index].weight <= W - current_weight) {
        current_selected.push_back(items[index].id);
        res.assignments++;

        branchAndBoundHelper(
            index + 1,
            current_weight + items[index].weight,
            current_value + items[index].value,
            items,
            W,
            current_selected,
            res
        );

        current_selected.pop_back();
    }

    // Nhánh 2: Không chọn vật phẩm
    branchAndBoundHelper(
        index + 1,
        current_weight,
        current_value,
        items,
        W,
        current_selected,
        res
    );
}


// Hàm giải Branch and Bound chính
Result solveBranchAndBound(const vector<Item>& items,int W) {
    Result res = {0, {}, 0, 0, 0};

    vector<Item> sorted_items = items;

    stable_sort(sorted_items.begin(), sorted_items.end(),
        [&](const Item& a, const Item& b) {
            res.comparisons++;

            return 1LL * a.value * b.weight >
                   1LL * b.value * a.weight;
        }
    );

    vector<int> current_selected;

    branchAndBoundHelper(
        0,
        0,
        0,
        sorted_items,
        W,
        current_selected,
        res
    );

    return res;
}


// Sinh dữ liệu kiểm thử ngẫu nhiên theo loại và seed
vector<Item> generateItems(int n, int type, unsigned seed) {
    mt19937 rng(seed);

    uniform_int_distribution<int> dist(1, 100);
    uniform_int_distribution<int> noise(-10, 10);

    vector<Item> items;

    for (int i = 0; i < n; i++) {
        int weight = dist(rng);
        int value;

        if (type == 0) {
            value = dist(rng);
        }
        else if (type == 1) {
            value = max(1, weight + noise(rng));
        }
        else {
            value = weight;
        }

        items.push_back({i + 1, weight, value});
    }

    return items;
}


// Tính sức chứa W từ tổng trọng lượng các món
int generateCapacity(const vector<Item>& items) {
    int total_weight = 0;

    for (const Item& item : items) {
        total_weight += item.weight;
    }

    return total_weight / 2;
}


// Kiểm tra tính hợp lệ của nghiệm (trọng lượng, giá trị)
bool validResult(
    const vector<Item>& items,
    int W,
    const Result& res
) {
    int total_weight = 0;
    int total_value = 0;

    vector<bool> used(items.size(), false);

    for (int id : res.selected_items) {
        bool found = false;

        for (int i = 0; i < (int)items.size(); i++) {
            if (items[i].id == id) {
                if (used[i]) {
                    return false;
                }

                used[i] = true;

                total_weight += items[i].weight;
                total_value += items[i].value;

                found = true;
                break;
            }
        }

        if (!found) {
            return false;
        }
    }

    return total_weight <= W &&
           total_value == res.best_value;
}


// Chạy 4 thuật toán và so sánh kết quả trên một bộ dữ liệu
bool checkCase(const vector<Item>& items, int W) {
    Result bf = solveBruteForce(items, W);
    Result dp = solveDynamicProgramming(items, W);
    Result bb = solveBranchAndBound(items, W);
    Result gr = solveGreedy(items, W);

    return bf.best_value == dp.best_value &&
           dp.best_value == bb.best_value &&
           gr.best_value <= dp.best_value &&
           validResult(items, W, bf) &&
           validResult(items, W, dp) &&
           validResult(items, W, bb) &&
           validResult(items, W, gr);
}


// Kiểm thử tự động: bộ mẫu cố định + 200 bộ ngẫu nhiên
bool runTests() {
    int passed = 0;
    int total = 0;

    // Test 1: Bộ dữ liệu ban đầu
    total++;
    if (checkCase({
        {1, 1, 1},
        {2, 3, 4},
        {3, 4, 5},
        {4, 5, 7}
    }, 7)) {
        passed++;
    }

    // Test 2: Không có vật phẩm
    total++;
    if (checkCase({}, 10)) {
        passed++;
    }

    // Test 3: Sức chứa bằng 0
    total++;
    if (checkCase({
        {1, 5, 9}
    }, 0)) {
        passed++;
    }

    // Test 4: Không có vật phẩm vừa túi
    total++;
    if (checkCase({
        {1, 6, 10},
        {2, 7, 12}
    }, 5)) {
        passed++;
    }

    // Test 5: Chọn được tất cả vật phẩm
    total++;
    if (checkCase({
        {1, 2, 4},
        {2, 3, 5}
    }, 5)) {
        passed++;
    }

    // Test 6: Greedy không đạt tối ưu
    total++;
    if (checkCase({
        {1, 10, 60},
        {2, 20, 100},
        {3, 30, 120}
    }, 50)) {
        passed++;
    }

    // 200 bộ dữ liệu ngẫu nhiên
    for (int seed = 1; seed <= 200; seed++) {
        int n = 5 + seed % 11;
        int type = seed % 3;

        vector<Item> items =
            generateItems(n, type, seed);

        int W = generateCapacity(items);

        total++;

        if (checkCase(items, W)) {
            passed++;
        }
        else {
            cout << "Test loi, seed = "
                 << seed << endl;
        }
    }

    cout << "\n=== KET QUA KIEM THU ===\n";

    cout << "So test thanh cong: "
         << passed << "/" << total << endl;

    return passed == total;
}


// Đo thời gian trung bình chạy thuật toán (lặp 3 lần)
typedef Result (*Solver)(
    const vector<Item>&,
    int
);

double measureTime(
    Solver solver,
    const vector<Item>& items,
    int W,
    Result& res
) {
    double total_time = 0;
    int repeat = 3;

    for (int i = 0; i < repeat; i++) {
        auto start =
            chrono::steady_clock::now();

        res = solver(items, W);

        auto end =
            chrono::steady_clock::now();

        total_time +=
            chrono::duration<double, micro>(
                end - start
            ).count();
    }

    return total_time / repeat;
}


// In ra kết quả một thuật toán (giá trị, chỉ số, thời gian)
void printResult(
    const string& algorithm,
    const Result& res,
    double execution_time
) {
    cout << "[" << algorithm << "]" << endl;

    cout << "Gia tri tim duoc: "
         << res.best_value << endl;

    cout << "Vat pham duoc chon: ";

    for (int id : res.selected_items) {
        cout << id << " ";
    }

    cout << endl;

    cout << "So phep so sanh: "
         << res.comparisons << endl;

    cout << "So phep gan: "
         << res.assignments << endl;

    cout << "So lan goi de quy: "
         << res.recursive_calls << endl;

    cout << "Thoi gian trung binh: "
         << fixed << setprecision(3)
         << execution_time << " us" << endl;

    cout << endl;
}


// Chạy thực nghiệm chính và xuất results.csv
bool runBenchmark() {
    ofstream file("results.csv");

    if (!file.is_open()) {
        cout << "Khong the tao file results.csv"
             << endl;
        return false;
    }

    file << "n,type,seed,W,algorithm,"
         << "best_value,time_us,comparisons,"
         << "assignments,recursive_calls,"
         << "total_operations,error_percent\n";

    vector<int> sizes = {8, 12, 16, 20};

    string names[] = {
        "Brute Force",
        "Dynamic Programming",
        "Branch and Bound",
        "Greedy"
    };

    Solver solvers[] = {
        solveBruteForce,
        solveDynamicProgramming,
        solveBranchAndBound,
        solveGreedy
    };

    int rows = 0;

    for (int n : sizes) {
        for (int type = 0; type < 3; type++) {
            for (int seed = 1; seed <= 5; seed++) {

                vector<Item> items =
                    generateItems(n, type, seed);

                int W = generateCapacity(items);

                int optimal =
                    solveDynamicProgramming(
                        items, W
                    ).best_value;

                for (int k = 0; k < 4; k++) {
                    Result res;

                    double time = measureTime(
                        solvers[k],
                        items,
                        W,
                        res
                    );

                    if (!validResult(items, W, res) ||
                        (k < 3 && res.best_value != optimal) ||
                        res.best_value > optimal) {
                        cout << "Loi ket qua thuc nghiem!"
                             << endl;
                        return false;
                    }

                    double error = 0;

                    if (optimal > 0) {
                        error = 100.0 *
                            (optimal - res.best_value)
                            / optimal;
                    }

                    long long total_operations =
                        res.comparisons +
                        res.assignments;

                    file << n << ","
                         << type << ","
                         << seed << ","
                         << W << ","
                         << names[k] << ","
                         << res.best_value << ","
                         << fixed << setprecision(6)
                         << time << ","
                         << res.comparisons << ","
                         << res.assignments << ","
                         << res.recursive_calls << ","
                         << total_operations << ","
                         << error << "\n";

                    rows++;
                }
            }
        }

        cout << "Da thuc nghiem n = "
             << n << endl;
    }

    file.close();

    if (!file) {
        cout << "Loi ghi file!" << endl;
        return false;
    }

    cout << "\nDa xuat " << rows
         << " ban ghi vao results.csv"
         << endl;

    return true;
}


// Hàm chính: ví dụ, kiểm thử, thực nghiệm
int main() {
    int W = 7;

    vector<Item> items = {
        {1, 1, 1},
        {2, 3, 4},
        {3, 4, 5},
        {4, 5, 7}
    };

    cout << "=== BAI TOAN CAI TUI 0/1 ===\n";

    cout << "So vat pham: "
         << items.size() << endl;

    cout << "Suc chua: "
         << W << endl << endl;

    Result bf, dp, bb, gr;

    double bf_time = measureTime(
        solveBruteForce, items, W, bf
    );

    double dp_time = measureTime(
        solveDynamicProgramming, items, W, dp
    );

    double bb_time = measureTime(
        solveBranchAndBound, items, W, bb
    );

    double gr_time = measureTime(
        solveGreedy, items, W, gr
    );

    printResult("Brute Force", bf, bf_time);

    printResult(
        "Dynamic Programming", dp, dp_time
    );

    printResult(
        "Branch and Bound", bb, bb_time
    );

    printResult("Greedy", gr, gr_time);

    // So sánh kết quả
    cout << "=== SO SANH KET QUA ===\n";

    if (bf.best_value == dp.best_value &&
        dp.best_value == bb.best_value) {

        cout << "Ba thuat toan chinh xac "
             << "cho cung gia tri toi uu.\n";
    }
    else {
        cout << "Ket qua khong trung khop!\n";
    }

    double error = 0;

    if (dp.best_value > 0) {
        error = 100.0 *
            (dp.best_value - gr.best_value)
            / dp.best_value;
    }

    cout << "Sai so Greedy: "
         << fixed << setprecision(2)
         << error << "%\n";

    // Kiểm thử tự động
    if (!runTests()) {
        return 1;
    }

    // Chạy thực nghiệm
    cout << "\n=== THUC NGHIEM ===\n";

    if (!runBenchmark()) {
        return 1;
    }

    return 0;
}
