//Tyler Park ASU
#ifndef HEAP_H
#define HEAP_H
#include "data_structures.h"
#include<cstdio>
#include<cstdlib>
int parent(int i);
int left(int i);
int right(int i);
void heapify(HEAP *pHeap, int i);
void insert(HEAP *pHeap, VERTEX *vertexToInsert);
VERTEX* extractMin(HEAP *pHeap);
void decreaseKey(HEAP *pHeap, VERTEX *vertex, double newKey);
void swapHeap(HEAP *pHeap, int i, int j);
HEAP* initializeHeap(int capacity);
void freeHeap(HEAP *pHeap);
#endif