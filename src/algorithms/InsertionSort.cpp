#include "algorithms/InsertionSort.h"

#include <algorithm>

std::string InsertionSort::name() const {
    return "Insertion Sort";
}

void InsertionSort::sort(std::vector<int>& data, const UpdateCallback& onUpdate) {
    for (std::size_t i = 1; i < data.size(); ++i) {
        int key = data[i];
        std::size_t j = i;

        while (j > 0 && data[j - 1] > key) {
            data[j] = data[j - 1];
            --j;
            if (onUpdate) {
                onUpdate(data, j, i, "shift");
            }
        }

        data[j] = key;
        if (onUpdate) {
            onUpdate(data, j, i, "insert");
        }
    }
}
