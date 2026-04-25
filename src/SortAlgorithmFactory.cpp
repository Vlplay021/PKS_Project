#include "SortAlgorithmFactory.h"

#include <stdexcept>

#include "algorithms/BubbleSort.h"
#include "algorithms/InsertionSort.h"
#include "algorithms/MergeSort.h"
#include "algorithms/QuickSort.h"
#include "algorithms/SelectionSort.h"

std::unique_ptr<ISortingAlgorithm> SortAlgorithmFactory::create(SortType type) {
    switch (type) {
        case SortType::Bubble:
            return std::make_unique<BubbleSort>();
        case SortType::Quick:
            return std::make_unique<QuickSort>();
        case SortType::Insertion:
            return std::make_unique<InsertionSort>();
        case SortType::Selection:
            return std::make_unique<SelectionSort>();
        case SortType::Merge:
            return std::make_unique<MergeSort>();
        default:
            throw std::invalid_argument("Unknown sorting algorithm type");
    }
}

std::string SortAlgorithmFactory::nameOf(SortType type) {
    switch (type) {
        case SortType::Bubble: return "Bubble Sort";
        case SortType::Quick: return "Quick Sort";
        case SortType::Insertion: return "Insertion Sort";
        case SortType::Selection: return "Selection Sort";
        case SortType::Merge: return "Merge Sort";
        default: return "Unknown";
    }
}
