// Component owner: Owais bin Fahim (independent verification).
#include "fixture.h"

namespace {
void metrics(const LookupResult& r, ListNode* node, int bucket, int length, int examined) {
    EXPECT(r.node, node);
    EXPECT(r.bucket, bucket);
    EXPECT(r.chainLength, length);
    EXPECT(r.examined, examined);
}
struct Chain {
    RecordList list;
    HashTable table{3};
    Chain() {
        for (int id : {11,14,17})
            if (!table.insert(id, list.insertTail(record(id)))) throw std::runtime_error("chain setup failed");
    }
};
}
int main() {
    cases::run("Empty table", [] {
        HashTable index(3);
        EXPECT(index.size(), 0);
        metrics(index.lookup(11), nullptr, 2, 0, 0);
    });
    cases::run("Normal hit", [] {
        RecordList list;
        HashTable index(5);
        auto* p = list.insertTail(record(17));
        EXPECT(index.insert(17,p), true);
        metrics(index.lookup(17), p, 2, 1, 1);
    });
    cases::run("Duplicate key", [] {
        RecordList list;
        HashTable index(3);
        auto* first = list.insertTail(record(11));
        auto* other = list.insertTail(record(11));
        EXPECT(index.insert(11,first), true);
        EXPECT(index.insert(11,other), false);
        EXPECT(index.find(11), first);
        EXPECT(index.size(), 1);
    });
    cases::run("Forced collision", [] {
        Chain c;
        EXPECT(c.table.bucketLength(2), 3);
        int examined = 0;
        for (int id : {11,14,17}) metrics(c.table.lookup(id), c.list.findById(id), 2, 3, ++examined);
    });
    cases::run("Miss in a populated chain", [] {
        Chain c;
        metrics(c.table.lookup(20), nullptr, 2, 3, 3);
    });
    cases::run("Ownership and independent buckets", [] {
        RecordList list;
        auto* a = list.insertTail(record(6));
        auto* b = list.insertTail(record(7));
        {
            HashTable index(3);
            EXPECT(index.insert(6,a), true);
            EXPECT(index.insert(7,b), true);
            metrics(index.lookup(6), a, 0, 1, 1);
            metrics(index.lookup(7), b, 1, 1, 1);
            metrics(index.lookup(-1), nullptr, -1, 0, 0);
            EXPECT(index.bucketLength(3), 0);
        }
        EXPECT(list.findById(6), a);
        EXPECT(list.findById(7), b);
        EXPECT(ids(nodes(list)), IDs({6,7}));
    });
    return cases::finish();
}
