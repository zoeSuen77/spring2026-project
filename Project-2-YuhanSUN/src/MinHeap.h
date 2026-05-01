#ifndef MINHEAP_H
#define MINHEAP_H

#include <vector>
#include "HuffmanNode.h"

class MinHeap {
private:
    std::vector<HuffmanNode*> heap;
    void minHeapify(int i);
    void buildMinHeap();
public:
    MinHeap();
    void insert(HuffmanNode* node);
    HuffmanNode* extractMin();
    bool isEmpty();
    int size();
};

#endif