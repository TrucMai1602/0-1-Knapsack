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

// Hàm tính cận trên cho Branch and Bound
long long calculateBound(int index, int current_weight, int current_value,
                         const vector<Item>& items, int W, Result& res) {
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
void branchAndBoundHelper(int index, int current_weight, int current_value,
                          const vector<Item>& items, int W,
                          vector<int>& current_selected, Result& res) {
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
    long long bound = calculateBound(index, current_weight, current_value,
                                     items, W, res);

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
Result solveBranchAndBound(const vector<Item>& items, int W) {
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
