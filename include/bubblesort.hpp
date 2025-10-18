#pragma once
#include <vector>
#include <functional>
#include <algorithm>

// Stable Bubble Sort with early-exit and comparator
// Returns number of swaps performed

template <typename T, typename Compare>
size_t bubbleSort(std::vector<T>& arr, Compare comp) {
    size_t n = arr.size();
    size_t swapCount = 0;
    if (n <= 1) return 0;
    bool swapped;
    for (size_t i = 0; i < n - 1; ++i) {
        swapped = false;
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (comp(arr[j + 1], arr[j])) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
                ++swapCount;
            }
        }
        if (!swapped) break;
    }
    return swapCount;
}
