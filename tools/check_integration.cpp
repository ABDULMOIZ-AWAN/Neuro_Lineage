// Component owner: Unais bin Fahim (independent verification).
// Independent verification; the team supplies its own assessed integration test and hand tally.
#include "check.h"
#include "cases/id_order.h"
#include "graph.h"
#include "hash_table.h"
#include "loader.h"
#include "ranking.h"
#include <algorithm>

int main() {
    RecordList list;
    HashTable hash(101);
    LoadStats stats{};
    constexpr int n = 38;
    EdgePair edges[82]{};
    CHECK(loadRecords("data/records.csv", list, &hash, stats) == n);
    CHECK(loadEdges("data/edges.csv", list, &hash, edges, 82, stats, LaterYear::reject) == 82);
    CHECK(stats.recordsRejected == 0 && stats.edgesRejected == 0 && hash.size() == n);
    if (check_detail::failed) return checkSummary();
    Graph graph(n);
    for (auto* p = list.first(); p; p = p->next) {
        CHECK(hash.find(p->rec.id) == p);
        graph.setNode(p->rec.idx, p);
    }
    for (const auto& e : edges) {
        auto* from = hash.find(e.fromId);
        auto* to = hash.find(e.toId);
        if (!from || !to || !graph.addEdge(from->rec.idx, to->rec.idx)) {
            CHECK(false);
            return checkSummary();
        }
    }
    const auto* root = hash.find(410);
    CHECK(root != nullptr);
    if (!root) return checkSummary();
    int order[n]{}, depth[n]{}, ids[n]{};
    int count = graph.bfs(root->rec.idx, false, order, depth);
    CHECK(count == 8 && order[0] == root->rec.idx);
    if (count != 8) return checkSummary();
    for (int i = 1; i < count; ++i) ids[i-1] = graph.nodeAt(order[i])->rec.id;
    orderIds(ids, count - 1);
    const int reachable[]{102, 103, 207, 208, 307, 309, 310};
    CHECK(std::equal(ids, ids + count-1, reachable));
    ListNode* ranking[n]{};
    buildRanking(list, ranking);
    ListNode* top[5]{};
    CHECK(topK(ranking, n, 5, top) == 5);
    const int expected[]{103, 102, 208, 206, 305}, citations[]{9, 8, 8, 6, 6};
    for (int i = 0; i < 5; ++i)
        CHECK(top[i] && top[i] == hash.find(expected[i]) && top[i]->rec.inDegree == citations[i]);
    return checkSummary();
}
