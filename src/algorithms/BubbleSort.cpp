#include "algorithms/BubbleSort.h"

#include <algorithm>

std::string BubbleSort::name() const {
    return "Bubble Sort";
}

void BubbleSort::sort(std::vector<int>& data, const UpdateCallback& onUpdate) {
    const std::size_t n = data.size();
    if (n < 2) {
        return;
    }

    for (std::size_t i = 0; i < n; ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < n - i; ++j) {
            if (onUpdate) {
                onUpdate(data, j, j + 1, "compare");
            }
            if (data[j] > data[j + 1]) {
                std::swap(data[j], data[j + 1]);
                swapped = true;
                if (onUpdate) {
                    onUpdate(data, j, j + 1, "swap");
                }
            }
        }
        if (!swapped) {
            break;
        }
    }
}
