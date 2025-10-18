#include "moving_window.hpp"

std::vector<double> computeSlidingAverage(const std::vector<double>& values, size_t windowSize) {
    std::vector<double> result;
    if (windowSize == 0) return result;
    result.reserve(values.size());
    MovingAverage ma(windowSize);
    for (double v : values) {
        ma.add(v);
        if (ma.full()) result.push_back(ma.average());
        else result.push_back(ma.average()); // still output partial average for early items
    }
    return result;
}
