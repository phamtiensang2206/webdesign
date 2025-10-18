#pragma once
#include <string>
#include <chrono>

struct TemperatureRecord {
    std::chrono::system_clock::time_point timestamp;
    double celsius;
};

std::string formatTime(const std::chrono::system_clock::time_point& tp);

