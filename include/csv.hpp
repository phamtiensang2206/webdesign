#pragma once
#include <vector>
#include <string>
#include "record.hpp"

// CSV format: ISO8601 datetime, temperature_celsius
// Example: 2025-10-18T00:05:00,24.3

std::vector<TemperatureRecord> loadTemperatureCsv(const std::string& path);
