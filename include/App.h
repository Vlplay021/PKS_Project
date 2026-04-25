#pragma once

#include <cstddef>
#include <random>
#include <string>
#include <vector>

#include "ConsoleVisualizer.h"
#include "SortAlgorithmFactory.h"

class App {
public:
    App();
    void run();

private:
    ConsoleVisualizer visualizer_;
    std::vector<int> data_;
    std::mt19937 rng_;
    SortType currentType_;
    std::size_t arraySize_;
    int speedMs_;
    int minValue_;
    int maxValue_;

    void regenerateArray();
    void chooseAlgorithm();
    void changeSize(int delta);
    void changeSpeed(int delta);
    void sortCurrentArray();
    void waitForEnter() const;
    std::string readLine() const;
    static std::string trim(const std::string& s);
};
