// Component owner: Owais bin Fahim (startup integration).
#include "console.h"
#include "record_index.h"

#include <filesystem>
#include <iostream>
#include <memory>

namespace {
class ListFallbackIndex : public RecordIndex {
    const RecordList& list;
public:
    explicit ListFallbackIndex(const RecordList& papers) : list(papers) {}
    ListNode* find(int id) const override { return list.findById(id); }
    bool insert(int, ListNode*) override { return true; }
};
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: neurolineage [dataset-directory]\n";
        return 1;
    }
    const std::filesystem::path directory = argc == 2 ? argv[1] : "data";
    const std::string recordsPath = (directory / "records.csv").string();
    const std::string edgesPath = (directory / "edges.csv").string();
    std::cout << "Loading dataset: " << directory.string() << '\n';

    RecordList papers;
    LoadStats stats{};
    const int paperCount = loadRecords(recordsPath, papers, nullptr, stats);
    if (paperCount < 0) {
        std::cerr << "Stopped loading records from " << recordsPath << '\n';
        return 1;
    }
    const int capacity = countDataLines(edgesPath);
    if (capacity < 0) {
        std::cerr << "Stopped reading edges from " << edgesPath << '\n';
        return 1;
    }
    auto edges = std::make_unique<EdgePair[]>(capacity);
    const int edgeCount = loadEdges(edgesPath, papers, nullptr, edges.get(), capacity, stats, LaterYear::reject);
    if (edgeCount < 0) {
        std::cerr << "Stopped loading edges from " << edgesPath << '\n';
        return 1;
    }
    std::cout << "Accepted papers: " << paperCount << " | Accepted citations: " << edgeCount
              << "\nRejected record rows: " << stats.recordsRejected
              << " | Rejected edge rows: " << stats.edgesRejected << '\n';
    ListFallbackIndex index(papers);
    runConsole(std::cin, std::cout, directory.string(), papers, index, edges.get(), edgeCount, nullptr);
    return 0;
}
