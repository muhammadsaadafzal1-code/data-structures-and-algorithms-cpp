#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

// Binary min-heap used as a priority queue: the smallest element is
// always at the top. Stored in an array where the children of index i
// live at 2i+1 and 2i+2, so push/pop are O(log n).
template <typename T>
class MinHeap {
private:
    std::vector<T> heap;

    void bubbleUp(std::size_t index) {
        while (index > 0) {
            std::size_t parent = (index - 1) / 2;
            if (heap[parent] <= heap[index]) break;
            std::swap(heap[parent], heap[index]);
            index = parent;
        }
    }

    void bubbleDown(std::size_t index) {
        while (true) {
            std::size_t left = index * 2 + 1;
            std::size_t right = index * 2 + 2;
            std::size_t smallest = index;
            if (left < heap.size() && heap[left] < heap[smallest]) {
                smallest = left;
            }
            if (right < heap.size() && heap[right] < heap[smallest]) {
                smallest = right;
            }
            if (smallest == index) break;
            std::swap(heap[index], heap[smallest]);
            index = smallest;
        }
    }

public:
    void push(const T& value) {
        heap.push_back(value);
        bubbleUp(heap.size() - 1);
    }

    T pop() {
        if (heap.empty()) throw std::out_of_range("pop on empty heap");
        T top = heap.front();
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) bubbleDown(0);
        return top;
    }

    const T& top() const {
        if (heap.empty()) throw std::out_of_range("top on empty heap");
        return heap.front();
    }

    std::size_t size() const { return heap.size(); }
    bool empty() const { return heap.empty(); }
};
