#pragma once
#include <map>
#include <vector>
#include <string>
#include "record.hpp"

// Group by hour string (e.g., "00", "01", ... "23") and average celsius
std::map<std::string, double> averageByHour(const std::vector<TemperatureRecord>& records);
