#pragma once

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

// Sorting, searching and dynamic-programming algorithms, each written
// out explicitly so the mechanics are visible (no std::sort shortcuts).

namespace algorithms {

// ---------- searching ----------

template <typename T>
int linearSearch(const std::vector<T>& values, const T& target) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i] == target) return static_cast<int>(i);
    }
    return -1;
}

// Requires the input to be sorted. Halves the search space each step.
template <typename T>
int binarySearch(const std::vector<T>& values, const T& target) {
    int low = 0;
    int high = static_cast<int>(values.size()) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (values[static_cast<std::size_t>(mid)] == target) return mid;
        if (values[static_cast<std::size_t>(mid)] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// ---------- sorting (all sort ascending, in place) ----------

template <typename T>
void bubbleSort(std::vector<T>& values) {
    for (std::size_t i = 0; i + 1 < values.size(); ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < values.size() - i; ++j) {
            if (values[j] > values[j + 1]) {
                std::swap(values[j], values[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;  // already sorted
    }
}

template <typename T>
void selectionSort(std::vector<T>& values) {
    for (std::size_t i = 0; i + 1 < values.size(); ++i) {
        std::size_t smallest = i;
        for (std::size_t j = i + 1; j < values.size(); ++j) {
            if (values[j] < values[smallest]) smallest = j;
        }
        std::swap(values[i], values[smallest]);
    }
}

template <typename T>
void insertionSort(std::vector<T>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        T key = values[i];
        std::size_t j = i;
        while (j > 0 && values[j - 1] > key) {
            values[j] = values[j - 1];
            --j;
        }
        values[j] = key;
    }
}

namespace detail {
template <typename T>
void merge(std::vector<T>& values, std::size_t left, std::size_t mid,
           std::size_t right) {
    std::vector<T> merged;
    std::size_t i = left, j = mid;
    while (i < mid && j < right) {
        merged.push_back(values[i] <= values[j] ? values[i++] : values[j++]);
    }
    while (i < mid) merged.push_back(values[i++]);
    while (j < right) merged.push_back(values[j++]);
    for (std::size_t k = 0; k < merged.size(); ++k) values[left + k] = merged[k];
}

template <typename T>
void mergeSortRange(std::vector<T>& values, std::size_t left,
                    std::size_t right) {
    if (right - left <= 1) return;
    std::size_t mid = left + (right - left) / 2;
    mergeSortRange(values, left, mid);
    mergeSortRange(values, mid, right);
    merge(values, left, mid, right);
}

template <typename T>
void quickSortRange(std::vector<T>& values, int low, int high) {
    if (low >= high) return;
    // Median-of-three pivot keeps sorted input from going quadratic.
    int mid = low + (high - low) / 2;
    if (values[static_cast<std::size_t>(mid)] <
        values[static_cast<std::size_t>(low)]) {
        std::swap(values[static_cast<std::size_t>(mid)],
                  values[static_cast<std::size_t>(low)]);
    }
    if (values[static_cast<std::size_t>(high)] <
        values[static_cast<std::size_t>(low)]) {
        std::swap(values[static_cast<std::size_t>(high)],
                  values[static_cast<std::size_t>(low)]);
    }
    if (values[static_cast<std::size_t>(high)] <
        values[static_cast<std::size_t>(mid)]) {
        std::swap(values[static_cast<std::size_t>(high)],
                  values[static_cast<std::size_t>(mid)]);
    }
    T pivot = values[static_cast<std::size_t>(mid)];

    int i = low, j = high;
    while (i <= j) {
        while (values[static_cast<std::size_t>(i)] < pivot) ++i;
        while (values[static_cast<std::size_t>(j)] > pivot) --j;
        if (i <= j) {
            std::swap(values[static_cast<std::size_t>(i)],
                      values[static_cast<std::size_t>(j)]);
            ++i;
            --j;
        }
    }
    quickSortRange(values, low, j);
    quickSortRange(values, i, high);
}
}  // namespace detail

template <typename T>
void mergeSort(std::vector<T>& values) {
    detail::mergeSortRange(values, 0, values.size());
}

template <typename T>
void quickSort(std::vector<T>& values) {
    if (!values.empty()) {
        detail::quickSortRange(values, 0,
                               static_cast<int>(values.size()) - 1);
    }
}

// ---------- dynamic programming ----------

// Memoised Fibonacci: O(n) instead of the exponential naive recursion.
inline long long fibonacci(int n) {
    if (n < 2) return n;
    std::vector<long long> memo(static_cast<std::size_t>(n) + 1, -1);
    memo[0] = 0;
    memo[1] = 1;
    for (int i = 2; i <= n; ++i) {
        memo[static_cast<std::size_t>(i)] =
            memo[static_cast<std::size_t>(i - 1)] +
            memo[static_cast<std::size_t>(i - 2)];
    }
    return memo[static_cast<std::size_t>(n)];
}

// 0/1 knapsack: maximum value fitting in `capacity`.
inline int knapsack(const std::vector<int>& weights,
                    const std::vector<int>& values, int capacity) {
    std::vector<int> dp(static_cast<std::size_t>(capacity) + 1, 0);
    for (std::size_t item = 0; item < weights.size(); ++item) {
        // Walk capacities backwards so each item is used at most once.
        for (int c = capacity; c >= weights[item]; --c) {
            dp[static_cast<std::size_t>(c)] =
                std::max(dp[static_cast<std::size_t>(c)],
                         dp[static_cast<std::size_t>(c - weights[item])] +
                             values[item]);
        }
    }
    return dp[static_cast<std::size_t>(capacity)];
}

// Longest common subsequence length, classic 2-D DP table.
inline int longestCommonSubsequence(const std::string& a,
                                    const std::string& b) {
    std::vector<std::vector<int>> dp(
        a.size() + 1, std::vector<int>(b.size() + 1, 0));
    for (std::size_t i = 1; i <= a.size(); ++i) {
        for (std::size_t j = 1; j <= b.size(); ++j) {
            dp[i][j] = (a[i - 1] == b[j - 1])
                           ? dp[i - 1][j - 1] + 1
                           : std::max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[a.size()][b.size()];
}

}  // namespace algorithms
