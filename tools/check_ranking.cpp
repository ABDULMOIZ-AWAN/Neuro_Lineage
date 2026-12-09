// Component owner: Owais bin Fahim (independent verification).
// Independent Track B verification. Assessed member tests belong in tests/test_ranking.cpp.
#include "check.h"
#include "ranking.h"

int main() {
    // Rank A before B on citations alone, B before C on year, C before D on ID.
    ListNode a{{70, "A", 2020, 1, 5, 0}, nullptr};
    ListNode b{{90, "B", 1990, 1, 4, 1}, nullptr};
    ListNode c{{10, "C", 2000, 2, 4, 2}, nullptr};
    ListNode d{{30, "D", 2000, 2, 4, 3}, nullptr};
    ListNode e{{2, "E", 1980, 1, 0, 4}, nullptr};
    CHECK(before(&a, &b) && !before(&b, &a));
    CHECK(before(&b, &c) && !before(&c, &b));
    CHECK(before(&c, &d) && !before(&d, &c));
    CHECK(!before(&c, &c));

    ListNode* scratch[5]{};
    ListNode* rows[]{&e, &d, &c, &b, &a};
    mergeSort(rows, scratch, 0, -1);
    CHECK(rows[0] == &e);
    mergeSort(rows, scratch, 2, 2);
    CHECK(rows[2] == &c);
    mergeSort(rows, scratch, 1, 3);
    CHECK(rows[0] == &e && rows[4] == &a && !scratch[0] && !scratch[4]);
    CHECK(rows[1] == &b && rows[2] == &c && rows[3] == &d);
    rows[1] = &d;
    rows[3] = &b;
    for (int pass = 0; pass < 2; ++pass) {
        mergeSort(rows, scratch, 0, 4);  // first reverse/odd length, then already sorted
        CHECK(rows[0] == &a && rows[1] == &b && rows[2] == &c && rows[3] == &d && rows[4] == &e);
    }
    ListNode* out[6]{};
    CHECK(topK(rows, 5, -2, out) == 0 && !out[0]);
    CHECK(topK(rows, 5, 0, out) == 0 && !out[0]);
    CHECK(topK(rows, 5, 1, out) == 1 && out[0] == &a && !out[1]);
    CHECK(topK(rows, 5, 5, out) == 5 && out[4] == &e);
    CHECK(topK(rows, 5, 6, out) == 5 && !out[5]);

    RecordList list;
    buildRanking(list, nullptr);
    CHECK(topK(nullptr, 0, 1, out) == 0);
    ListNode* only = list.insertTail(e.rec);
    buildRanking(list, rows);
    CHECK(topK(rows, 1, 3, out) == 1 && out[0] == only && only == list.first());
    return checkSummary();
}
