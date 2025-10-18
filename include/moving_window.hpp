#pragma once
#include <deque>
#include <vector>

class MovingAverage {
public:
    explicit MovingAverage(size_t windowSize) : windowSize_(windowSize) {}
    void add(double value) {
        window_.push_back(value);
        sum_ += value;
        if (window_.size() > windowSize_) {
            sum_ -= window_.front();
            window_.pop_front();
        }
    }
    bool full() const { return window_.size() == windowSize_; }
    size_t size() const { return window_.size(); }
    double average() const { return window_.empty() ? 0.0 : sum_ / static_cast<double>(window_.size()); }
    const std::deque<double>& data() const { return window_; }
private:
    size_t windowSize_;
    std::deque<double> window_;
    double sum_{0.0};
};

std::vector<double> computeSlidingAverage(const std::vector<double>& values, size_t windowSize);
