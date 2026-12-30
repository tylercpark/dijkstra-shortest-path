//Tyler Park ASU
#include "data_structures.h"
#include "util.h"
#include "heap.h"
#include "stack.h"
#include "graph.h"
#include<cstring>
#include<cstdio>
#include<cstdlib>
#include<iostream>
int main(int argc, char *argv[]){
    if(argc != 4){
        std::cerr << "Usage: ./PJ5 <InputFile> <GraphType> <Flag>\n";
        return 1;
    }
    if(strcmp(argv[2],"DirectedGraph") && strcmp(argv[2],"UndirectedGraph")){
        std::cerr << "Usage: ./PJ5 <InputFile> <GraphType> <Flag>\nGraphType must be DirectedGraph or UndirectedGraph\n";
        return 1;
    }
    if(strcmp(argv[3],"0") && strcmp(argv[3],"1")){
        std::cerr << "Usage: ./PJ5 <InputFile> <GraphType> <Flag>\nFlag must be 0 or 1\n";
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if(!file){
        std::cerr << "File could not be opened\n";
        return 1;
    }
    bool directed = (strcmp(argv[2],"DirectedGraph") == 0);
    int flag = std::atoi(argv[3]);
    int m, n;
    if(fscanf(file, "%d %d",&n,&m) != 2){
        std::cerr << "Couldn't read n and m\n";
        return 1;
    } 
    VERTEX **V = (VERTEX**) calloc(n+1, sizeof(VERTEX*));
    for(int i = 1; i <= n; i++){
        V[i] = (VERTEX *) calloc(1,sizeof(VERTEX));
        V[i]->index = i;
    }
    NODE **ADJ = (NODE**) calloc(n+1, sizeof(NODE*));
    for(int i = 0; i < m; i++){
        int index,u,v;
        double w;
        if(fscanf(file,"%d %d %d %lf", &index, &u, &v, &w) != 4){
            std::cerr << "Couldn't read line " << i+2 << " in file\n";
            return 1;
        }
        if(u > n || u < 1 || v > n || v < 1){
            std::cerr << "Invalid u or v value\n";
            return 1;
        }
        NODE *current = (NODE *) calloc(1, sizeof(NODE));
        current->edge_index = index;
        current->u = u;
        current->v = v;
        current->weight = w;
        nodeToADJ(ADJ, current, flag);
        if(!directed){
            NODE *second = (NODE *) calloc(1, sizeof(NODE));
            second->edge_index = index;
            second->u = v;
            second->v = u;
            second->weight = w;
            nodeToADJ(ADJ, second, flag);
        }
    }
    fclose(file);

    HEAP *pHeap = initializeHeap(n);
    STACK *pStack = initializeStack(n);
    if(pHeap == nullptr || pStack == nullptr){
        fprintf(stderr, "Heap or stack could not be made.\n");
    }


    char buffer[256];
    int recentSource = -1;
    int recentDest = -1; //no printing before calculating path
    while(fgets(buffer, sizeof(buffer), stdin)){
        char command[256];
        int source;
        int dest;
        char garbage[256]; //to check if there's extra non needed numbers given
        int arg = sscanf(buffer, "%s %d %d %s", command, &source, &dest, garbage);
        if(arg <= 0) continue;
        if(!strcmp(command, "Stop")){
            break;
        }else if(!strcmp(command, "PrintADJ")){
            if(arg != 1){
                fprintf(stderr, "Invalid instruction.\n");
            }else{
                printADJ(ADJ, n);
            }
        }else if(!strcmp(command, "SinglePair")){
            if(arg != 3 || !valid(source,n) || !valid(dest,n)){
                fprintf(stderr, "Invalid instruction.\n");
            }else{
                recentSource = source;
                recentDest = dest;
                computePath(V, ADJ, n, pHeap, recentSource, recentDest);
            }
        }else if(!strcmp(command, "SingleSource")){
            if(arg != 2 || !valid(source,n)){
                fprintf(stderr, "Invalid instruction.\n");
            }else{
                recentSource = source;
                recentDest = -1;
                computePath(V, ADJ, n, pHeap, recentSource, recentDest);
            }
        }else if(!strcmp(command, "PrintLength")){
            if(invalidPrint(n, arg, source, dest, recentSource, recentDest)){
                fprintf(stderr, "Invalid instruction.\n");
            }else{
                printLength(V, source, dest);
            }
        }else if(!strcmp(command, "PrintPath")){
            if(invalidPrint(n, arg, source, dest, recentSource, recentDest)){
                fprintf(stderr, "Invalid instruction.\n");
            }else{
                printPath(V, pStack, source, dest);
            }
        }else{
            fprintf(stderr, "Invalid instruction.\n");
        }
    }
    freeHeap(pHeap);
    freeStack(pStack);
    for(int i = 1; i <= n; i++){
        free(V[i]);
    }
    free(V);
    for(int i = 1; i <= n; i++){
        NODE *current = ADJ[i];
        while(current != nullptr){
            NODE *tmp = current->next;
            free(current);
            current = tmp;
        }
    }
    free(ADJ);
    return 0;
    
}