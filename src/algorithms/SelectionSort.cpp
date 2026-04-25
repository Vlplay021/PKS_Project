#include "algorithms/SelectionSort.h"

#include <algorithm>

std::string SelectionSort::name() const {
    return "Selection Sort";
}

void SelectionSort::sort(std::vector<int>& data, const UpdateCallback& onUpdate) {
    const std::size_t n = data.size();
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t minIndex = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (onUpdate) {
                onUpdate(data, minIndex, j, "compare");
            }
            if (data[j] < data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            std::swap(data[i], data[minIndex]);
            if (onUpdate) {
                onUpdate(data, i, minIndex, "swap");
            }
        }
    }
}
