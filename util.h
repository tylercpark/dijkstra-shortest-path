//Tyler Park ASU
#ifndef UTIL_H
#define UTIL_H
#include "data_structures.h"
#include<iostream>
    void nodeToADJ(NODE **ADJ, NODE *node, int flag);
    void printADJ(NODE **ADJ, int n);
    bool valid(int check, int n);
    bool invalidPrint(int n, int arg, int source, int dest, int recentSource, int recentDest);
#endif