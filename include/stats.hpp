#pragma once
#include <vector>
#include <optional>

struct DescriptiveStats {
    size_t count{0};
    double min{0.0};
    double max{0.0};
    double mean{0.0};
    double median{0.0};
    std::optional<double> mode; // optional if no single mode
    double stddev{0.0};
};

DescriptiveStats computeStats(const std::vector<double>& values);
