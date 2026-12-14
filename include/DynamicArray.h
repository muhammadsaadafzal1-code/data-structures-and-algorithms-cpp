#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

// A resizable array implemented from scratch with raw dynamic memory.
// Doubling the capacity on growth keeps pushBack() amortised O(1).
template <typename T>
class DynamicArray {
private:
    T* data;
    std::size_t count;
    std::size_t capacity;

    void grow() {
        std::size_t newCapacity = capacity == 0 ? 4 : capacity * 2;
        T* next = new T[newCapacity];
        for (std::size_t i = 0; i < count; ++i) next[i] = std::move(data[i]);
        delete[] data;
        data = next;
        capacity = newCapacity;
    }

public:
    DynamicArray() : data(nullptr), count(0), capacity(0) {}
    ~DynamicArray() { delete[] data; }

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    void pushBack(const T& value) {
        if (count == capacity) grow();
        data[count++] = value;
    }

    void popBack() {
        if (count == 0) throw std::out_of_range("popBack on empty array");
        --count;
    }

    void insert(std::size_t index, const T& value) {
        if (index > count) throw std::out_of_range("insert index out of range");
        if (count == capacity) grow();
        for (std::size_t i = count; i > index; --i) data[i] = data[i - 1];
        data[index] = value;
        ++count;
    }

    void erase(std::size_t index) {
        if (index >= count) throw std::out_of_range("erase index out of range");
        for (std::size_t i = index; i + 1 < count; ++i) data[i] = data[i + 1];
        --count;
    }

    T& at(std::size_t index) {
        if (index >= count) throw std::out_of_range("index out of range");
        return data[index];
    }
    const T& at(std::size_t index) const {
        if (index >= count) throw std::out_of_range("index out of range");
        return data[index];
    }
    T& operator[](std::size_t index) { return data[index]; }
    const T& operator[](std::size_t index) const { return data[index]; }

    std::size_t size() const { return count; }
    bool empty() const { return count == 0; }

    int indexOf(const T& value) const {
        for (std::size_t i = 0; i < count; ++i) {
            if (data[i] == value) return static_cast<int>(i);
        }
        return -1;
    }
};
