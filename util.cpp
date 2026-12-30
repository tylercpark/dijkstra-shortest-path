//Tyler Park ASU
#include "util.h"
void nodeToADJ(NODE **ADJ, NODE *current, int flag){
    if(flag == 0){
        current->next = ADJ[current->u];
        ADJ[current->u] = current;
    }else{
        if(ADJ[current->u] == nullptr){
            ADJ[current->u] = current;
        }else{
            NODE *walk = ADJ[current->u];
            while(walk->next != nullptr){
                walk = walk->next;
            }
            walk->next = current;
        }
    }
}
void printADJ(NODE **ADJ, int n){
    for(int i = 1; i <= n; i++){
        printf("ADJ[%d]:", i);
        NODE *current = ADJ[i];
        while(current != nullptr){
            printf("-->[%d %d: %4.2lf]", current->u, current->v, current->weight);
            current = current->next;
        }
        printf("\n");
    }
}
bool valid(int check, int n){
    return (1 <= check && check <= n);
}
bool invalidPrint(int n, int arg, int source, int dest, int recentSource, int recentDest){
    return (arg != 3 || !valid(source,n) || !valid(dest,n) || source != recentSource || (dest != recentDest && recentDest != -1));
}