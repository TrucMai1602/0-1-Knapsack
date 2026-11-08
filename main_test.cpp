#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. Cấu trúc dữ liệu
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

// 2. Thuật toán Vét cạn (Brute Force)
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

// 3. Thuật toán Quy hoạch động (Dynamic Programming)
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

// 4. Hàm main kiểm thử
int main() {
    int W = 7;
    vector<Item> items = {
        {1, 1, 1},
        {2, 3, 4},
        {3, 4, 5},
        {4, 5, 7}
    };

    cout << "=== KIEM THU THUAT TOAN CAI TUI 0/1 ===" << endl;
    cout << "So do vat: " << items.size() << ", Suc chua W: " << W << endl << endl;

    // 1. Chạy Brute Force
    Result bf_res = solveBruteForce(items, W);
    cout << "[Brute Force]" << endl;
    cout << "Gia tri toi uu: " << bf_res.best_value << endl;
    cout << "Vat pham duoc chon: ";
    for (int id : bf_res.selected_items) cout << id << " ";
    cout << "\nSo phep so sanh: " << bf_res.comparisons 
         << " | So phep gan: " << bf_res.assignments 
         << " | So lan goi de quy: " << bf_res.recursive_calls << endl << endl;

    // 2. Chạy Dynamic Programming
    Result dp_res = solveDynamicProgramming(items, W);
    cout << "[Dynamic Programming]" << endl;
    cout << "Gia tri toi uu: " << dp_res.best_value << endl;
    cout << "Vat pham duoc chon: ";
    for (int id : dp_res.selected_items) cout << id << " ";
    cout << "\nSo phep so sanh: " << dp_res.comparisons 
         << " | So phep gan: " << dp_res.assignments << endl;

    return 0;
}