#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <algorithm>

#include "record.hpp"
#include "csv.hpp"
#include "bubblesort.hpp"
#include "stats.hpp"
#include "moving_window.hpp"
#include "grouping.hpp"

static void printRecords(const std::vector<TemperatureRecord>& recs, size_t limit = 10) {
    size_t n = recs.size();
    for (size_t i = 0; i < std::min(n, limit); ++i) {
        std::cout << formatTime(recs[i].timestamp) << "," << recs[i].celsius << "\n";
    }
    if (n > limit) std::cout << "... (" << (n - limit) << " more)\n";
}

static std::vector<double> toValues(const std::vector<TemperatureRecord>& recs) {
    std::vector<double> v;
    v.reserve(recs.size());
    for (const auto& r : recs) v.push_back(r.celsius);
    return v;
}

static void usage(const char* prog) {
    std::cout << "Usage: " << prog << " <csv_path> [--sort asc|desc] [--window N]\n";
}

int main(int argc, char** argv) {
    if (argc < 2) { usage(argv[0]); return 1; }
    std::string path = argv[1];
    std::string sortOrder = "asc";
    size_t window = 3;

    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--sort" && i + 1 < argc) {
            sortOrder = argv[++i];
        } else if (arg == "--window" && i + 1 < argc) {
            window = static_cast<size_t>(std::stoul(argv[++i]));
        } else if (arg == "-h" || arg == "--help") {
            usage(argv[0]);
            return 0;
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            usage(argv[0]);
            return 1;
        }
    }

    try {
        auto records = loadTemperatureCsv(path);
        if (records.empty()) {
            std::cerr << "No records loaded." << std::endl;
            return 1;
        }
        std::cout << "Loaded " << records.size() << " records\n";

        // Sort
        std::vector<TemperatureRecord> sorted = records;
        size_t swaps = bubbleSort(sorted, [&](const TemperatureRecord& a, const TemperatureRecord& b){
            if (sortOrder == "asc") return a.celsius < b.celsius; else return a.celsius > b.celsius;
        });
        std::cout << "Bubble Sort swaps: " << swaps << "\n";
        std::cout << "First 10 sorted records (" << sortOrder << "):\n";
        printRecords(sorted, 10);

        // Stats
        auto values = toValues(records);
        auto s = computeStats(values);
        std::cout << "\nStats:\n";
        std::cout << "count=" << s.count << ", min=" << s.min << ", max=" << s.max
                  << ", mean=" << s.mean << ", median=" << s.median
                  << ", stddev=" << s.stddev;
        if (s.mode) std::cout << ", mode=" << *s.mode;
        std::cout << "\n";

        // Sliding window
        auto ma = computeSlidingAverage(values, window);
        std::cout << "\nFirst 10 moving averages (window=" << window << "):\n";
        for (size_t i = 0; i < std::min<size_t>(10, ma.size()); ++i) {
            std::cout << ma[i] << (i + 1 < std::min<size_t>(10, ma.size()) ? "," : "\n");
        }

        // Grouping by hour
        auto avgHour = averageByHour(records);
        std::cout << "\nAverage by hour (UTC):\n";
        for (const auto& kv : avgHour) {
            std::cout << kv.first << ": " << kv.second << "\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
