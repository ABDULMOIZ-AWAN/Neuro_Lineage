// Test responsibility: Unais bin Fahim (integration), with component owners listed in docs/test_plan.md.
#include "fixture.h"
#include "id_order.h"

namespace {
void checkPath(const Catalogue& f, const Walk& walk, int destination, const IDs& expected) {
    const int end = f.paper(destination)->rec.idx;
    const auto actual = walk.path(end);
    EXPECT(actual, expected);
    EXPECT(walk.depth.at(end), static_cast<int>(expected.size())-1);
    for (std::size_t i = 1; i < expected.size(); ++i) {
        const bool accepted = std::any_of(f.edges.begin(),f.edges.end(),[&](const EdgePair& e) {
            return e.fromId == actual[i-1] && e.toId == actual[i];
        });
        EXPECT(accepted, true);
    }
}
}
int main() {
    cases::run("Production import", [] {
        Catalogue f;
        EXPECT(f.stats.recordsLoaded, 38);
        EXPECT(f.stats.edgesLoaded, 82);
        EXPECT(f.stats.recordsRejected, 0);
        EXPECT(f.stats.edgesRejected, 0);
        IDs layers(4);
        for (auto* p : nodes(f.list)) ++layers.at(p->rec.layer-1);
        EXPECT(layers, IDs({8,10,10,10}));
    });
    cases::run("Shared identity", [] {
        Catalogue f;
        EXPECT(f.index.size(), 38);
        const auto rows = nodes(f.list);
        EXPECT(rows.size(), std::size_t(38));
        for (auto* p : rows) EXPECT(f.index.find(p->rec.id), p);
    });
    cases::run("Citation counts", [] {
        Catalogue f;
        int sum = 0;
        for (auto* p : nodes(f.list)) sum += p->rec.inDegree;
        EXPECT(sum, 82);
        IDs counts;
        for (int id : {103,102,208,206,305}) counts.push_back(f.paper(id)->rec.inDegree);
        EXPECT(counts, IDs({9,8,8,6,6}));
    });
    cases::run("Real BFS", [] {
        Catalogue f;
        Walk w(f.graph,f.paper(410)->rec.idx);
        std::vector<IDs> hops(4);
        for (int i : w.order) hops.at(w.depth.at(i)).push_back(w.id(i));
        // Membership per distance is independent of the order in which a layer is displayed.
        for (auto& layer : hops) orderIds(layer.data(), static_cast<int>(layer.size()));
        EXPECT(hops[0], IDs({410}));
        EXPECT(hops[1], IDs({307,309,310}));
        EXPECT(hops[2], IDs({207,208}));
        EXPECT(hops[3], IDs({102,103}));
        checkPath(f,w,102,{410,307,208,102});
    });
    cases::run("Real Top 5", [] {
        Catalogue f;
        const auto original = nodes(f.list);
        auto ranking = f.ranked();
        std::vector<ListNode*> top(5);
        EXPECT(topK(ranking.data(),f.list.size(),5,top.data()), 5);
        EXPECT(ids(top), IDs({103,102,208,206,305}));
        IDs counts;
        for (auto* p : top) {
            EXPECT(p, f.paper(p->rec.id));
            counts.push_back(p->rec.inDegree);
        }
        EXPECT(counts, IDs({9,8,8,6,6}));
        EXPECT(nodes(f.list), original);
    });
    cases::run("Cross-feature query", [] {
        Catalogue f("data/fixtures/console8");
        Walk a(f.graph,f.paper(41)->rec.idx), b(f.graph,f.paper(43)->rec.idx);
        IDs shared;
        for (int i : a.order)
            if (a.depth[i] > 0 && b.depth[i] > 0) shared.push_back(a.id(i));
        orderIds(shared.data(), static_cast<int>(shared.size()));
        EXPECT(shared, IDs({11,21}));
        checkPath(f,a,21,{41,21});
        checkPath(f,b,21,{43,32,21});
        checkPath(f,a,11,{41,21,11});
        checkPath(f,b,11,{43,32,21,11});
        for (int id : {41,43,21,11}) EXPECT(f.graph.nodeAt(f.paper(id)->rec.idx), f.list.findById(id));
    });
    return cases::finish();
}
