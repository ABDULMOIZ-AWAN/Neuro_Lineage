#ifndef GRAPH_H
#define GRAPH_H
// Component owner: Abdullah Sethi.

#include "linked_list.h"
#include "int_queue.h"

// Component 3: graph with out and in adjacency lists.
struct AdjNode {
    int to;
    AdjNode* next;
};

class Graph {
    int n;
    struct Vertex {
        ListNode* paper;
        AdjNode* out;
        AdjNode* in;
    };
    Vertex* vertices;

public:
    explicit Graph(int n);  // n = 0 must be safe
    ~Graph();
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    void setNode(int idx, ListNode* node);  // bind once, before connecting the vertex
    const ListNode* nodeAt(int idx) const;
    bool addEdge(int fromIdx, int toIdx);   // false on duplicate edge, self-loop or bad index
    int size() const;
};

#endif
