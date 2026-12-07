// Component owner: Owais bin Fahim (independent verification).
// Independent integration and console verification using the production loader and ranker.
#include "check.h"
#include "console.h"
#include "ranking.h"

#include <sstream>
#include <vector>

namespace {
struct ExpectedPaper { int id, citations; };
struct Original { ListNode* address; ListNode* next; Record record; };

bool sameRecord(const Record& a, const Record& b) {
    return a.id == b.id && a.title == b.title && a.year == b.year && a.layer == b.layer
        && a.inDegree == b.inDegree && a.idx == b.idx && a.keywords == b.keywords;
}

class ScanLookup final : public RecordIndex {
    const RecordList& list;
public:
    explicit ScanLookup(const RecordList& papers) : list(papers) {}
    mutable std::vector<int> requested;
    ListNode* find(int id) const override {
        requested.push_back(id);
        return list.findById(id);
    }
    bool insert(int, ListNode*) override { return false; } // console only borrows the index
};

void checkConsole(const RecordList& list, const std::vector<EdgePair>& edges,
                  const std::vector<ListNode*>& full) {
    ScanLookup lookup(list);
    std::ostringstream out;
    const int n = list.size();
    // Cancel K, retry invalid K, open rank 2 and return, then request 1 and n.
    std::istringstream in("3\n0\n3\n\n2abc\n-1\n" + std::to_string(n + 1)
        + "\n2\n3\n2\n0\n0\n3\n1\n0\n3\n" + std::to_string(n) + "\n0\n0\n");
    runConsole(in, out, "verification", list, lookup, edges.data(), static_cast<int>(edges.size()));
    const std::string transcript = out.str();
    CHECK(transcript.find("3. Most cited papers (Top K)") != std::string::npos);
    CHECK(transcript.find("Enter a whole number from 0 to " + std::to_string(n)) != std::string::npos);
    CHECK(transcript.find("Enter a whole number from 0 to 2") != std::string::npos);
    const Record& second = full[1]->rec;
    CHECK(lookup.requested == std::vector<int>{second.id});
    const std::string heading = "Top 2 | Direct citations received in this dataset";
    const std::string prompt = "Select rank: ";
    const auto first = transcript.find(heading);
    const auto end = transcript.find(prompt, first);
    const auto detail = transcript.find(second.title + " (" + std::to_string(second.year)
                                         + ") | Paper ID " + std::to_string(second.id), end);
    CHECK(first != std::string::npos && end != std::string::npos && detail != std::string::npos);
    if (end != std::string::npos && detail != std::string::npos) {
        const auto screen = transcript.substr(first, end - first + prompt.size());
        CHECK(screen.find("2. " + second.title) != std::string::npos);
        CHECK(screen.find("| ID " + std::to_string(second.id)) != std::string::npos);
        CHECK(screen.find("Direct citations: " + std::to_string(second.inDegree)) != std::string::npos);
        CHECK(transcript.find(screen, detail) != std::string::npos);
    }
    CHECK(transcript.find("Top 1 |") != std::string::npos);
    CHECK(transcript.find("Top " + std::to_string(n) + " |") != std::string::npos);
}

void checkDataset(const std::string& recordsPath, const std::string& edgesPath, int n, int m,
                  const std::vector<ExpectedPaper>& expected) {
    RecordList list;
    LoadStats stats{};
    int loaded = loadRecords(recordsPath, list, nullptr, stats);
    CHECK(loaded == n && stats.recordsRejected == 0);
    std::vector<EdgePair> edges(m);
    int accepted = loadEdges(edgesPath, list, nullptr, edges.data(), m, stats);
    CHECK(accepted == m && stats.edgesRejected == 0);
    if (loaded != n || accepted != m) return;
    std::vector<Original> original;
    for (auto* node = list.first(); node; node = node->next) {
        original.push_back({node, node->next, node->rec});
    }
    std::vector<ListNode*> full(n);
    buildRanking(list, full.data());
    const int k = static_cast<int>(expected.size());
    std::vector<ListNode*> first(k), again(k);
    CHECK(topK(full.data(), n, k, first.data()) == k);
    CHECK(topK(full.data(), n, k, again.data()) == k && again == first);
    for (int i = 0; i < k; ++i) {
        CHECK(first[i] && first[i] == list.findById(expected[i].id)
              && first[i]->rec.inDegree == expected[i].citations);
        if (first[i]) std::cout << "rank " << i+1 << "  ID " << first[i]->rec.id
                                << "  citations " << first[i]->rec.inDegree << '\n';
    }
    if (full.size() > 1 && full[1]) checkConsole(list, edges, full);
    CHECK(list.size() == n && list.first() == original.front().address);
    bool intact = true;
    for (const Original& saved : original) {
        intact = intact && saved.address->next == saved.next && sameRecord(saved.address->rec, saved.record);
    }
    CHECK(intact);
}
}

int main() {
    checkDataset("data/fixtures/toy6_records.csv", "data/fixtures/toy6_edges.csv", 6, 7,
                 {{1,2},{3,2},{2,1},{4,1},{5,1},{6,0}});
    checkDataset("data/records.csv", "data/edges.csv", 38, 82,
                 {{103,9},{102,8},{208,8},{206,6},{305,6}});
    RecordList empty;
    ScanLookup lookup(empty);
    std::istringstream in("3\n0\n0\n");
    std::ostringstream out;
    runConsole(in, out, "empty", empty, lookup, nullptr, 0);
    CHECK(out.str().find("No papers available.") != std::string::npos);
    CHECK(out.str().find("How many papers?") == std::string::npos && lookup.requested.empty());
    return checkSummary();
}
