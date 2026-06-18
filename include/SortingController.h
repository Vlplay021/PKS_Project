#pragma once

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

#include "ISortingAlgorithm.h"

class SortingController {
public:
    using VisualizerCallback = std::function<void(const std::vector<int>&, size_t, size_t, const std::string&, bool)>;

    SortingController();
    ~SortingController();

    void start(const std::vector<int>& data, std::unique_ptr<ISortingAlgorithm> algorithm,
        VisualizerCallback visualizerCallback);

    void pause();
    void resume();
    void step();
    void stop();
    void setSpeedMs(int speedMs);
    bool isRunning() const;
    bool isPaused() const;
    bool isFinished() const;

private:
    void sortingThread();
    void algorithmCallback(const std::vector<int>& data, size_t a, size_t b, const std::string& msg);

    std::unique_ptr<ISortingAlgorithm> algorithm_;
    std::vector<int> data_;
    VisualizerCallback visualizer_;

    std::thread worker_;
    std::mutex mtx_;
    std::condition_variable cv_;

    std::atomic<bool> shouldStop_;
    std::atomic<bool> paused_;
    std::atomic<bool> stepRequest_;
    std::atomic<int> speedMs_;
    std::atomic<bool> finished_;
    bool sortingActive_;
};