// Component owner: Owais bin Fahim (independent verification).
// Independent verification. Indices are intentionally different from paper IDs.
#include "check.h"
#include "graph.h"

namespace {
void checkQueue() {
    IntQueue empty(0), queue(2);
    int v = -1;
    CHECK(!empty.push(1) && !empty.pop(v) && v == -1);
    CHECK(queue.push(1) && queue.push(2) && !queue.push(3));
    CHECK(queue.pop(v) && v == 1 && queue.push(3));
    CHECK(queue.size() == 2 && queue.pop(v) && v == 2);
    CHECK(queue.pop(v) && v == 3 && queue.empty());
}

struct Edge { int a,b; };
void checkGraph(bool reverseOrder) {
    RecordList list;
    Graph g(8);
    const int ids[]{75,50,20,90,10,65,40,60};
    for (int i=0; i<8; ++i) g.setNode(i,list.insertTail({ids[i],"paper",2000,1,0,i}));
    // Diamond 0->{1,2}->3, shortcut 0->4, cycle 4->0, separate pair, isolated 7.
    const Edge edges[]{{0,1},{0,2},{1,3},{2,3},{3,4},{0,4},{4,0},{5,6}};
    for (int j=0; j<8; ++j) {
        Edge e = edges[reverseOrder ? 7-j : j];
        CHECK(g.addEdge(e.a,e.b));
    }
    CHECK(!g.addEdge(0,1) && !g.addEdge(0,0) && !g.addEdge(-1,3) && !g.addEdge(0,8));
    int order[8]{}, depth[8]{}, parent[8]{};
    CHECK(g.bfs(-1,false,order,depth) == 0 && g.dfs(8,false,order) == 0);
    CHECK(g.bfs(0,false,order,depth,parent) == 5);
    const int bfs[]{0,4,2,1,3}, dfs[]{0,4,2,3,1};
    bool orderOK = true, pathOK = true;
    for (int i=0; i<5; ++i) {
        orderOK = orderOK && order[i] == bfs[i];
        int v = bfs[i], hops = 0;
        while (v != 0 && hops < 8) {
            bool present = false;
            for (Edge e : edges) if (e.b == v && e.a == parent[v]) present = true;
            if (!present) break;
            v = parent[v];
            ++hops;
        }
        pathOK = pathOK && v == 0 && hops == depth[bfs[i]];
    }
    CHECK(orderOK && pathOK && parent[3] == 2 && depth[4] == 1 && parent[0] == -1);
    CHECK(depth[7] == -1 && parent[7] == -1 && depth[5] == -1);
    CHECK(g.dfs(0,false,order) == 5);
    bool dfsOK = true;
    for (int i=0; i<5; ++i) dfsOK = dfsOK && order[i] == dfs[i];
    CHECK(dfsOK);
    CHECK(g.bfs(3,true,order,depth,parent) == 5 && depth[0] == 2 && parent[0] == 2);
    CHECK(g.dfs(3,true,order) == 5);
    CHECK(g.bfs(7,false,order,depth) == 1 && order[0] == 7 && depth[7] == 0);
    CHECK(g.bfs(5,false,order,depth) == 2 && order[1] == 6);
    CHECK(g.bfs(6,true,order,depth) == 2 && order[1] == 5);
    CHECK(g.nodeAt(0)->rec.inDegree == 0); // loader alone owns citation counts
}
}

int main() {
    Graph empty(0);
    CHECK(empty.bfs(0,false,nullptr,nullptr) == 0 && empty.dfs(0,true,nullptr) == 0);
    checkQueue();
    checkGraph(false);
    checkGraph(true);
    return checkSummary();
}
