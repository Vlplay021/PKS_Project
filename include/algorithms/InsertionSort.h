#pragma once

#include "ISortingAlgorithm.h"

class InsertionSort : public ISortingAlgorithm {
public:
    void sort(std::vector<int>& data, const UpdateCallback& onUpdate) override;
    std::string name() const override;
};
