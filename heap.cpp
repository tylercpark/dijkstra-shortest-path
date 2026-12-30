//Tyler Park ASU
#include "heap.h"
int parent(int i){
    return i/2;
}
int left(int i){
    return i*2;
}
int right(int i){
    return i*2+1;
}
HEAP* initializeHeap(int capacity){
    HEAP *pHeap = (HEAP*) calloc(1, sizeof(HEAP));
    if(pHeap == nullptr){
        return nullptr;
    }
    pHeap->H = (ELEMENT**) calloc(capacity+1, sizeof(ELEMENT*));
    if(pHeap->H == nullptr){
        free(pHeap);
        return nullptr;
    }
    pHeap->size = 0;
    pHeap->capacity = capacity;
    return pHeap;
}
void freeHeap(HEAP *pHeap){
    free(pHeap->H);
    free(pHeap);
}
void heapify(HEAP *pHeap, int i){
    int smallest = i;
    int l = left(i);
    int r = right(i);
    if(l <= pHeap->size && pHeap->H[l]->key < pHeap->H[smallest]->key){
        smallest = l;
    }
    //if left is smaller, record smallest
    if(r <= pHeap->size && pHeap->H[r]->key < pHeap->H[smallest]->key){
        smallest = r;
    }
    //if right is smaller, record smallest
    if(smallest != i){
        swapHeap(pHeap, i, smallest);
        heapify(pHeap, smallest);
    }
    //if there is a smaller child, swap and heapify again
}

void insert(HEAP *pHeap, VERTEX *vertexToInsert){
    if(pHeap->size == pHeap->capacity){
        fprintf(stderr, "Heap is at capacity\n");
        return;
    }
    pHeap->size = pHeap->size + 1;   //increase size by 1
    pHeap->H[pHeap->size] = vertexToInsert;   //last element new one
    int i = pHeap->size;
    while(i>1 && pHeap->H[i]->key < pHeap->H[parent(i)]->key){
        //while key is smaller than parent key
        //swap and continue
        swapHeap(pHeap,i,parent(i));
        i = parent(i);
    }
    vertexToInsert->pos = i;
}
VERTEX* extractMin(HEAP *pHeap){
    if(pHeap->size == 0) return nullptr;
    VERTEX *result = pHeap->H[1];
    swapHeap(pHeap, 1, pHeap->size);
    //swap index of min element with max element
    pHeap->size = pHeap->size-1;
    //reduce heap size
    heapify(pHeap,1);
    result->pos = -1;
    //make it so smallest key vertex has pos=-1 (not in heap)
    return result;
}
void decreaseKey(HEAP *pHeap, VERTEX *vertex, double newKey){
    if(newKey > vertex->key){
        fprintf(stderr, "Cannot decrease to larger key\n");
        return;
    }
    vertex->key = newKey;
    if(vertex->pos == -1){
        fprintf(stderr, "DecreaseKey target vertex is not in heap\n");
        return;
    }
    int i = vertex->pos; //find position in heap (O(1))
    while(i > 1 && pHeap->H[i]->key < pHeap->H[parent(i)]->key){
        swapHeap(pHeap, i, parent(i));
        i = parent(i);
    }
}
void swapHeap(HEAP *pHeap, int i, int j){
    //swap vertex at index i and j
    auto temp = pHeap->H[i];
    pHeap->H[i] = pHeap->H[j];
    pHeap->H[j] = temp;
    //set positions to correct numbers
    pHeap->H[i]->pos = i;
    pHeap->H[j]->pos = j;
}
