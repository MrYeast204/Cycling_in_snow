#include <stdlib.h>
#include "graph.h"


Graph create_graph(void) {
    Graph g;
    g.node_count = 0;
    g.nodes = NULL;
    return g;
}

bool is_empty(Graph g) {
    return g.node_count == 0;
}

bool insert_node(Graph* g) {

    Node** temp = realloc(g->nodes, (g->node_count+1) * sizeof(Node**));

    if (temp == NULL) {
        return false;
    } 

    g->nodes = temp;

    Node* new_node = malloc(sizeof(Node*));

    if (new_node == NULL) {
        return false;
    }

    new_node->id = g->node_count + 1;
    new_node->edges = NULL;

    g->nodes[g->node_count] = new_node;
    g->node_count++;

    return true;
}

bool insert_edge(Graph* g, int src, int dest, int weight) {
    if (src < 0 || dest < 0 || src > g->node_count || dest > g->node_count) {
        return false;
    }

    Node* source = g->nodes[src];
    Node* destination = g->nodes[dest];

    Edge* edge1 = malloc(sizeof(Edge));

    if (edge1 == NULL) {
        return false;
    }

    edge1->destination = destination;
    edge1->weight = weight;
    edge1->next = source->edges;

    Edge* edge2 = malloc(sizeof(Edge));

    if (edge2 == NULL) {
        return false;
    }

    edge2->destination = source;
    edge2->weight = weight;
    edge2->next = destination->edges;

    return true;
}

bool delete_node(Graph* g, int id) {

}

bool delete_edge(Graph* g, int src, int dest) {
    Edge* current = g->nodes[src]->edges;
    Edge* previous = NULL;
    
    while (current != NULL)
    {
        if (current->destination == dest) {
            if (previous == NULL) {
                g->nodes[src]->edges = current->next;
            } else {
                previous->next = current->next;
            }

            free(current);
            return true;
        }

        previous = current;
        current = current->next;
    }
    
    return false;
}


