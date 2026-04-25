#include "ConsoleVisualizer.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>

namespace {
    constexpr int kBarWidth = 50;
}

void ConsoleVisualizer::clear() const {
    std::cout << "\x1B[2J\x1B[H";
}

void ConsoleVisualizer::showHeader(const std::string& title) const {
    std::cout << "========================================\n";
    std::cout << title << '\n';
    std::cout << "========================================\n";
}

void ConsoleVisualizer::showMenu() const {
    std::cout << "1 - Bubble Sort\n";
    std::cout << "2 - Quick Sort\n";
    std::cout << "3 - Insertion Sort\n";
    std::cout << "4 - Selection Sort\n";
    std::cout << "5 - Merge Sort\n";
    std::cout << "a - choose algorithm\n";
    std::cout << "g - generate new array\n";
    std::cout << "+ - increase array size\n";
    std::cout << "- - decrease array size\n";
    std::cout << "> - faster\n";
    std::cout << "< - slower\n";
    std::cout << "s - sort array\n";
    std::cout << "q - quit\n";
}

void ConsoleVisualizer::render(const std::vector<int>& data,
                               std::size_t highlightA,
                               std::size_t highlightB,
                               const std::string& message) const {
    clear();
    showHeader("Sorting Visualizer");
    std::cout << message << "\n\n";

    if (data.empty()) {
        std::cout << "(array is empty)\n";
        return;
    }

    const int maxValue = *std::max_element(data.begin(), data.end());
    for (std::size_t i = 0; i < data.size(); ++i) {
        int barLength = maxValue > 0 ? static_cast<int>((static_cast<double>(data[i]) / maxValue) * kBarWidth) : 1;
        barLength = std::max(1, barLength);

        std::cout << (i == highlightA || i == highlightB ? ">" : " ");
        std::cout << "[" << i << "] ";
        for (int j = 0; j < barLength; ++j) {
            std::cout << '#';
        }
        std::cout << " (" << data[i] << ")\n";
    }
}

void ConsoleVisualizer::pauseHint() const {
    std::cout << "\nPress Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}
