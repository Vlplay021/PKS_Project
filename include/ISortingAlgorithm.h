#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

using UpdateCallback = std::function<void(const std::vector<int>&, std::size_t, std::size_t, const std::string&)>;

class ISortingAlgorithm {
public:
    virtual ~ISortingAlgorithm() = default;
    virtual void sort(std::vector<int>& data, const UpdateCallback& onUpdate) = 0;
    virtual std::string name() const = 0;
};
