#include <iostream>
#include <vector>
#include <algorithm>

//Quy hoạch động và truy vết
using namespace std;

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
    long long recursive_calls; // DP lặp thì chỉ số này = 0
};

Result solveDynamicProgramming(const vector<Item>& items, int W) {
    int n = items.size();
    Result res = {0, {}, 0, 0, 0};

    // Bảng DP kích thước (n + 1) x (W + 1)
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    res.assignments += (n + 1) * (W + 1);

    // Xây dựng bảng quy hoạch động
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

    // Truy vết các vật phẩm được chọn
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