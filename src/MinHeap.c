#include <stdlib.h>
#include "MinHeap.h"

void heap_insert(MinHeap *q, Node *node){
    if(q->size == q->capacity){
        fprintf(stderr, "Erro: A fila de prioridade está cheia. Não é possível inserir mais elementos.\n");
        return;
    }
    q->data[q->size] = node;
    int i = q->size;
    q->size++;

    siftup(q, i);
}

MinHeap *create_min_heap(unsigned int capacity){
    MinHeap *min_heap = (MinHeap *)malloc(sizeof(MinHeap));
    if(min_heap == NULL){
        perror("Erro ao alocar memória para a MinHeap.");
        return NULL;
    }
    min_heap->size = 0;
    min_heap->capacity = capacity;
    min_heap->data = (Node **)malloc(capacity * sizeof(Node *));
    if(min_heap->data == NULL){
        perror("Erro ao alocar memória para os dados da MinHeap.");
        free(min_heap);
        return NULL;
    }
    return min_heap;
}

void siftup(MinHeap *q, int i){
    while(i > 0 && q->data[(i - 1) / 2]->freq > q->data[i]->freq){
        swap_nodes(&q->data[i], &q->data[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void swap_nodes(Node **a, Node **b){
    Node *tmp = *a;
    *a = *b;
    *b = tmp;
}

void min_heapify(MinHeap *q, unsigned int i){
    unsigned int left = 2*i + 1;
    unsigned int right = 2*i +2;
    unsigned int smallest = i;

    if(left < q->size && q->data[left]->freq < q->data[smallest]->freq){
        smallest = left;
    }

    if(right < q->size && q->data[right]->freq < q->data[smallest]->freq){
        smallest = right;
    }

    if(smallest != i){
        swap_nodes(&q->data[i], &q->data[smallest]);
        min_heapify(q,smallest);
    }
}

Node *heap_peek_min(MinHeap *q){
    if(q->size == 0){
        return NULL;
    }
    return q->data[0];
}

Node *heap_extract_min(MinHeap *q){
    if(q->size == 0){
        return NULL;
    }

    Node *min_node = q->data[0];
    q->data[0] = q->data[q->size - 1];
    q->size --;
    min_heapify(q, 0);
    return min_node;
}

void build_min_heap(MinHeap *q){
    for(int i = (q->size / 2) - 1; i >= 0; i--){
        if(q->size < 2) return;
        min_heapify(q, i);
    }
}

void free_min_heap(MinHeap *q){
    if(q == NULL){
        return;
    }
    free(q->data);
    free(q);
}