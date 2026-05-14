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

    // Для неинтерактивного режима и тестов
    void runNonInteractive();
    void setArraySize(std::size_t size);
    void setSpeed(int speed);
    void setCurrentType(SortType type);
    void setData(const std::vector<int>& data);

    std::size_t getArraySize() const { return arraySize_; }
    int getSpeed() const { return speedMs_; }
    SortType getCurrentType() const { return currentType_; }
    const std::vector<int>& getData() const { return data_; }
    void regenerateArray();

private:
    ConsoleVisualizer visualizer_;
    std::vector<int> data_;
    std::mt19937 rng_;
    SortType currentType_;
    std::size_t arraySize_;
    int speedMs_;
    int minValue_;
    int maxValue_;

    void chooseAlgorithm();
    void changeSize(int delta);
    void changeSpeed(int delta);
    void sortCurrentArray(bool interactive = true);
    void waitForEnter() const;
    std::string readLine() const;
    static std::string trim(const std::string& s);
};