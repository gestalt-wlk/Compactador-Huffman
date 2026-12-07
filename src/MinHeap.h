#ifndef MINHEAP_H  
#include "huffman.h"


#define MINHEAP_H  


typedef struct MinHeap{
    unsigned int size;
    unsigned int capacity;
    Node **data;
} MinHeap;

void heap_insert(MinHeap *q, Node *node);

MinHeap *create_min_heap(unsigned int capacity);

void swap_nodes(Node **a, Node **b);

void min_heapify(MinHeap *q, unsigned int i);

Node *heap_peek_min(MinHeap *q);

Node *heap_extract_min(MinHeap *q);

void build_min_heap(MinHeap *q);

void siftup(MinHeap *q, int i);

void free_min_heap(MinHeap *q);

#endif
