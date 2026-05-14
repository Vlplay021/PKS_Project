#include "App.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <thread>

namespace {
    int clampInt(int value, int low, int high) {
        return std::max(low, std::min(value, high));
    }
}

App::App()
    : rng_(std::random_device{}()),
      currentType_(SortType::Bubble),
      arraySize_(15),
      speedMs_(120),
      minValue_(1),
      maxValue_(99) {
    regenerateArray();
}

void App::setArraySize(std::size_t size) {
    arraySize_ = clampInt(static_cast<int>(size), 5, 50);
    regenerateArray();
}

void App::setSpeed(int speed) {
    speedMs_ = clampInt(speed, 10, 1000);
}

void App::setCurrentType(SortType type) {
    currentType_ = type;
}

void App::setData(const std::vector<int>& data) {
    data_ = data;
    arraySize_ = data_.size();
    // Не меняем minValue_/maxValue_ для простоты
}

std::string App::trim(const std::string& s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return {};
    }
    const auto last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

std::string App::readLine() const {
    std::string line;
    std::getline(std::cin, line);
    return line;
}

void App::waitForEnter() const {
    std::cout << "Press Enter...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

void App::regenerateArray() {
    std::uniform_int_distribution<int> dist(minValue_, maxValue_);
    data_.clear();
    data_.reserve(arraySize_);
    for (std::size_t i = 0; i < arraySize_; ++i) {
        data_.push_back(dist(rng_));
    }
}

void App::chooseAlgorithm() {
    visualizer_.clear();
    visualizer_.showHeader("Choose algorithm");
    std::cout << "1 - Bubble Sort\n";
    std::cout << "2 - Quick Sort\n";
    std::cout << "3 - Insertion Sort\n";
    std::cout << "4 - Selection Sort\n";
    std::cout << "5 - Merge Sort\n";
    std::cout << "Enter number: ";

    const std::string input = trim(readLine());
    if (input.empty()) {
        return;
    }

    switch (input[0]) {
        case '1': currentType_ = SortType::Bubble; break;
        case '2': currentType_ = SortType::Quick; break;
        case '3': currentType_ = SortType::Insertion; break;
        case '4': currentType_ = SortType::Selection; break;
        case '5': currentType_ = SortType::Merge; break;
        default: break;
    }
}

void App::changeSize(int delta) {
    const int newSize = clampInt(static_cast<int>(arraySize_) + delta, 5, 50);
    arraySize_ = static_cast<std::size_t>(newSize);
    regenerateArray();
}

void App::changeSpeed(int delta) {
    speedMs_ = clampInt(speedMs_ + delta, 10, 1000);
}

void App::sortCurrentArray(bool interactive) {
    auto algorithm = SortAlgorithmFactory::create(currentType_);
    const std::string title = algorithm->name();

    auto onUpdate = [this, title, interactive](const std::vector<int>& current, std::size_t a, std::size_t b, const std::string& state) {
        if (interactive) {
            visualizer_.render(current, a, b, title + " | " + state);
            std::this_thread::sleep_for(std::chrono::milliseconds(speedMs_));
        }
    };

    if (interactive) {
        visualizer_.render(data_, 0, 0, title + " | start");
        std::this_thread::sleep_for(std::chrono::milliseconds(speedMs_));
    }

    algorithm->sort(data_, onUpdate);

    if (interactive) {
        visualizer_.render(data_, data_.size(), data_.size(), title + " | finished");
        std::cout << "\nSorting completed.\n";
        waitForEnter();
    } else {
        std::cout << "Sorted array: ";
        for (size_t i = 0; i < data_.size(); ++i) {
            std::cout << data_[i] << (i+1 == data_.size() ? "\n" : " ");
        }
    }
}

void App::runNonInteractive() {
    sortCurrentArray(false);
}

void App::run() {
    bool running = true;
    while (running) {
        visualizer_.clear();
        visualizer_.showHeader("Sorting Visualizer");
        std::cout << "Current algorithm: " << SortAlgorithmFactory::nameOf(currentType_) << '\n';
        std::cout << "Array size: " << arraySize_ << '\n';
        std::cout << "Speed: " << speedMs_ << " ms\n\n";
        visualizer_.render(data_, data_.size(), data_.size(), "Preview");
        std::cout << "\n\n";
        visualizer_.showMenu();
        std::cout << "\nEnter command: ";

        const std::string input = trim(readLine());
        if (input.empty()) {
            continue;
        }

        const char cmd = static_cast<char>(std::tolower(static_cast<unsigned char>(input[0])));
        switch (cmd) {
            case '1': currentType_ = SortType::Bubble; break;
            case '2': currentType_ = SortType::Quick; break;
            case '3': currentType_ = SortType::Insertion; break;
            case '4': currentType_ = SortType::Selection; break;
            case '5': currentType_ = SortType::Merge; break;
            case 'a': chooseAlgorithm(); break;
            case 'g': regenerateArray(); break;
            case '+': changeSize(5); break;
            case '-': changeSize(-5); break;
            case '>': changeSpeed(-20); break;
            case '<': changeSpeed(20); break;
            case 's': sortCurrentArray(true); break;
            case 'q': running = false; break;
            default: break;
        }
    }
}