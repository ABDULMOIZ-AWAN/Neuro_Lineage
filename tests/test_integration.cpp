// Component owner: Unais bin Fahim (testing and integration).
#include "check.h"
#include "graph.h"
#include "hash_table.h"
#include "loader.h"
#include "ranking.h"

static bool hasCitation(const EdgePair* edges, int count, int from, int to) {
    for (int i = 0; i < count; ++i)
        if (edges[i].fromId == from && edges[i].toId == to) return true;
    return false;
}

int main() {
    RecordList papers;
    HashTable index(101);
    EdgePair edges[82] = {};
    LoadStats stats{};
    ListNode* catalogue[38] = {};
    {
        std::cout << "Case: frozen production import\n";
        // The production loader accepts all 38 papers and 82 citations.
        CHECK(loadRecords("data/records.csv", papers, &index, stats) == 38);
        CHECK(loadEdges("data/edges.csv", papers, &index, edges, 82, stats) == 82);
        CHECK(stats.recordsLoaded == 38 && stats.recordsRejected == 0);
        CHECK(stats.edgesLoaded == 82 && stats.edgesRejected == 0);
        CHECK(papers.size() == 38 && index.size() == 38);
        if (papers.size() != 38 || stats.edgesLoaded != 82) return checkSummary();
    }
    {
        std::cout << "Case: all 38 hash-to-list identities\n";
        int seen = 0;
        for (ListNode* node = papers.first(); node; node = node->next) {
            // Each lookup must return the exact address visited in catalogue order.
            CHECK(index.find(node->rec.id) == node);
            if (seen < 38) catalogue[seen] = node;
            ++seen;
        }
        CHECK(seen == 38);
        if (seen != 38) return checkSummary();
    }
    {
        std::cout << "Case: citation totals and layer counts\n";
        int sum = 0, layers[5] = {};
        for (ListNode* node : catalogue) {
            sum += node->rec.inDegree;
            const int layer = node->rec.layer;
            if (layer >= 1 && layer <= 4) ++layers[layer];
        }
        // Every accepted citation contributes once and all four layers are represented.
        CHECK(sum == 82);
        CHECK(layers[1] == 8 && layers[2] == 10 && layers[3] == 10 && layers[4] == 10);
    }
    Graph graph(38);
    int order[38] = {}, depth[38] = {}, parent[38] = {};
    {
        std::cout << "Case: complete reference layers from paper 410\n";
        for (ListNode* node : catalogue) graph.setNode(node->rec.idx, node);
        for (const EdgePair& edge : edges) {
            ListNode* from = index.find(edge.fromId);
            ListNode* to = index.find(edge.toId);
            // Each accepted CSV pair becomes a real, directed graph edge.
            CHECK(from && to && graph.addEdge(from->rec.idx, to->rec.idx));
        }
        ListNode* start = index.find(410);
        CHECK(start != nullptr);
        if (!start) return checkSummary();
        const int visited = graph.bfs(start->rec.idx, false, order, depth, parent);
        const int ids[] = {410, 307, 309, 310, 207, 208, 102, 103};
        const int hops[] = {0, 1, 1, 1, 2, 2, 3, 3};
        int farthest = 0;
        // The start plus seven unique papers exhaust the supplied three-hop answer.
        CHECK(visited == 8);
        if (visited != 8) return checkSummary();
        for (int i = 0; i < 8; ++i) {
            int matches = 0;
            for (int j = 0; j < visited; ++j) {
                const ListNode* node = graph.nodeAt(order[j]);
                if (node && node->rec.id == ids[i] && depth[order[j]] == hops[i]) ++matches;
            }
            CHECK(matches == 1);
            if (depth[order[i]] > farthest) farthest = depth[order[i]];
        }
        CHECK(farthest == 3);
    }
    {
        std::cout << "Case: shortest reference path to paper 102\n";
        const int path[] = {410, 307, 208, 102};
        for (int i = 1; i < 4; ++i) {
            ListNode* child = index.find(path[i]);
            // Each reconstructed parent is the preceding paper on an accepted citation.
            const ListNode* predecessor = child ? graph.nodeAt(parent[child->rec.idx]) : nullptr;
            CHECK(predecessor && predecessor->rec.id == path[i - 1]);
            CHECK(hasCitation(edges, 82, path[i - 1], path[i]));
        }
    }
    {
        std::cout << "Case: production Top 5 and catalogue order\n";
        const int ids[] = {103, 102, 208, 206, 305};
        const int counts[] = {9, 8, 8, 6, 6};
        ListNode* ranked[38] = {}, *top[5] = {};
        buildRanking(papers, ranked);
        // The supplied five ranks match both paper ID and direct citation count.
        CHECK(topK(ranked, 38, 5, top) == 5);
        for (int i = 0; i < 5; ++i) {
            CHECK(top[i] && top[i]->rec.id == ids[i] && top[i]->rec.inDegree == counts[i]);
            CHECK(top[i] == index.find(ids[i]));
        }
        ListNode* node = papers.first();
        // Ranking has left all 38 catalogue pointers in insertion order.
        for (ListNode* original : catalogue) {
            CHECK(node == original);
            if (node) node = node->next;
        }
        CHECK(node == nullptr);
    }
    return checkSummary();
}
