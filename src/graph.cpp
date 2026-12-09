// Component owner: Abdullah Sethi.
#include "graph.h"

namespace {
void clearChain(AdjNode* edge) {
    while (edge) {
        AdjNode* next = edge->next;
        delete edge;
        edge = next;
    }
}
}

Graph::Graph(int size) : n(size > 0 ? size : 0), vertices(n ? new Vertex[n]{} : nullptr) {}
Graph::~Graph() {
    for (int i = 0; i < n; ++i) {
        clearChain(vertices[i].out);
        clearChain(vertices[i].in);
    }
    delete[] vertices;
}
int Graph::size() const { return n; }
const ListNode* Graph::nodeAt(int i) const {
    return i >= 0 && i < n ? vertices[i].paper : nullptr;
}
void Graph::setNode(int i, ListNode* node) {
    if (i >= 0 && i < n && node && node->rec.idx == i && !vertices[i].paper)
        vertices[i].paper = node;
}
bool Graph::addEdge(int from, int to) {
    if (!nodeAt(from) || !nodeAt(to) || from == to) return false;
    // Both lists stay in ascending paper-ID order, independent of CSV order.
    auto slot = [&](AdjNode** link, int destination) {
        const int id = nodeAt(destination)->rec.id;
        while (*link && nodeAt((*link)->to)->rec.id < id) link = &(*link)->next;
        return link;
    };
    AdjNode** out = slot(&vertices[from].out, to);
    if (*out && (*out)->to == to) return false;
    AdjNode** in = slot(&vertices[to].in, from);
    AdjNode* forward = new AdjNode{to, *out};
    try {
        *in = new AdjNode{from, *in};
    } catch (...) {
        delete forward;
        throw;
    }
    *out = forward;
    return true;
}
int Graph::bfs(int start, bool useIn, int* order, int* depth, int* parent) const {
    if (!nodeAt(start) || !order || !depth) return 0;
    for (int i = 0; i < n; ++i) {
        depth[i] = -1;
        if (parent) parent[i] = -1;
    }
    IntQueue queue(n);
    depth[start] = 0;
    queue.push(start);
    int count = 0, u;
    while (queue.pop(u)) {
        order[count++] = u;
        for (auto* edge = useIn ? vertices[u].in : vertices[u].out; edge; edge = edge->next) {
            const int v = edge->to;
            if (depth[v] >= 0) continue;
            depth[v] = depth[u] + 1;
            if (parent) parent[v] = u;
            queue.push(v);
        }
    }
    return count;
}
void Graph::dfsVisit(int u, bool useIn, bool* visited, int* order, int& count) const {
    visited[u] = true;
    order[count++] = u;
    for (auto* e = useIn ? vertices[u].in : vertices[u].out; e; e = e->next)
        if (!visited[e->to]) dfsVisit(e->to, useIn, visited, order, count);
}
int Graph::dfs(int start, bool useIn, int* order) const {
    if (!nodeAt(start) || !order) return 0;
    bool* visited = new bool[n]{};
    int count = 0;
    dfsVisit(start, useIn, visited, order, count);
    delete[] visited;
    return count;
}
