#include "stats.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_map>

DescriptiveStats computeStats(const std::vector<double>& values) {
    DescriptiveStats s{};
    s.count = values.size();
    if (values.empty()) return s;

    s.min = *std::min_element(values.begin(), values.end());
    s.max = *std::max_element(values.begin(), values.end());

    long double sum = 0.0;
    for (double v : values) sum += v;
    s.mean = static_cast<double>(sum / static_cast<long double>(values.size()));

    std::vector<double> sorted = values;
    std::sort(sorted.begin(), sorted.end());
    size_t n = sorted.size();
    if (n % 2 == 1) s.median = sorted[n / 2];
    else s.median = (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0;

    // mode
    std::unordered_map<double, size_t> freq;
    size_t bestCount = 0;
    double bestValue = 0.0;
    for (double v : values) {
        size_t c = ++freq[v];
        if (c > bestCount) {
            bestCount = c;
            bestValue = v;
        }
    }
    if (bestCount > 1) s.mode = bestValue; // only if repeats

    // stddev (population)
    long double sq = 0.0;
    for (double v : values) {
        long double d = static_cast<long double>(v) - s.mean;
        sq += d * d;
    }
    s.stddev = static_cast<double>(std::sqrt(sq / static_cast<long double>(values.size())));
    return s;
}
