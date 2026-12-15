#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

typedef struct Node Node;

typedef struct Edge {
    Node* destination;
    int weight;
    struct Edge* next;
}

typedef struct Node {
    int id;
    Edge* edges;
} Node;

typedef struct Graph {
    int node_count;
    Node** nodes;
} Graph;

Graph create_graph(void);

bool is_empty(Graph g);

void insert_node(Graph g, Node v);

#endif