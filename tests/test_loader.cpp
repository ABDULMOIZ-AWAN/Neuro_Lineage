// Component owner: Abdul Moiz (record loading) and Mohammed Abdullah (record and edge validation).
#include "check.h"
#include "loader.h"

static const std::string fixtures = "data/fixtures/";

static int citationCount(const RecordList& list) {
    int total = 0;
    for (ListNode* node = list.first(); node; node = node->next)
        total += node->rec.inDegree;
    return total;
}
        std::cout << "Case: missing records file\n";
        RecordList list;
        LoadStats stats{};
        // A missing input is fatal and leaves the catalogue empty.
        CHECK(loadRecords(fixtures + "no_such_records.csv", list, nullptr, stats) == -1);
        CHECK(list.size() == 0);
    }
    {
        std::cout << "Case: edge header supplied as a records file\n";
        RecordList list;
        LoadStats stats{};
        // A readable file of the wrong schema also fails before any insert.
        CHECK(loadRecords(fixtures + "toy6_edges.csv", list, nullptr, stats) == -1);
        CHECK(list.size() == 0);
    }
    return checkSummary();
}
