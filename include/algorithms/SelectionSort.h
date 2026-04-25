#pragma once

#include "ISortingAlgorithm.h"

class SelectionSort : public ISortingAlgorithm {
public:
    void sort(std::vector<int>& data, const UpdateCallback& onUpdate) override;
    std::string name() const override;
};
