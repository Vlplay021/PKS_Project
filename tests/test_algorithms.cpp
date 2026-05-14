#include <catch2/catch_test_macros.hpp>
#include <vector>
#include <algorithm>
#include "algorithms/BubbleSort.h"
#include "algorithms/QuickSort.h"
#include "algorithms/InsertionSort.h"
#include "algorithms/SelectionSort.h"
#include "algorithms/MergeSort.h"

// Пустой колбэк для тестов
static const auto noOp = [](const auto&, size_t, size_t, const auto&) {};

template<typename Sorter>
void testSortingAlgorithm(Sorter& sorter, const std::string& name) {
    SECTION(name + " - empty array") {
        std::vector<int> data;
        sorter.sort(data, noOp);
        CHECK(data.empty());
    }
    SECTION(name + " - single element") {
        std::vector<int> data = {42};
        sorter.sort(data, noOp);
        CHECK(data == std::vector<int>{42});
    }
    SECTION(name + " - already sorted") {
        std::vector<int> data = {1,2,3,4,5};
        sorter.sort(data, noOp);
        CHECK(std::is_sorted(data.begin(), data.end()));
    }
    SECTION(name + " - reverse sorted") {
        std::vector<int> data = {5,4,3,2,1};
        sorter.sort(data, noOp);
        CHECK(std::is_sorted(data.begin(), data.end()));
    }
    SECTION(name + " - random with duplicates") {
        std::vector<int> data = {3,1,4,1,5,9,2,6,5,3};
        auto expected = data;
        std::sort(expected.begin(), expected.end());
        sorter.sort(data, noOp);
        CHECK(data == expected);
    }
    SECTION(name + " - large random") {
        std::vector<int> data(100);
        std::generate(data.begin(), data.end(), []() { return rand() % 1000; });
        auto expected = data;
        std::sort(expected.begin(), expected.end());
        sorter.sort(data, noOp);
        CHECK(data == expected);
    }
    SECTION(name + " - name() returns non-empty") {
        CHECK_FALSE(sorter.name().empty());
    }
}

TEST_CASE("BubbleSort tests", "[bubble]") {
    BubbleSort sorter;
    testSortingAlgorithm(sorter, "BubbleSort");
}

TEST_CASE("QuickSort tests", "[quick]") {
    QuickSort sorter;
    testSortingAlgorithm(sorter, "QuickSort");
}

TEST_CASE("InsertionSort tests", "[insertion]") {
    InsertionSort sorter;
    testSortingAlgorithm(sorter, "InsertionSort");
}

TEST_CASE("SelectionSort tests", "[selection]") {
    SelectionSort sorter;
    testSortingAlgorithm(sorter, "SelectionSort");
}

TEST_CASE("MergeSort tests", "[merge]") {
    MergeSort sorter;
    testSortingAlgorithm(sorter, "MergeSort");
}