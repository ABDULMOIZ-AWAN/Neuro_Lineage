// Component owner: Unais bin Fahim (independent verification).
#include "fixture.h"
#include "id_order.h"

namespace {
struct Network {
    RecordList list;
    Graph graph;
    Network(IDs labels, std::vector<std::pair<int,int>> edges) : graph(static_cast<int>(labels.size())) {
        for (int id : labels) {
            int i = list.size();
            graph.setNode(i,list.insertTail(record(id,i)));
        }
        for (auto [u,v] : edges)
            if (!graph.addEdge(u,v)) throw std::runtime_error("graph fixture setup failed");
    }
};
}
int main() {
    cases::run("Outgoing BFS on a chain", [] {
        Network f({90,701,12},{{0,1},{1,2}});
        Walk w(f.graph,0);
        EXPECT(w.visited(), IDs({90,701,12}));
        EXPECT(w.depth, IDs({0,1,2}));
        EXPECT(w.parent, IDs({-1,0,1}));
        EXPECT(w.path(2), IDs({90,701,12}));
    });
    cases::run("Incoming BFS", [] {
        Network f({90,701,12,40},{{0,1},{1,2},{3,2}});
        Walk w(f.graph,2,true);
        EXPECT(w.visited(), IDs({12,40,701,90}));
        EXPECT(w.depth, IDs({2,1,0,1}));
    });
    cases::run("Diamond and direct shortcut", [] {
        std::vector<std::pair<int,int>> edges{{0,1},{0,2},{1,3},{2,3},{3,4},{0,4}};
        for (int pass = 0; pass < 2; ++pass) {
            Network f({90,70,20,88,99},edges);
            Walk w(f.graph,0);
            EXPECT(w.path(3), IDs({90,20,88}));
            EXPECT(w.depth[3], 2);
            EXPECT(w.path(4), IDs({90,99}));
            EXPECT(w.depth[4], 1);
            std::reverse(edges.begin(),edges.end());
        }
    });
    cases::run("DFS and cycle safety", [] {
        Network f({90,70,20},{{0,1},{0,2},{2,1},{1,0}});
        IDs order(3);
        EXPECT(f.graph.dfs(0,false,order.data()), 3);
        EXPECT(order, IDs({0,2,1}));
        auto bfs = Walk(f.graph,0).order;
        orderIds(order.data(), static_cast<int>(order.size()));
        orderIds(bfs.data(), static_cast<int>(bfs.size()));
        EXPECT(order, IDs({0,1,2}));
        EXPECT(bfs, order);
    });
    cases::run("Empty isolated and invalid start", [] {
        Graph empty(0);
        int out = -1, depth = -1;
        EXPECT(empty.bfs(0,false,&out,&depth), 0);
        EXPECT(empty.dfs(0,false,&out), 0);
        Network f({90,70,20},{{0,1}});
        EXPECT(Walk(f.graph,0).visited(), IDs({90,70}));
        EXPECT(Walk(f.graph,2).visited(), IDs({20}));
        EXPECT(Walk(f.graph,-1).visited(), IDs{});
        EXPECT(Walk(f.graph,2).depth, IDs({-1,-1,0}));
    });
    cases::run("Queue wraparound", [] {
        IntQueue q(3);
        int out = -1;
        EXPECT(q.pop(out), false);
        for (int value : {10,20,30}) EXPECT(q.push(value), true);
        EXPECT(q.push(40), false);
        EXPECT(q.pop(out), true);
        EXPECT(out, 10);
        EXPECT(q.push(40), true);
        for (int expected : {20,30,40}) {
            EXPECT(q.pop(out), true);
            EXPECT(out, expected);
        }
        EXPECT(q.empty(), true);
        EXPECT(q.pop(out), false);
    });
    return cases::finish();
}
