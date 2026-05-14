#include <iostream>
#include <vector>
#include <algorithm>
#include "algorithms/QuickSort.h"

int main() {
    std::vector<int> data = {9, 7, 5, 3, 1, 2, 4, 6, 8, 0};
    QuickSort sorter;
    sorter.sort(data, [](const auto&, size_t, size_t, const auto&) {});
    if (std::is_sorted(data.begin(), data.end())) {
        std::cout << "Quick Sort scenario PASSED\nSorted array: ";
        for (int x : data) std::cout << x << " ";
        std::cout << "\n";
        return 0;
    } else {
        std::cout << "Quick Sort scenario FAILED\n";
        return 1;
    }
}