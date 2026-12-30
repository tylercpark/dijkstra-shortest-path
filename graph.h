//Tyler Park ASU
#ifndef GRAPH_H
#define GRAPH_H
#include<cfloat>
#include "data_structures.h"
#include "heap.h"
#include "stack.h"
void computePath(ELEMENT **V, NODE **ADJ, int n, HEAP *pHeap, int source, int dest);
void printLength(ELEMENT **V, int s, int t);
void printPath(ELEMENT **V, STACK *pStack, int s, int t);
#endif