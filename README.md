# Dijkstra shortest path

A C++ program that uses Dijkstra's algorithm with a min-heap to find the shortest path between two nodes, or from one node to all others.

Weights must be non-negative. Once a node leaves the heap, its distance is final, so a negative edge found later could make the answer wrong.

## Build and run

```
make
./PJ5 <InputFile> <GraphType> <Flag>
```

- `GraphType`: `DirectedGraph` or `UndirectedGraph`
- `Flag`: `0` inserts new edges at the front of each adjacency list, `1` at the back

### Example

```
./PJ5 network01.txt DirectedGraph 1
SinglePair 1 3
PrintLength 1 3
The length of the shortest path from 1 to 3 is:     9.00
PrintPath 1 3
The shortest path from 1 to 3 is:
[1:    0.00]-->[4:    5.00]-->[2:    8.00]-->[3:    9.00].
Stop
```

## Input file

The first line has the number of vertices `n` and edges `m`. Each of the next `m` lines is one edge between `u` and `v` with weight `w`:

```
n m
edgeIndex u v w
```

## Commands

| Command | What it does |
|---|---|
| `PrintADJ` | Prints the adjacency lists |
| `SinglePair <source> <destination>` | Computes the shortest path between two nodes |
| `SingleSource <source>` | Computes the shortest path to every other node |
| `PrintLength <s> <t>` | Prints the path length, if `s` was the last source used |
| `PrintPath <s> <t>` | Prints the path, if `s` was the last source used |
| `Stop` | Ends the program |

## How it works

The heap starts with only the source vertex. Each vertex is added to the heap once, when it is first reached, and removed at most once. Both cost O(log V). Each edge can lower a neighbor's distance, which costs O(log V) and happens at most E times.

The total is O((V + E) log V). For a connected graph this simplifies to O(E log V), because there are at least V - 1 edges.

The min-heap stores the pointers to vertices, and each vertex keeps its current heap position. When a shorter path is found, decrease-key does not need to search through the whole heap for the element. This keeps the decrease key operation bounded by O(logV).

## Memory leak I fixed

Freeing the head of a linked list first lost the pointer to the rest of the list. I fixed it by moving to the next node before freeing the previous one.

## About

This began as a class assignment for Data Structures and Algorithms at Arizona State. I wrote all the `.cpp` and `.h` files.
