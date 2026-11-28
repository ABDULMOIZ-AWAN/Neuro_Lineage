// Component owner: Faeza Aamir.
#include "check.h"
#include "ranking.h"

static ListNode* paper(RecordList& list, int id, int year, int citations) {
    return list.insertTail({id, "Paper", year, 1, citations, list.size()});
}

int main() {
    RecordList toy;
    const int years[] = {1990, 1995, 1992, 2000, 2005, 2010};
    const int degrees[] = {2, 1, 2, 1, 1, 0};
    const int expected[] = {1, 3, 2, 4, 5, 6};
    ListNode* original[6] = {};
    ListNode* ranked[6] = {};
    {
        std::cout << "Case: full toy6 citation ranking\n";
        for (int i = 0; i < 6; ++i)
            original[i] = paper(toy, i + 1, years[i], degrees[i]);
        buildRanking(toy, ranked);
        // Every rank points to the hand-ranked paper in the original list.
        for (int i = 0; i < 6; ++i)
            CHECK(ranked[i] == original[expected[i] - 1]);
    }
    {
        std::cout << "Case: year breaks a citation tie\n";
        RecordList tied;
        ListNode* newer = paper(tied, 10, 2010, 4);
        ListNode* older = paper(tied, 20, 2000, 4);
        ListNode* pair[2] = {};
        buildRanking(tied, pair);
        // The older paper wins even though its ID is larger.
        CHECK(pair[0] == older && pair[1] == newer);
    }
    {
        std::cout << "Case: ID breaks a year and citation tie\n";
        RecordList tied;
        ListNode* larger = paper(tied, 30, 2000, 4);
        ListNode* smaller = paper(tied, 20, 2000, 4);
        ListNode* pair[2] = {};
        buildRanking(tied, pair);
        // Equal counts and years put the smaller ID first.
        CHECK(pair[0] == smaller && pair[1] == larger);
    }
    {
        std::cout << "Case: empty, singleton and odd-length merge ranges\n";
        ListNode* items[] = {original[4], original[3], original[1], original[2], original[0]};
        ListNode* scratch[5] = {};
        // Empty and singleton ranges leave the first slot untouched.
        mergeSort(items, scratch, 0, -1);
        CHECK(items[0] == original[4]);
        mergeSort(items, scratch, 0, 0);
        CHECK(items[0] == original[4]);
        // Sorting five papers in reverse rank order includes both endpoints.
        mergeSort(items, scratch, 0, 4);
        for (int i = 0; i < 5; ++i) CHECK(items[i] == original[expected[i] - 1]);
    }
    {
        std::cout << "Case: inclusive middle range\n";
        ListNode* items[] = {original[5], original[4], original[3], original[1], original[0]};
        ListNode* scratch[5] = {};
        mergeSort(items, scratch, 1, 3);
        // Only the three middle pointers move.
        CHECK(items[0] == original[5] && items[4] == original[0]);
        CHECK(items[1] == original[1] && items[2] == original[3] && items[3] == original[4]);
    }
    {
        std::cout << "Case: Top K boundaries and shared storage\n";
        ListNode* top[6] = {};
        // Zero copies nothing, one gives the winner and oversized requests stop at six.
        CHECK(topK(ranked, 6, 0, top) == 0 && top[0] == nullptr);
        CHECK(topK(ranked, 6, 1, top) == 1 && top[0] == original[0]);
        CHECK(topK(ranked, 6, 6, top) == 6);
        CHECK(topK(ranked, 6, 9, top) == 6);
        ListNode* node = toy.first();
        for (int i = 0; i < 6; ++i) {
            // The ranked view and catalogue retain their own orders and share records.
            CHECK(top[i] == original[expected[i] - 1]);
            CHECK(node == original[i]);
            if (!node) break;
            CHECK(node->rec.id == i + 1 && node->rec.year == years[i] && node->rec.inDegree == degrees[i]);
            node = node->next;
        }
        CHECK(node == nullptr);
    }
    // Unit tests complete before console Top K hook.
    return checkSummary();
}
