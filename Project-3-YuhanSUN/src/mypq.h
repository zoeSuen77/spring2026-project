#ifndef MYPQ_H
#define MYPQ_H

#include <vector>
#include <functional>
#include <stdexcept>

/**
 * @file mypq.h
 * @brief Priority Queue implementation using min-heap
 * @details Generic priority queue supporting custom comparators
 */

template <typename T, typename Compare = std::less<T>>
class PriorityQueue {
private:
    std::vector<T> heap;
    Compare compare;

    /**
     * @brief Restore heap property by moving element up
     * @param index Index of element to heapify up
     */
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

    /**
     * @brief Restore heap property by moving element down
     * @param index Index of element to heapify down
     */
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
    /**
     * @brief Constructor
     */
    PriorityQueue() = default;

    /**
     * @brief Check if queue is empty
     * @return true if empty, false otherwise
     */
    bool empty() const {
        return heap.empty();
    }

    /**
     * @brief Get size of priority queue
     * @return Number of elements in queue
     */
    size_t size() const {
        return heap.size();
    }

    /**
     * @brief Get top element (highest priority)
     * @return Reference to top element
     * @throw std::underflow_error if queue is empty
     */
    const T& top() const {
        if (heap.empty()) {
            throw std::underflow_error("Priority queue is empty");
        }
        return heap[0];
    }

    /**
     * @brief Insert element into priority queue
     * @param value Element to insert
     */
    void push(const T& value) {
        heap.push_back(value);
        heapifyUp(heap.size() - 1);
    }

    /**
     * @brief Remove and return top element
     * @throw std::underflow_error if queue is empty
     */
    T pop() {
        if (heap.empty()) {
            throw std::underflow_error("Priority queue is empty");
        }
        T top = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) {
            heapifyDown(0);
        }
        return top;
    }

    /**
     * @brief Clear the priority queue
     */
    void clear() {
        heap.clear();
    }
};

#endif // MYPQ_H
