#include <iostream>
#include <vector>

using namespace std;

//Vét cạn / Nhị phân đệ quy (2^n khả năng chọn hoặc không chọn)
struct Item {
    int id;
    int weight;
    int value;
};

// Cấu trúc lưu kết quả và các chỉ số đo đạc
struct Result {
    int best_value;
    vector<int> selected_items;
    long long comparisons;
    long long assignments;
    long long recursive_calls;
};

void bruteForceHelper(int index, int current_weight, int current_value,
                      const vector<Item>& items, int W,
                      vector<int>& current_selected,
                      Result& res) {
    res.recursive_calls++;

    // Điều kiện dừng: đã xét hết n đồ vật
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

    // Nhánh 1: KHÔNG chọn đồ vật thứ index
    bruteForceHelper(index + 1, current_weight, current_value, items, W, current_selected, res);

    // Nhánh 2: CÓ chọn đồ vật thứ index (nếu còn vừa sức chứa)
    res.comparisons++;
    if (current_weight + items[index].weight <= W) {
        current_selected.push_back(items[index].id);
        res.assignments++;

        bruteForceHelper(index + 1, current_weight + items[index].weight,
                         current_value + items[index].value, items, W, current_selected, res);

        current_selected.pop_back(); // Quay lui (backtrack)
    }
}

Result solveBruteForce(const vector<Item>& items, int W) {
    Result res = {0, {}, 0, 0, 0};
    vector<int> current_selected;
    bruteForceHelper(0, 0, 0, items, W, current_selected, res);
    return res;
}