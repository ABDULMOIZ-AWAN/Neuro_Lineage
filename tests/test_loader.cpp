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

static void checkRejectedEdges(const std::string& file) {
    RecordList list;
    LoadStats stats{};
    EdgePair edges[5] = {};
    // Only 4->2, 5->4 and 6->5 survive, in their original order.
    CHECK(loadRecords(fixtures + "toy6_records.csv", list, nullptr, stats) == 6);
    CHECK(loadEdges(fixtures + file, list, nullptr, edges, 5, stats) == 3);
    CHECK(stats.edgesLoaded == 3 && stats.edgesRejected == 2);
    CHECK(edges[0].fromId == 4 && edges[0].toId == 2);
    CHECK(edges[1].fromId == 5 && edges[1].toId == 4);
    CHECK(edges[2].fromId == 6 && edges[2].toId == 5);
    // Only the three accepted targets gain one citation each.
    const int degrees[] = {0, 1, 0, 1, 1, 0};
    for (int i = 0; i < 6; ++i) {
        ListNode* node = list.findById(i + 1);
        CHECK(node && node->rec.inDegree == degrees[i]);
    }
}

int main() {
    {
        std::cout << "Case: complete toy6 import\n";
        RecordList list;
        LoadStats stats{};
        EdgePair edges[7] = {};
        // Each input row is accepted and every accepted edge contributes one count.
        CHECK(loadRecords(fixtures + "toy6_records.csv", list, nullptr, stats) == 6);
        CHECK(stats.recordsLoaded == 6 && stats.recordsRejected == 0);
        CHECK(loadEdges(fixtures + "toy6_edges.csv", list, nullptr, edges, 7, stats) == 7);
        CHECK(stats.edgesLoaded == 7 && stats.edgesRejected == 0);
        CHECK(citationCount(list) == 7);
    }
    {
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
    // List-scan loader suite before index wiring.
    return checkSummary();
}
