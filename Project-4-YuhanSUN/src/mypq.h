#ifndef MYPQ_H
#define MYPQ_H

#include <vector>
#include <stdexcept>
#include <functional>

/**
 * @file mypq.h
 * @brief Simple priority queue implementation using a binary heap
 * @details This priority queue is a min-heap by default and supports custom comparators.
 */

template <typename T, typename Compare = std::less<T>>
class PriorityQueue {
private:
    std::vector<T> heap;
    Compare compare;

    void heapifyUp(size_t index) {
        while (index > 0) {
            size_t parent = (index - 1) / 2;
            if (!compare(heap[index], heap[parent])) {
                break;
            }
            std::swap(heap[index], heap[parent]);
            index = parent;
        }
    }

    void heapifyDown(size_t index) {
        size_t size = heap.size();
        while (true) {
            size_t smallest = index;
            size_t left = 2 * index + 1;
            size_t right = 2 * index + 2;

            if (left < size && compare(heap[left], heap[smallest])) {
                smallest = left;
            }
            if (right < size && compare(heap[right], heap[smallest])) {
                smallest = right;
            }
            if (smallest == index) {
                break;
            }
            std::swap(heap[index], heap[smallest]);
            index = smallest;
        }
    }

public:
    PriorityQueue() = default;

    bool empty() const {
        return heap.empty();
    }

    size_t size() const {
        return heap.size();
    }

    const T& top() const {
        if (heap.empty()) {
            throw std::underflow_error("Priority queue is empty");
        }
        return heap[0];
    }

    void push(const T& value) {
        heap.push_back(value);
        heapifyUp(heap.size() - 1);
    }

    T pop() {
        if (heap.empty()) {
            throw std::underflow_error("Priority queue is empty");
        }
        T result = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            heapifyDown(0);
        }
        return result;
    }

    void clear() {
        heap.clear();
    }
};

#endif // MYPQ_H
