// Component owner: Owais bin Fahim (testing and integration).
#include "check.h"
#include "graph.h"
#include "hash_table.h"
#include "loader.h"
#include "ranking.h"

int main() {
    {
        std::cout << "Case: required - empty dataset\n";
        RecordList empty;
        HashTable index(3);
        Graph graph(0);
        ListNode* output[1] = {};
        int order[1] = {}, depth[1] = {};
        buildRanking(empty, output);
        // Empty storage, lookup, graph and ranking all produce empty results.
        CHECK(empty.first() == nullptr && empty.size() == 0);
        CHECK(index.size() == 0 && index.find(1) == nullptr);
        CHECK(graph.bfs(0, false, order, depth) == 0);
        CHECK(topK(output, 0, 1, output) == 0 && output[0] == nullptr);
    }
    {
        std::cout << "Case: required - single record\n";
        RecordList list;
        HashTable index(2);
        Graph graph(1);
        ListNode* only = list.insertTail({91, "Only paper", 2000, 1, 0, 0});
        graph.setNode(0, only);
        ListNode* ranked[1] = {}, *top[1] = {};
        int order[1] = {-1}, depth[1] = {-1};
        buildRanking(list, ranked);
        // Each component returns the one original paper, which has no citations.
        CHECK(list.size() == 1 && list.first() == only && only->next == nullptr);
        CHECK(index.insert(91, only) && index.find(91) == only);
        CHECK(topK(ranked, 1, 1, top) == 1 && top[0] == only && only->rec.inDegree == 0);
        CHECK(graph.bfs(0, false, order, depth) == 1);
        CHECK(graph.nodeAt(order[0]) == only && depth[0] == 0);
    }
    {
        std::cout << "Case: required - duplicate ID insert\n";
        RecordList list;
        HashTable index(3);
        LoadStats stats{};
        // CSV rejection preserves the first version of paper 2 in both structures.
        CHECK(loadRecords("data/fixtures/bad_dup.csv", list, &index, stats) == 3);
        CHECK(stats.recordsRejected == 1 && index.size() == 3 && list.size() == 3);
        ListNode* first = index.find(2);
        CHECK(first && first == list.findById(2) && first->rec.title == "Toy Paper 2");
        RecordList other;
        ListNode* duplicate = other.insertTail({2, "New version", 2020, 2, 0, 0});
        // Direct insertion also rejects a second pointer for the same ID.
        CHECK(!index.insert(2, duplicate));
        CHECK(index.size() == 3 && index.find(2) == first);
    }
    {
        std::cout << "Case: required - missing ID lookup\n";
        RecordList list;
        HashTable index(3);
        ListNode* existing = list.insertTail({4, "Existing", 1999, 1, 0, 0});
        // A miss leaves both structures usable for the next lookup.
        CHECK(index.insert(4, existing));
        CHECK(list.findById(7) == nullptr);
        CHECK(index.find(7) == nullptr);
        CHECK(list.findById(4) == existing && index.find(4) == existing);
    }
    {
        std::cout << "Case: required - forced hash collision\n";
        RecordList list;
        HashTable index(2);
        ListNode* three = list.insertTail({3, "Three", 2000, 1, 0, 0});
        ListNode* five = list.insertTail({5, "Five", 2001, 1, 0, 1});
        // Two odd IDs share bucket one, and a third odd ID misses after two probes.
        CHECK(index.insert(3, three) && index.insert(5, five));
        CHECK(index.bucketLength(1) == 2);
        CHECK(index.find(3) == three && index.find(5) == five);
        const LookupResult miss = index.lookup(7);
        CHECK(miss.node == nullptr && miss.bucket == 1 && miss.examined == 2);
    }
    return checkSummary();
}
