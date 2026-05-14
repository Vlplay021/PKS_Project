#include <iostream>
#include <vector>
#include <algorithm>
#include "algorithms/SelectionSort.h"

int main() {
    std::vector<int> data = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    SelectionSort sorter;
    sorter.sort(data, [](const auto&, size_t, size_t, const auto&) {});
    if (std::is_sorted(data.begin(), data.end())) {
        std::cout << "Selection Sort scenario PASSED\nSorted array: ";
        for (int x : data) std::cout << x << " ";
        std::cout << "\n";
        return 0;
    } else {
        std::cout << "Selection Sort scenario FAILED\n";
        return 1;
    }
}