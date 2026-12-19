// Component owner: Unais bin Fahim (independent verification).
#pragma once
#include "cases.h"
#include "console.h"
#include "graph.h"
#include "hash_table.h"
#include "ranking.h"
#include <filesystem>
#include <fstream>
#include <utility>

using IDs = std::vector<int>;
namespace fs = std::filesystem;
inline Record record(int id, int idx = 0, int year = 2000, int citations = 0) {
    return {id, "Paper " + std::to_string(id), year, 1, citations, idx, "tag"};
}
inline std::vector<ListNode*> nodes(const RecordList& list) {
    std::vector<ListNode*> result;
    for (auto* p = list.first(); p; p = p->next) {
        if (static_cast<int>(result.size()) >= list.size()) throw std::runtime_error("catalogue exceeds declared size");
        result.push_back(p);
    }
    return result;
}
inline IDs ids(const std::vector<ListNode*>& rows) {
    IDs result;
    for (auto* p : rows) {
        if (!p) throw std::runtime_error("expected a paper pointer, observed null");
        result.push_back(p->rec.id);
    }
    return result;
}
inline void writeFile(const fs::path& path, const std::string& bytes) {
    std::ofstream file(path, std::ios::binary);
    file.exceptions(std::ios::badbit | std::ios::failbit);
    file << bytes;
}
struct Messages {
    std::ostringstream log;
    std::streambuf* previous = std::cerr.rdbuf(log.rdbuf());
    ~Messages() { std::cerr.rdbuf(previous); }
};

struct Catalogue {
    RecordList list;
    HashTable index{101};
    LoadStats stats{};
    std::vector<EdgePair> edges;
    Graph graph;
private:
    int loadFixture(const fs::path& records, const fs::path& citations) {
        const int count = loadRecords(records.string(), list, &index, stats);
        if (count < 0) throw std::runtime_error("record fixture load failed: " + records.string());
        const int capacity = countDataLines(citations.string());
        if (capacity < 0) throw std::runtime_error("edge fixture load failed: " + citations.string());
        edges.resize(capacity);
        const int accepted = loadEdges(citations.string(), list, &index, edges.data(), capacity, stats, LaterYear::reject);
        if (accepted < 0) throw std::runtime_error("edge fixture load failed");
        edges.resize(accepted);
        return count;
    }
public:
    explicit Catalogue(const fs::path& records, const fs::path& citations)
        : graph(loadFixture(records, citations)) {
        for (auto* p : nodes(list)) graph.setNode(p->rec.idx, p);
        for (auto e : edges)
            if (!graph.addEdge(paper(e.fromId)->rec.idx, paper(e.toId)->rec.idx))
                throw std::runtime_error("graph rejected an accepted citation");
    }
    explicit Catalogue(const fs::path& dir = "data") : Catalogue(dir/"records.csv", dir/"edges.csv") {}
    ListNode* paper(int id) const {
        auto* p = index.find(id);
        if (!p) throw std::runtime_error("expected indexed ID " + std::to_string(id) + ", observed missing");
        return p;
    }
    std::vector<ListNode*> ranked() const {
        std::vector<ListNode*> result(list.size());
        buildRanking(list, result.data());
        return result;
    }
    std::string console(const std::string& keys) const {
        std::istringstream in(keys);
        std::ostringstream out;
        runConsole(in, out, "fixture", list, index, edges.data(), static_cast<int>(edges.size()), &graph);
        return out.str();
    }
};

struct Walk {
    const Graph& graph;
    IDs order, depth, parent;
    Walk(const Graph& g, int start, bool incoming = false)
        : graph(g), order(g.size()), depth(g.size()), parent(g.size()) {
        const int count = g.bfs(start, incoming, order.data(), depth.data(), parent.data());
        if (count < 0 || count > g.size()) throw std::runtime_error("invalid BFS count");
        order.resize(count);
    }
    int id(int index) const {
        const auto* p = graph.nodeAt(index);
        if (!p) throw std::runtime_error("unbound traversal index " + std::to_string(index));
        return p->rec.id;
    }
    IDs visited() const {
        IDs result;
        for (int i : order) result.push_back(id(i));
        return result;
    }
    IDs path(int end) const {
        IDs result;
        for (int i = end; i != -1; i = parent.at(i)) {
            if (result.size() >= parent.size()) throw std::runtime_error("cyclic BFS parent chain");
            result.push_back(id(i));
        }
        std::reverse(result.begin(), result.end());
        return result;
    }
};
