#include "algorithms/MergeSort.h"

#include <algorithm>

namespace {
    void mergeSortImpl(std::vector<int>& data, std::vector<int>& temp, std::size_t left, std::size_t right, const UpdateCallback& onUpdate) {
        if (left >= right) {
            return;
        }

        const std::size_t mid = left + (right - left) / 2;
        mergeSortImpl(data, temp, left, mid, onUpdate);
        mergeSortImpl(data, temp, mid + 1, right, onUpdate);

        std::size_t i = left;
        std::size_t j = mid + 1;
        std::size_t k = left;

        while (i <= mid && j <= right) {
            if (data[i] <= data[j]) {
                temp[k++] = data[i++];
            } else {
                temp[k++] = data[j++];
            }
        }

        while (i <= mid) {
            temp[k++] = data[i++];
        }

        while (j <= right) {
            temp[k++] = data[j++];
        }

        for (std::size_t idx = left; idx <= right; ++idx) {
            data[idx] = temp[idx];
            if (onUpdate) {
                onUpdate(data, idx, right, "merge");
            }
        }
    }
}

std::string MergeSort::name() const {
    return "Merge Sort";
}

void MergeSort::sort(std::vector<int>& data, const UpdateCallback& onUpdate) {
    if (data.size() < 2) {
        return;
    }
    std::vector<int> temp(data.size());
    mergeSortImpl(data, temp, 0, data.size() - 1, onUpdate);
}
