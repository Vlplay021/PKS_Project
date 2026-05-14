#include <iostream>
#include <vector>
#include <algorithm>
#include "algorithms/MergeSort.h"

int main() {
    std::vector<int> data = {3, 0, 3, 2, 1, 0, 5, 4, 2};
    MergeSort sorter;
    sorter.sort(data, [](const auto&, size_t, size_t, const auto&) {});
    if (std::is_sorted(data.begin(), data.end())) {
        std::cout << "Merge Sort scenario PASSED\nSorted array: ";
        for (int x : data) std::cout << x << " ";
        std::cout << "\n";
        return 0;
    } else {
        std::cout << "Merge Sort scenario FAILED\n";
        return 1;
    }
}