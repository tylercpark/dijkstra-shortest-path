//Tyler Park ASU
#include "graph.h"
void computePath(ELEMENT **V, NODE **ADJ, int n, HEAP *pHeap, int source, int dest){
    //if dest = -1, single source
    for(int i = 1; i <= n; i++){
        VERTEX *vertex = V[i];
        vertex->key = DBL_MAX;
        vertex->parent = -1;
        vertex->color = WHITE;
        vertex->pos = -1;
    }
    pHeap->size = 0;
    //start at source vertex
    ELEMENT *current = V[source];
    current->key = 0;
    current->color = GRAY;
    insert(pHeap, current);
    while(pHeap->size > 0){
        current = extractMin(pHeap);
        current->color = BLACK;
        if(current->index == dest) break;
        NODE* node = ADJ[current->index];
        while(node != nullptr){
            double candidate = current->key + node->weight;
            VERTEX *possibleV = V[node->v];
            if(possibleV->color == WHITE){
                possibleV->key = candidate;
                possibleV->parent = current->index;
                possibleV->color = GRAY;
                insert(pHeap, possibleV);
            }else if(possibleV->color == GRAY){       
                if(candidate < possibleV->key){
                    possibleV->parent = current->index;
                    decreaseKey(pHeap, possibleV, candidate);             
                }
            }else{
                //black node is done, skip
            }
            node = node->next;
        }
    }      
}
void printLength(ELEMENT **V, int s, int t){
    if(V[t]->key == DBL_MAX){
        printf("There is no path from %d to %d.\n", s, t);
    }else{
        printf("The length of the shortest path from %d to %d is: %8.2lf\n", s, t, V[t]->key);
    }
}
void printPath(ELEMENT **V, STACK *pStack, int s, int t){
    if(V[t]->key == DBL_MAX){
        printf("There is no path from %d to %d.\n", s, t);
    }else{
        printf("The shortest path from %d to %d is:\n",s,t);
        VERTEX *currentV = V[t];
        while(currentV->index != s){
            push(pStack, currentV->index);
            currentV = V[currentV->parent];
        }
        printf("[%d:%8.2lf]",currentV->index, currentV->key);
        while(!isEmpty(pStack)){
            currentV = V[pop(pStack)];
            printf("-->[%d:%8.2lf]",currentV->index, currentV->key);
        }
        printf(".\n");
    }
}