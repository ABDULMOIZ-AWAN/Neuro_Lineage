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
    return checkSummary();
}
