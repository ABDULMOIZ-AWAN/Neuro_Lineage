// Component owner: Abdul Moiz.
// List scenarios: empty list; append 10, 42, 7 and check lookup, identity and
// insertion order; T1.4 growth to 1,000 nodes.

#include "check.h"
#include "linked_list.h"

int main() {
    {
        RecordList empty;
        CHECK(empty.size() == 0);
        CHECK(empty.first() == nullptr);
        CHECK(empty.findById(42) == nullptr);
    }

    {
        RecordList list;
        const Record firstRecord{10, "First paper", 1990, 1, 2, 0};
        ListNode* first = list.insertTail(firstRecord);
        CHECK(first != nullptr);
        CHECK(list.size() == 1);
        CHECK(list.first() == first);
        CHECK(list.findById(10) == first);
        if (first != nullptr) {
            CHECK(first->rec.id == 10);
            CHECK(first->rec.title == "First paper");
            CHECK(first->rec.year == 1990);
            CHECK(first->rec.layer == 1);
            CHECK(first->rec.inDegree == 2);
            CHECK(first->rec.idx == 0);
            CHECK(first->next == nullptr);
        }

        const Record secondRecord{42, "Second paper", 2001, 2, 0, 1};
        const Record thirdRecord{7, "Third paper", 2015, 4, 1, 2};
        ListNode* second = list.insertTail(secondRecord);
        ListNode* third = list.insertTail(thirdRecord);
        CHECK(second != nullptr);
        CHECK(third != nullptr);
        CHECK(list.size() == 3);
        CHECK(list.first() == first);
        CHECK(list.findById(42) == second);
        CHECK(list.findById(7) == third);
        CHECK(list.findById(99) == nullptr);
        if (first != nullptr && second != nullptr && third != nullptr) {
            CHECK(first != second && second != third && first != third);
            CHECK(first->rec.id == 10);
            CHECK(first->next == second);
            CHECK(second->rec.id == 42);
            CHECK(second->next == third);
            CHECK(third->rec.id == 7);
            CHECK(third->next == nullptr);
        }
    }

    {
        RecordList list;
        ListNode* saved = nullptr;
        for (int id = 1; id <= 1000; ++id) {
            ListNode* inserted = list.insertTail({id, "Growth", 2000, 1, 0, id - 1});
            if (id == 17) saved = inserted;
        }

        CHECK(list.size() == 1000);
        const ListNode* node = list.first();
        CHECK(node && node->rec.id == 1);
        // Reach the final node through the links. Bound the walk even on a cycle.
        for (int position = 1; node && position < 1000; ++position) node = node->next;
        CHECK(node && node->rec.id == 1000 && node->next == nullptr);
        const ListNode* found = list.findById(17);
        CHECK(saved && found == saved);
        if (found && found == saved) CHECK(saved->rec.id == 17 && saved->rec.idx == 16);
    }

    return checkSummary();
}
