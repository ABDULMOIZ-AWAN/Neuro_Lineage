// Component owner: Owais bin Fahim (independent verification).
// Checkpoint verification driver. Course members write their assessed unit tests separately.
#include "check.h"
#include "loader.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <memory>

namespace {
namespace fs = std::filesystem;

void writeFile(const fs::path& path, const std::string& contents) {
    std::ofstream file(path, std::ios::binary);
    file.exceptions(std::ios::badbit | std::ios::failbit);
    file << contents;
    file.close();
}

void checkLongList() {
    RecordList list;
    ListNode* first = nullptr;
    ListNode* last = nullptr;
    for (int i = 0; i < 1000; ++i) {
        last = list.insertTail({2*i+1, "Paper", 2000, 1, 0, i});
        if (i == 0) first = last;
    }
    CHECK(list.size() == 1000 && list.first() == first);
    int n = 0;
    ListNode* node = list.first();
    while (node && n < 1000 && node->rec.id == 2*n+1) {
        ++n;
        node = node->next;
    }
    CHECK(n == 1000 && node == nullptr);
    CHECK(last && last == list.findById(1999) && last->next == nullptr);
    CHECK(list.findById(2000) == nullptr);
}

class Capture {
    std::ostringstream stream;
    std::streambuf* original = std::cerr.rdbuf(stream.rdbuf());
public:
    ~Capture() { std::cerr.rdbuf(original); }
    bool has(const std::string& text) const { return stream.str().find(text) != std::string::npos; }
};

void checkRecovery(const fs::path& dir) {
    const std::string records = (dir / "records.csv").string();
    const std::string edges = (dir / "edges.csv").string();
    RecordList list;
    LoadStats stats{};
    Capture log;
    writeFile(records, "\xEF\xBB\xBFid,title,year,layer\r\n"
                       "91,\"A, \"\"quoted\"\" paper\",2002,1\r\n"
                       "91,Different,2004,3\r\n"
                       "92,Missing,2000\r\n"
                       "93,Extra,2000,1,extra\r\n"
                       "0,Zero,2000,1\r\n"
                       "2147483648,Overflow,2000,1\r\n"
                       "-7,Negative,2000,1\r\n"
                       "94,Year,2000x,1\r\n"
                       "95,Year,2147483648,1\r\n"
                       "96,Layer,2010,5\r\n"
                       "97,Layer,2010,1x\r\n"
                       "98,   ,2000,1\r\n"
                       "99,Bad\"quote,2000,1\r\n\r\n"
                       "7,\"Two\r\nlines\",2001,2");
    CHECK(countDataLines(records) == 14);
    CHECK(loadRecords(records, list, nullptr, stats) == 2);
    CHECK(stats.recordsLoaded == 2 && stats.recordsRejected == 12 && list.size() == 2);
    auto first = list.findById(91);
    auto last = list.findById(7);
    CHECK(first && last && first->rec.keywords.empty() && last->rec.keywords.empty());
    CHECK(first && first->rec.title == "A, \"quoted\" paper" && first->rec.idx == 0);
    CHECK(last && last->rec.title == "Two\r\nlines" && last->rec.idx == 1);
    CHECK(first && last && first->rec.inDegree == 0 && last->rec.inDegree == 0);
    CHECK(log.has(records + ":3: REJECTED: duplicate paper ID 91"));
    CHECK(log.has(records + ":14: REJECTED: invalid quoting"));

    writeFile(edges, "\xEF\xBB\xBF" "citing_id,cited_id\r\n"
                     "5,91\r\n91,5\r\n91,91\r\n91,7,extra\r\n"
                     "7,2147483648\r\n7,91x\r\n7,91\r\n7,91\r\n91,7");
    CHECK(countDataLines(edges) == 9);
    EdgePair buf[2]{{-1,-1},{-1,-1}};
    CHECK(loadEdges(edges, list, nullptr, buf, 1, stats) == 1);
    CHECK(stats.edgesLoaded == 1 && stats.edgesRejected == 8);
    CHECK(buf[0].fromId == 7 && buf[0].toId == 91 && buf[1].fromId == -1 && buf[1].toId == -1);
    CHECK(first && last && first->rec.inDegree == 1 && last->rec.inDegree == 0);
    CHECK(log.has(edges + ":2: REJECTED: unknown citing ID 5"));
    CHECK(log.has(edges + ":3: REJECTED: unknown cited ID 5"));
    CHECK(log.has(edges + ":8: WARNING: 7 -> 91"));
    CHECK(log.has(edges + ":9: REJECTED: duplicate citation"));
    CHECK(log.has(edges + ":10: REJECTED: edge buffer full"));
    CHECK(stats.recordsLoaded == 2 && stats.recordsRejected == 12);
    CHECK(loadEdges(edges, list, nullptr, nullptr, 0, stats) == 0 && stats.edgesRejected == 9);
    CHECK(first && last && first->rec.inDegree == 1 && last->rec.inDegree == 0);
}

void checkFileErrors(const fs::path& dir) {
    const std::string file = (dir / "another.csv").string();
    RecordList list;
    LoadStats stats{};
    Capture log;
    CHECK(loadRecords(file, list, nullptr, stats) == -1);
    CHECK(countDataLines(file) == -1);
    CHECK(loadEdges(file, list, nullptr, nullptr, 0, stats) == -1);
    CHECK(log.has(file + ": cannot open file"));
    writeFile(file, "id,title,layer,year\n");
    CHECK(loadRecords(file, list, nullptr, stats) == -1);
    writeFile(file, "cited_id,citing_id\n");
    CHECK(loadEdges(file, list, nullptr, nullptr, 0, stats) == -1);
    writeFile(file, "id,title,year,layer\n");
    CHECK(loadRecords(file, list, nullptr, stats) == 0 && stats.recordsRejected == 0);
    writeFile(file, "citing_id,cited_id");
    CHECK(countDataLines(file) == 0);
    CHECK(loadEdges(file, list, nullptr, nullptr, 0, stats) == 0 && stats.edgesRejected == 0);
}

// Simulate a borrowed index reporting a miss and then refusing the new node.
void checkFatalInsert(const fs::path& dir) {
    struct RefusingIndex : RecordIndex {
        ListNode* find(int) const override { return nullptr; }
        bool insert(int, ListNode*) override { return false; }
    };
    RecordList list;
    RefusingIndex index;
    LoadStats stats{};
    Capture log;
    const auto file = (dir / "records.csv").string();
    writeFile(file, "id,title,year,layer\n7,First,2000,1\n8,Unreached,2001,2\n");
    CHECK(loadRecords(file, list, &index, stats) == -1);
    CHECK(log.has(file + ": index disagrees with lookup; discard incomplete catalogue"));
    CHECK(list.size() == 1 && list.first() && list.first()->rec.id == 7);
    CHECK(stats.recordsLoaded == 0 && stats.recordsRejected == 0);
}

void checkProduction() {
    RecordList list;
    LoadStats stats{};
    int accepted = loadRecords("data/records.csv", list, nullptr, stats);
    const ListNode* first = list.first();
    CHECK(first && first->rec.id == 101 && first->rec.keywords == "neural networks;training");
    CHECK(accepted == 38 && stats.recordsLoaded == 38 && list.size() == 38 && stats.recordsRejected == 0);
    if (accepted != 38) return;
    int capacity = countDataLines("data/edges.csv");
    CHECK(capacity == 82);
    if (capacity != 82) return;
    auto edges = std::make_unique<EdgePair[]>(capacity);
    CHECK(loadEdges("data/edges.csv", list, nullptr, edges.get(), capacity, stats) == 82);
    CHECK(stats.edgesLoaded == 82 && stats.edgesRejected == 0);
    int total = 0;
    int tagged = 0;
    int position = 0;
    bool dense = true;
    for (auto* node = list.first(); node; node = node->next) {
        if (node->rec.idx != position) dense = false;
        ++position;
        total += node->rec.inDegree;
        if (!node->rec.keywords.empty()) ++tagged;
    }
    CHECK(dense && position == 38);
    CHECK(total == 82);
    CHECK(tagged == 38);
    struct Tally { int id, degree; };
    for (auto expected : {Tally{103,9}, {102,8}, {208,8}, {206,6}, {305,6}}) {
        const ListNode* node = list.findById(expected.id);
        CHECK(node && node->rec.inDegree == expected.degree);
        if (node) std::cout << "Paper " << node->rec.id << " in-degree " << node->rec.inDegree << '\n';
    }
}

void checkFiveColumns(const fs::path& dir) {
    const std::string records = (dir / "records.csv").string();
    const std::string edges = (dir / "edges.csv").string();
    RecordList list;
    LoadStats stats{};
    Capture log;
    writeFile(records, "id,title,year,layer,keywords\n");
    CHECK(loadRecords(records, list, nullptr, stats) == 0 && stats.recordsRejected == 0);
    writeFile(records, "id,title,year,layer,keywords\n"
                       "1,Missing tags,1990,1\n"
                       "2,Extra field,1991,2,tag,extra\n"
                       "3,Invalid tags,1991,2,tag;;other\n"
                       "4,\"An unclosed field,1990,1,lost\n"
                       "11,First,2001,1,alpha\n"
                       "2,Second,2005,2,beta\n"
                       "57,Third,2009,3,\"a,b;Case \"\"X\"\"\"");
    CHECK(loadRecords(records, list, nullptr, stats) == 3 && stats.recordsRejected == 4);
    CHECK(list.findById(57) && list.findById(57)->rec.keywords == "a,b;Case \"X\"");
    CHECK(list.findById(57) && list.findById(57)->rec.idx == 2);
    writeFile(edges, "citing_id,cited_id\n57,2\n9,57\n2,11\n57,11");
    EdgePair accepted[3]{};
    CHECK(loadEdges(edges, list, nullptr, accepted, 3, stats) == 3 && stats.edgesRejected == 1);
    CHECK(accepted[0].fromId == 57 && accepted[0].toId == 2);
    CHECK(accepted[1].fromId == 2 && accepted[1].toId == 11);
    CHECK(accepted[2].fromId == 57 && accepted[2].toId == 11);
}
}

int main(int argc, char* argv[]) {
    if (argc != 2 || !std::filesystem::create_directory(argv[1])) {
        std::cerr << "Usage: check_storage <new scratch directory>\n";
        return 2;
    }
    checkLongList();
    checkRecovery(argv[1]);
    checkFileErrors(argv[1]);
    checkFatalInsert(argv[1]);
    checkFiveColumns(argv[1]);
    checkProduction();
    for (const char* name : {"records.csv", "edges.csv", "another.csv"}) {
        std::filesystem::remove(std::filesystem::path(argv[1]) / name);
    }
    std::filesystem::remove(argv[1]);
    return checkSummary();
}
