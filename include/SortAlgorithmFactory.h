#pragma once

#include <memory>
#include "ISortingAlgorithm.h"

enum class SortType {
    Bubble = 1,
    Quick,
    Insertion,
    Selection,
    Merge
};

class SortAlgorithmFactory {
public:
    static std::unique_ptr<ISortingAlgorithm> create(SortType type);
    static std::string nameOf(SortType type);
};
