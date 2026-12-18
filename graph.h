#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

typedef struct Node Node;

typedef struct Edge {
    Node* destination;
    int weight;
    struct Edge* next;
} Edge;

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

bool insert_node(Graph* g);

bool insert_edge(Graph* g, int src, int dest, int weight);

bool delete_node(Graph* g, int id);

/* hjälpfunktion för delete_edge. Denna funktion tar bara bort en specifik båge.
 * Inte den kompletta sammanslutningen mellan två noder.
 */
bool delete_edge_one_way(Graph* g, int src, int dest);

bool delete_edge(Graph* g, int src, int dest);

#endif