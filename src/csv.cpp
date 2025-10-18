#include "csv.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <locale>
#include <iomanip>
#include <ctime>

static std::chrono::system_clock::time_point parseIso8601(const std::string& s) {
    std::tm tm{};
    std::istringstream iss(s);
    iss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");
    if (iss.fail()) {
        throw std::runtime_error("Failed to parse datetime: " + s);
    }
    // Use timegm if available; fallback to manual UTC conversion
    std::time_t tt;
#ifdef _GNU_SOURCE
    tt = timegm(&tm);
#else
    // Save and force TZ to UTC to emulate timegm using mktime
    char* oldTz = std::getenv("TZ");
    std::string oldTzStr = oldTz ? std::string(oldTz) : std::string();
    setenv("TZ", "UTC", 1);
    tzset();
    tt = mktime(&tm);
    if (!oldTzStr.empty()) setenv("TZ", oldTzStr.c_str(), 1); else unsetenv("TZ");
    tzset();
#endif
    return std::chrono::system_clock::from_time_t(tt);
}

std::vector<TemperatureRecord> loadTemperatureCsv(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::vector<TemperatureRecord> records;
    std::string line;
    size_t lineNo = 0;

    while (std::getline(file, line)) {
        ++lineNo;
        if (line.empty()) continue;
        if (line[0] == '#') continue; // comment lines
        std::istringstream ss(line);
        std::string tsStr, tempStr;
        if (!std::getline(ss, tsStr, ',')) continue;
        if (!std::getline(ss, tempStr)) continue;
        try {
            TemperatureRecord rec{};
            rec.timestamp = parseIso8601(tsStr);
            rec.celsius = std::stod(tempStr);
            records.push_back(rec);
        } catch (const std::exception& e) {
            throw std::runtime_error("Parse error at line " + std::to_string(lineNo) + ": " + e.what());
        }
    }
    return records;
}
