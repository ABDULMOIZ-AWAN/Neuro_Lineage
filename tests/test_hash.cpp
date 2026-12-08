// Component owner: Mohammed Abdullah.
#include "check.h"
#include "hash_table.h"

static ListNode* paper(RecordList& list, int id) {
    return list.insertTail({id, "Paper", 2000, 1, 0, list.size()});
}

int main() {
    RecordList list;
    {
        std::cout << "Case: empty index\n";
        HashTable empty(3);
        const LookupResult miss = empty.lookup(5);
        // A miss maps to its bucket without inspecting an entry.
        CHECK(empty.size() == 0);
        CHECK(miss.node == nullptr && miss.bucket == 2);
        CHECK(miss.chainLength == 0 && miss.examined == 0);
    }
    {
        std::cout << "Case: six indexed list nodes\n";
        HashTable index(7);
        for (int id = 1; id <= 6; ++id) {
            ListNode* node = paper(list, id);
            // The index borrows this node and each ID uses its own bucket.
            CHECK(index.insert(id, node));
            CHECK(index.find(id) == node);
            CHECK(index.bucketLength(id) == 1);
        }
        // All six lookups still point into the complete catalogue.
        CHECK(index.size() == 6);
        for (ListNode* node = list.first(); node; node = node->next)
            CHECK(index.find(node->rec.id) == node);
    }
    {
        std::cout << "Case: duplicate key with different metadata\n";
        HashTable index(3);
        ListNode* first = list.first();
        RecordList other;
        ListNode* duplicate = other.insertTail({1, "Replacement", 2020, 2, 0, 0});
        // A repeated key cannot grow the table or replace the original pointer.
        CHECK(index.insert(1, first));
        CHECK(!index.insert(1, duplicate));
        CHECK(index.size() == 1);
        CHECK(index.find(1) == first);
    }
    {
        std::cout << "Case: list node survives index destruction\n";
        ListNode* saved = list.first();
        {
            HashTable temporary(3);
            // The nested table indexes an existing list node.
            CHECK(temporary.insert(1, saved));
        }
        // The list still owns the same readable paper.
        CHECK(list.findById(1) == saved && saved->rec.id == 1);
    }
    return checkSummary();
}
