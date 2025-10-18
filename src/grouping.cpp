#include "grouping.hpp"
#include <iomanip>
#include <sstream>

static std::string hourKey(const std::chrono::system_clock::time_point& tp) {
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    std::tm tm = *std::gmtime(&tt);
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << tm.tm_hour;
    return oss.str();
}

std::map<std::string, double> averageByHour(const std::vector<TemperatureRecord>& records) {
    std::map<std::string, double> sum;
    std::map<std::string, size_t> cnt;
    for (const auto& r : records) {
        auto key = hourKey(r.timestamp);
        sum[key] += r.celsius;
        cnt[key] += 1;
    }
    std::map<std::string, double> avg;
    for (const auto& kv : sum) {
        const auto& key = kv.first;
        avg[key] = kv.second / static_cast<double>(cnt[key]);
    }
    return avg;
}
