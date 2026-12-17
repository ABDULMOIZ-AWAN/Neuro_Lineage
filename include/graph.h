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

    void dfsVisit(int u, bool useIn, bool* visited, int* order, int& count) const;

public:
    explicit Graph(int n);  // n = 0 must be safe
    ~Graph();
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    void setNode(int idx, ListNode* node);  // bind once, before connecting the vertex
    const ListNode* nodeAt(int idx) const;
    bool addEdge(int fromIdx, int toIdx);   // false on duplicate edge, self-loop or bad index
    // Buffers span size() elements. depth/parent are indexed by vertex, -1 if absent.
    int bfs(int start, bool useIn, int* order, int* depth, int* parent = nullptr) const;
    int dfs(int start, bool useIn, int* order) const;              // returns #visited
    int size() const;
};

#endif
