#include <iostream>
#include <vector>
#include <algorithm>
#include "algorithms/BubbleSort.h"

int main() {
    std::vector<int> data = {5, 2, 8, 1, 9, 4};
    BubbleSort sorter;
    sorter.sort(data, [](const auto&, size_t, size_t, const auto&) {});
    if (std::is_sorted(data.begin(), data.end())) {
        std::cout << "Bubble Sort scenario PASSED\nSorted array: ";
        for (int x : data) std::cout << x << " ";
        std::cout << "\n";
        return 0;
    } else {
        std::cout << "Bubble Sort scenario FAILED\n";
        return 1;
    }
}