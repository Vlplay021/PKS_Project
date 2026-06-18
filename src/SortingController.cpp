#include "SortingController.h"

#include <chrono>
#include <thread>

SortingController::SortingController()
    : shouldStop_(false), paused_(false), stepRequest_(false), speedMs_(120), finished_(false), sortingActive_(false) {
}

SortingController::~SortingController() {
    stop();
    if (worker_.joinable()) worker_.join();
}

void SortingController::start(const std::vector<int>& data, std::unique_ptr<ISortingAlgorithm> algorithm,
    VisualizerCallback visualizerCallback) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (sortingActive_) return;

    shouldStop_ = false;
    paused_ = false;
    stepRequest_ = false;
    finished_ = false;
    data_ = data;
    algorithm_ = std::move(algorithm);
    visualizer_ = std::move(visualizerCallback);
    sortingActive_ = true;

    if (worker_.joinable()) worker_.join();
    worker_ = std::thread(&SortingController::sortingThread, this);
}

void SortingController::pause() {
    paused_ = true;
}

void SortingController::resume() {
    paused_ = false;
    stepRequest_ = false;
    cv_.notify_one();
}

void SortingController::step() {
    if (paused_) {
        stepRequest_ = true;
        cv_.notify_one();
    }
}

void SortingController::stop() {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        if (!sortingActive_) return;
        shouldStop_ = true;
        paused_ = false;
        stepRequest_ = false;
    }
    cv_.notify_all();
    if (worker_.joinable()) worker_.join();
    sortingActive_ = false;
    finished_ = false;
}

void SortingController::setSpeedMs(int speedMs) {
    speedMs_ = speedMs;
}

bool SortingController::isRunning() const {
    return sortingActive_ && !finished_ && !shouldStop_;
}

bool SortingController::isPaused() const {
    return paused_ && sortingActive_ && !finished_;
}

bool SortingController::isFinished() const {
    return finished_;
}

void SortingController::sortingThread() {
    auto onUpdate = [this](const std::vector<int>& data, size_t a, size_t b, const std::string& msg) {
        algorithmCallback(data, a, b, msg);
        };

    try {
        algorithm_->sort(data_, onUpdate);
        finished_ = true;
        paused_ = false;
        if (visualizer_) {
            visualizer_(data_, data_.size(), data_.size(), "Sorting finished", true);
        }
    }
    catch (...) {
        
    }
    sortingActive_ = false;
}

void SortingController::algorithmCallback(const std::vector<int>& data, size_t a, size_t b, const std::string& msg) {
    if (visualizer_) {
        visualizer_(data, a, b, msg, false);
    }

    std::unique_lock<std::mutex> lock(mtx_);
    while (paused_ && !shouldStop_ && !finished_) {
        if (stepRequest_) {
            stepRequest_ = false;
            break;
        }
        cv_.wait(lock);
    }
    lock.unlock();

    int delay = speedMs_.load();
    if (delay > 0 && !shouldStop_ && !finished_) {
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }
}