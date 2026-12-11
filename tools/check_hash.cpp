// Component owner: Owais bin Fahim (independent verification).
// Independent checkpoint driver. Members write their assessed unit tests separately.
#include "check.h"
#include "hash_table.h"
#include "loader.h"

namespace {
bool matches(LookupResult r, ListNode* node, int b, int length, int examined) {
    return r.node == node && r.bucket == b && r.chainLength == length && r.examined == examined;
}

void collisions() {
    RecordList list;
    auto* a = list.insertTail({11,"a",2000,1,0,0});
    auto* b = list.insertTail({14,"b",2000,1,0,1});
    auto* c = list.insertTail({17,"c",2000,1,0,2});
    {
        HashTable table(3);
        CHECK(table.size() == 0 && matches(table.lookup(11), nullptr, 2, 0, 0));
        CHECK(table.insert(11,a) && table.insert(14,b) && table.insert(17,c));
        ListNode duplicate{b->rec,nullptr};
        CHECK(!table.insert(14,&duplicate) && table.size() == 3 && table.find(14) == b);
        CHECK(matches(table.lookup(11), a, 2, 3, 1));
        CHECK(matches(table.lookup(14), b, 2, 3, 2));
        CHECK(matches(table.lookup(17), c, 2, 3, 3));
        CHECK(matches(table.lookup(20), nullptr, 2, 3, 3));
        CHECK(matches(table.lookup(21), nullptr, 0, 0, 0));
        CHECK(matches(table.lookup(-3), nullptr, -1, 0, 0));
        CHECK(table.bucketLength(-1) == 0 && table.bucketLength(3) == 0 && table.bucketLength(2) == 3);
        CHECK(!table.insert(0,a) && !table.insert(2,nullptr) && !table.insert(2,a));
    }
    CHECK(list.findById(14) == b && b->rec.title == "b");
    for (int cap : {-1,0}) {
        HashTable disabled(cap);
        CHECK(!disabled.insert(11,a) && matches(disabled.lookup(11), nullptr, -1, 0, 0));
    }
}
}

int main() {
    collisions();
    RecordList list;
    HashTable index(101);
    LoadStats stats{};
    EdgePair edges[82]{};
    CHECK(loadRecords("data/records.csv", list, &index, stats) == 38);
    CHECK(loadEdges("data/edges.csv", list, &index, edges, 82, stats) == 82);
    CHECK(stats.recordsRejected == 0 && stats.edgesRejected == 0);
    CHECK(index.size() == 38 && list.size() == 38);
    int received = 0;
    for (auto* node = list.first(); node; node = node->next) {
        CHECK(index.find(node->rec.id) == node);
        received += node->rec.inDegree;
    }
    CHECK(received == 82);
    return checkSummary();
}
