#include <iostream>
#include <vector>
#include <algorithm>
#include "algorithms/InsertionSort.h"

int main() {
    std::vector<int> data = {5, 1, 4, 2, 8, 0, 3};
    InsertionSort sorter;
    sorter.sort(data, [](const auto&, size_t, size_t, const auto&) {});
    if (std::is_sorted(data.begin(), data.end())) {
        std::cout << "Insertion Sort scenario PASSED\nSorted array: ";
        for (int x : data) std::cout << x << " ";
        std::cout << "\n";
        return 0;
    } else {
        std::cout << "Insertion Sort scenario FAILED\n";
        return 1;
    }
}