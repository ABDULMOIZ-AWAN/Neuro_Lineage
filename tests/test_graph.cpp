// Component owner: Abdullah Sethi.
#include "check.h"
#include "graph.h"

static void bindPapers(Graph& graph, RecordList& list) {
    const int years[] = {1990, 1995, 1992, 2000, 2005, 2010};
    for (int i = 0; i < graph.size(); ++i)
        graph.setNode(i, list.insertTail({i + 1, "Toy paper", years[i], 1, 0, i}));
}

static void checkOrder(const int* order, const int* expectedIds, int length) {
    // In this fixture, internal index zero belongs to paper 1.
    for (int i = 0; i < length; ++i)
        CHECK(order[i] == expectedIds[i] - 1);
}

int main() {
    RecordList list;
    Graph toy(6);
    bindPapers(toy, list);
    const int edges[][2] = {{4,2}, {4,3}, {5,4}, {5,3}, {6,5}, {3,1}, {2,1}};
    int order[12] = {}, depth[6] = {}, parent[6] = {};
    {
        std::cout << "Case: outgoing BFS from paper 6\n";
        // All seven hand-listed citations connect distinct vertices.
        for (const auto& edge : edges)
            CHECK(toy.addEdge(edge[0] - 1, edge[1] - 1));
        const int count = toy.bfs(5, false, order, depth, parent);
        const int expectedIds[] = {6, 5, 3, 4, 1, 2};
        const int depthsById[] = {3, 3, 2, 2, 1, 0};
        // Every paper appears once, at its minimum reference distance.
        CHECK(count == 6);
        if (count != 6) return checkSummary();
        checkOrder(order, expectedIds, 6);
        for (int i = 0; i < 6; ++i) CHECK(depth[i] == depthsById[i]);
        CHECK(parent[0] == 2 && parent[2] == 4 && parent[4] == 5 && parent[5] == -1);
    }
    {
        std::cout << "Case: incoming BFS from paper 1\n";
        const int expectedIds[] = {1, 2, 3, 4, 5, 6};
        // Reversing the citations enumerates direct citers before indirect ones.
        CHECK(toy.bfs(0, true, order, depth) == 6);
        checkOrder(order, expectedIds, 6);
        CHECK(depth[1] == 1 && depth[2] == 1 && depth[5] == 3);
    }
    {
        std::cout << "Case: depth-first references from paper 6\n";
        const int expectedIds[] = {6, 5, 3, 1, 4, 2};
        // DFS finishes paper 3's branch before exploring paper 4.
        CHECK(toy.dfs(5, false, order) == 6);
        checkOrder(order, expectedIds, 6);
    }
    {
        std::cout << "Case: three-paper directed cycle\n";
        RecordList papers;
        Graph cycle(3);
        bindPapers(cycle, papers);
        const int expectedIds[] = {1, 2, 3};
        // The closing edge is valid and neither traversal revisits the start.
        CHECK(cycle.addEdge(0, 1) && cycle.addEdge(1, 2) && cycle.addEdge(2, 0));
        CHECK(cycle.bfs(0, false, order, depth) == 3);
        checkOrder(order, expectedIds, 3);
        CHECK(cycle.dfs(0, false, order) == 3);
        checkOrder(order, expectedIds, 3);
    }
    {
        std::cout << "Case: isolated paper and invalid starts\n";
        RecordList papers;
        Graph isolated(1), empty(0);
        bindPapers(isolated, papers);
        // A valid isolated start visits itself and invalid starts visit nothing.
        CHECK(isolated.bfs(0, false, order, depth) == 1 && order[0] == 0 && depth[0] == 0);
        CHECK(isolated.dfs(0, true, order) == 1 && order[0] == 0);
        CHECK(empty.bfs(0, false, order, depth) == 0 && empty.dfs(0, false, order) == 0);
        CHECK(toy.bfs(6, false, order, depth) == 0 && toy.dfs(-1, true, order) == 0);
    }
    {
        std::cout << "Case: duplicate and self citations\n";
        // Paper 4 already cites paper 2 and cannot cite itself.
        CHECK(!toy.addEdge(3, 1));
        CHECK(!toy.addEdge(3, 3));
    }
    {
        std::cout << "Case: bounded FIFO wraparound\n";
        IntQueue queue(2);
        int out = 0;
        // A freed slot can be reused while the older entry stays first.
        CHECK(!queue.pop(out));
        CHECK(queue.push(10) && queue.push(20));
        CHECK(!queue.push(30));
        CHECK(queue.pop(out) && out == 10);
        CHECK(queue.push(30));
        CHECK(queue.pop(out) && out == 20);
        CHECK(queue.pop(out) && out == 30);
        CHECK(!queue.pop(out));
    }
    // Graph traversal suite before console query checks.
    return checkSummary();
}
