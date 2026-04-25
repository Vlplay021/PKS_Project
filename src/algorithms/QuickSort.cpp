#include "algorithms/QuickSort.h"

#include <algorithm>
#include <utility>
#include <vector>

namespace {
    std::size_t partition(std::vector<int>& data, std::size_t low, std::size_t high, const UpdateCallback& onUpdate) {
        const int pivot = data[high];
        std::size_t i = low;

        for (std::size_t j = low; j < high; ++j) {
            if (onUpdate) {
                onUpdate(data, j, high, "compare");
            }
            if (data[j] <= pivot) {
                std::swap(data[i], data[j]);
                if (onUpdate) {
                    onUpdate(data, i, j, "swap");
                }
                ++i;
            }
        }

        std::swap(data[i], data[high]);
        if (onUpdate) {
            onUpdate(data, i, high, "pivot swap");
        }
        return i;
    }
}

std::string QuickSort::name() const {
    return "Quick Sort";
}

void QuickSort::sort(std::vector<int>& data, const UpdateCallback& onUpdate) {
    if (data.size() < 2) {
        return;
    }

    std::vector<std::pair<std::size_t, std::size_t>> stack;
    stack.push_back({0, data.size() - 1});

    while (!stack.empty()) {
        const auto [low, high] = stack.back();
        stack.pop_back();

        if (low >= high) {
            continue;
        }

        const std::size_t p = partition(data, low, high, onUpdate);

        if (p > 0 && p - 1 > low) {
            stack.push_back({low, p - 1});
        }
        if (p + 1 < high) {
            stack.push_back({p + 1, high});
        }
    }
}
