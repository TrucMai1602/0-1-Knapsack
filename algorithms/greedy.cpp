#include <iostream>
#include <vector>
#include <algorithm>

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
    long long recursive_calls;
};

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
