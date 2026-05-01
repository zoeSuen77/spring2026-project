#include "MinHeap.h"
#include <algorithm>

MinHeap::MinHeap() {}

void MinHeap::minHeapify(int i) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;
    if (left < (int)heap.size() && heap[left]->freq < heap[smallest]->freq) smallest = left;
    if (right < (int)heap.size() && heap[right]->freq < heap[smallest]->freq) smallest = right;
    if (smallest != i) {
        std::swap(heap[i], heap[smallest]);
        minHeapify(smallest);
    }
}

void MinHeap::buildMinHeap() {
    for (int i = (int)heap.size() / 2 - 1; i >= 0; --i) {
        minHeapify(i);
    }
}

void MinHeap::insert(HuffmanNode* node) {
    heap.push_back(node);
    int i = (int)heap.size() - 1;
    while (i > 0 && heap[(i-1)/2]->freq > heap[i]->freq) {
        std::swap(heap[i], heap[(i-1)/2]);
        i = (i-1)/2;
    }
}

HuffmanNode* MinHeap::extractMin() {
    if (heap.empty()) return nullptr;
    HuffmanNode* min = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) minHeapify(0);
    return min;
}

bool MinHeap::isEmpty() {
    return heap.empty();
}

int MinHeap::size() {
    return (int)heap.size();
}