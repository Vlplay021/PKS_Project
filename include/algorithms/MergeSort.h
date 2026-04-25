#pragma once

#include "ISortingAlgorithm.h"

class MergeSort : public ISortingAlgorithm {
public:
    void sort(std::vector<int>& data, const UpdateCallback& onUpdate) override;
    std::string name() const override;
};
