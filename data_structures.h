//Tyler Park ASU
#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H
enum COLOR {WHITE, GRAY, BLACK};
typedef struct T_VERTEX{
    int index;
    COLOR color;
    double key;  //current best path - start at DBL_MAX.
    int parent; //-1 means no parent
    int pos; //position in min heap, -1 means not in heap
} VERTEX;
typedef VERTEX ELEMENT;
typedef struct T_NODE{
    int edge_index;
    int u;
    int v;
    double weight;
    T_NODE* next;
} NODE;
typedef struct TAG_HEAP{
    int capacity;
    int size;
    ELEMENT** H;
}HEAP;
typedef struct TAG_STACK{
    int capacity;
    int top;  //index of top element; -1 means empty
    int* arr;
} STACK;

#endif