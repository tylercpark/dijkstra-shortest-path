//Tyler Park ASU
#ifndef STACK_H
#define STACK_H
#include "data_structures.h"
#include<cstdio>
#include<cstdlib>
STACK* initializeStack(int capacity);
void freeStack(STACK *pStack);
void push(STACK *pStack, int num);
int pop(STACK *pStack);
bool isEmpty(STACK *pStack);
#endif