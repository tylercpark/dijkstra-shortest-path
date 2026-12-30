//Tyler Park ASU
//0 indexed stack
#include "stack.h"
STACK* initializeStack(int capacity){
    STACK *pStack = (STACK*) calloc(1, sizeof(STACK));
    if(pStack == nullptr){
        return nullptr;
    }
    pStack->arr = (int*) calloc(capacity+1, sizeof(int));
    if(pStack->arr == nullptr){
        free(pStack);
        return nullptr;
    }
    pStack->top = -1; //top is index of top element, -1 means empty
    pStack->capacity = capacity;
    return pStack;
}
void freeStack(STACK *pStack){
    free(pStack->arr);
    free(pStack);
}
void push(STACK *pStack, int num){
    if(pStack->top == pStack->capacity-1){
        fprintf(stderr, "Stack is at capacity\n");
        return;
    }
    pStack->arr[++(pStack->top)] = num;

}
int pop(STACK *pStack){
    if(pStack->top == -1){
        fprintf(stderr, "Stack is empty\n");
        return -1;
    }
    return pStack->arr[(pStack->top)--];
}
bool isEmpty(STACK *pStack){
    return pStack->top == -1;
}