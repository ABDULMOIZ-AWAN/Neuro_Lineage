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
        std::cout << "Case: duplicate ID preserves first metadata and later rows\n";
        RecordList list;
        LoadStats stats{};
        // The four data rows yield three unique papers and one rejection.
        CHECK(countDataLines(fixtures + "bad_dup.csv") == 4);
        CHECK(loadRecords(fixtures + "bad_dup.csv", list, nullptr, stats) == 3);
        CHECK(list.size() == 3 && stats.recordsLoaded == 3 && stats.recordsRejected == 1);
        ListNode* kept = list.findById(2);
        CHECK(kept && kept->rec.title == "Toy Paper 2");
        CHECK(list.findById(1) && list.findById(3));
    }
    {
        std::cout << "Case: unknown citing and cited IDs\n";
        // Missing endpoints do not prevent later valid edges from loading.
        checkRejectedEdges("bad_edge.csv");
    }
    {
        std::cout << "Case: duplicate citation and self-loop\n";
        // An existing pair and a paper citing itself are both rejected.
        checkRejectedEdges("bad_dup_edge.csv");
    }
    {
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
