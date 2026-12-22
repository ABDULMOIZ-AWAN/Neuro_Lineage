// Component owner: Unais bin Fahim (console integration).
// Feature responsibilities: ID lookup, title and keyword matching and diagnostics, Mohammed Abdullah; traversal, Abdullah Sethi; Top K, Faeza Aamir.
#include "console.h"
#include "console_ui.h"
#include "ranking.h"
#include "hash_table.h"
#include "graph.h"
#include "title_search.h"

#include <iostream>
#include <limits>
#include "array_cleanup.h"
#include <sstream>
#include "timing_snapshot.h"

namespace {
// Stable merge sort for the display arrays. Keep the ranking rules in ranking.cpp.
template<class T, class Less>
void sortRange(T* data, T* work, int first, int end, const Less& less) {
    if (end - first < 2) return;
    const int mid = first + (end - first) / 2;
    sortRange(data, work, first, mid, less);
    sortRange(data, work, mid, end, less);
    int left = first, right = mid;
    for (int i = first; i < end; ++i) {
        if (left == mid || (right < end && less(data[right], data[left])))
            work[i] = data[right++];
        else
            work[i] = data[left++];
    }
    for (int i = first; i < end; ++i) data[i] = work[i];
}

template<class T, class Less>
void sortDisplay(T* data, int count, const Less& less) {
    if (count < 2) return;
    T* work = new T[count];
    ArrayCleanup releaseWork(work);
    sortRange(data, work, 0, count, less);
}

int paperMatchTier(const Record& rec, const std::string& term) {
    const int title = titleMatchTier(rec.title, term);
    if (title == 1) return 1;
    const std::string tags = ";" + normalizeTitle(rec.keywords) + ";";
    if (term.find(';') == std::string::npos && tags.find(";" + term + ";") != std::string::npos) return 2;
    return title;
}

class Explorer {
public:
    Explorer(std::istream& input, std::ostream& output, const RecordList& papers,
             const RecordIndex& index, const EdgePair* edges, int edgeCount, const Graph* graph)
        : in(input), out(output), papers(papers), index(index), edges(edges), edgeCount(edgeCount),
          ranked(new ListNode*[papers.size()]), releaseRanking(ranked), graph(graph) {
        buildRanking(papers, ranked);
    }

    void home(const std::string& directory);

private:
    std::istream& in;
    std::ostream& out;
    const RecordList& papers;
    const RecordIndex& index;
    const EdgePair* edges;
    int edgeCount;
    ListNode** const ranked;
    ArrayCleanup<ListNode*> releaseRanking;
    const Graph* graph;
    bool trace(const Record& paper, bool incoming, const std::string& back);
    bool comparePapers(const Record& paper, const std::string& back);

    bool openPaper(int id, const std::string& origin, console::PaperAction action);
    bool details(const Record& paper, const std::string& origin);
    bool diagnostics();
    void compareLookups();
    using Selection = std::function<bool(int)>;
    bool listScreen(const std::string& heading, const std::string& back,
                    const std::string& origin, ListNode* const* rows, int count,
                    const Selection& pick = {}, bool grouped = false, const std::string& prompt = "> ");
    bool catalogue();
    bool mostCited();
    bool categories(const std::string& back, const Selection& pick = {});
    int matches(const std::string& query, ListNode** rows) const;
    bool recovery(const std::string& term, const std::string& back, const Selection& pick,
                  bool& leaveSearch);
    bool search(const std::string& back = "Home", const Selection& pick = {});
    bool lookup();
};

bool Explorer::openPaper(int id, const std::string& origin, console::PaperAction action) {
    const ListNode* selected = index.find(id);
    if (!selected) {
        out << "Paper ID " << id << " was not found in the index.\n";
        return true;
    }
    if (action == console::PaperAction::details) return details(selected->rec, origin);
    if (action == console::PaperAction::compare) return comparePapers(selected->rec, origin);
    return trace(selected->rec, action == console::PaperAction::citing, origin);
}

bool Explorer::details(const Record& paper, const std::string& origin) {
    int directReferences = 0;
    for (int i = 0; i < edgeCount; ++i) {
        if (edges[i].fromId == paper.id) ++directReferences;
    }
    if (!graph) return console::showDetails(in, out, paper, directReferences, origin);
    return console::showDetails(in, out, paper, directReferences, origin, [&](int action) {
        return action == 3 ? comparePapers(paper, "first paper") : trace(paper, action == 2, paper.title);
    });
}

struct Traversal {
    int* const order;
    ArrayCleanup<int> releaseOrder;
    int* const depth;
    ArrayCleanup<int> releaseDepth;
    int* const parent;
    ArrayCleanup<int> releaseParent;
    int count;
    Traversal(const Graph& graph, int start, bool incoming)
        : order(new int[graph.size()]), releaseOrder(order),
          depth(new int[graph.size()]), releaseDepth(depth),
          parent(new int[graph.size()]), releaseParent(parent),
          count(graph.bfs(start, incoming, order, depth, parent)) {}
};

void printPath(std::ostream& out, const Graph& g, const Traversal& walk, int end, bool incoming) {
    int* path = new int[walk.depth[end] + 1]{};
    ArrayCleanup releasePath(path);
    int length = 0;
    for (int v = end; v >= 0; v = walk.parent[v]) path[length++] = v;
    for (int i = length - 1; i >= 0; --i) {
        out << g.nodeAt(path[i])->rec.id;
        if (i) out << (incoming ? " <- " : " -> ");
    }
}

bool Explorer::trace(const Record& paper, bool incoming, const std::string& back) {
    Traversal walk(*graph, paper.idx, incoming);
    out << (incoming ? "Citing papers for " : "References of ") << paper.title << '\n';
    sortDisplay(walk.order, walk.count, [&](int a, int b) {
        if (walk.depth[a] != walk.depth[b]) return walk.depth[a] < walk.depth[b];
        return graph->nodeAt(a)->rec.id < graph->nodeAt(b)->rec.id;
    });
    int layers[5]{}, farthest = 0;
    for (int i = 1; i < walk.count; ++i) {
        int v = walk.order[i];
        const auto& rec = graph->nodeAt(v)->rec;
        if (walk.depth[v] != farthest) {
            farthest = walk.depth[v];
            out << "\nHop " << farthest << (farthest == 1 ? " (direct)" : " (indirect)") << '\n';
        }
        out << "ID " << rec.id << " | " << rec.title << " (" << rec.year << ", "
            << console::layerName(rec.layer) << ")\n    Path: ";
        printPath(out, *graph, walk, v, incoming);
        out << '\n';
        ++layers[rec.layer];
    }
    if (walk.count == 1) {
        if (incoming) out << "No papers in this collection cite " << paper.title << ".\n";
        else out << "No references from this paper within the collection.\n";
    }
    out << '\n' << walk.count-1 << (walk.count == 2 ? " distinct paper" : " distinct papers") << " | farthest hop " << farthest << '\n';
    if (!incoming) {
        for (int i = 1; i <= 4; ++i) out << "L" << i << " " << layers[i] << (i == 4 ? '\n' : ' ');
    }
    return console::readNumber(in, out, "0. Back to " + back + ": ", 0) >= 0;
}

bool Explorer::comparePapers(const Record& first, const std::string& backLabel) {
    while (true) {
        out << "\nFirst paper: " << first.title << "\n1. Search for second paper\n2. Browse categories\n0. Cancel\n";
        auto mode = console::readNumber(in, out, "> ", 2);
        if (mode < 0) return false;
        if (mode == 0) return true;
        const ListNode* second = nullptr;
        // A selection closes the nested picker. EOF closes it without setting second.
        Selection select = [&](int id) { second = index.find(id); return false; };
        const bool back = mode == 1 ? search("Compare", select) : categories("Compare", select);
        if (back) continue;
        if (!second) return false;
        if (second->rec.id == first.id) { out << "Choose a different paper.\n"; continue; }
        out << first.title << " and " << second->rec.title << " | Each arrow means cites.\n";
        Traversal a(*graph, first.idx, false), b(*graph, second->rec.idx, false);
        int shared = 0;
        for (int i = 1; i < a.count; ++i) {
            const int v = a.order[i];
            if (b.depth[v] <= 0) continue;
            ++shared;
            out << "Shared ID " << graph->nodeAt(v)->rec.id << " | " << graph->nodeAt(v)->rec.title << '\n';
            printPath(out, *graph, a, v, false);
            out << '\n';
            printPath(out, *graph, b, v, false);
            out << '\n';
        }
        out << shared << " shared reachable references\n";
        return console::readNumber(in, out, "0. Back to " + backLabel + ": ", 0) >= 0;
    }
}

bool Explorer::listScreen(const std::string& heading, const std::string& back,
                          const std::string& origin, ListNode* const* rows, int count,
                          const Selection& pick, bool grouped, const std::string& prompt) {
    if (pick) return console::showRows(in, out, heading, back, rows, count, pick,
                                       "Select the second paper by row number > ", grouped);
    auto open = [&](int id) { return openPaper(id, origin, console::PaperAction::details); };
    std::function<bool(int, console::PaperAction)> runAction;
    if (graph) runAction = [&](int id, console::PaperAction action) { return openPaper(id, origin, action); };
    return console::showRows(in, out, heading, back, rows, count, open, prompt, grouped, runAction);
}

bool Explorer::catalogue() {
    ListNode** rows = new ListNode*[papers.size()]{};
    ArrayCleanup releaseRows(rows);
    int count = 0;
    for (auto* node = papers.first(); node; node = node->next) rows[count++] = node;
    return listScreen("Paper catalogue", "Home", "catalogue", rows, count);
}

bool Explorer::mostCited() {
    const int n = papers.size();
    if (n == 0) {
        out << "\nNo papers available.\n0. Back to Home\n";
        return console::readNumber(in, out, "> ", 0) >= 0;
    }
    auto k = console::readNumber(in, out, "How many papers? 1-" + std::to_string(n)
                                 + ", or 0 for Back: ", n);
    if (k < 0) return false;
    if (k == 0) return true;
    ListNode** rows = new ListNode*[k]{};
    ArrayCleanup releaseRows(rows);
    const int count = topK(ranked, n, k, rows);
    const std::string name = "Top " + std::to_string(count);
    return listScreen(name + " | Direct citations received in this dataset",
                      "Home", name, rows, count, {}, false, "Select rank: ");
}

bool Explorer::categories(const std::string& back, const Selection& pick) {
    int counts[5]{};
    for (auto* node = papers.first(); node; node = node->next) ++counts[node->rec.layer];
    return console::showCategories(in, out, back, counts, [&](int layer) {
        const std::string name = console::layerName(layer);
        ListNode** rows = new ListNode*[counts[layer]]{};
        ArrayCleanup releaseRows(rows);
        int count = 0;
        for (auto* node = papers.first(); node; node = node->next)
            if (node->rec.layer == layer) rows[count++] = node;
        sortDisplay(rows, count, [](ListNode* a, ListNode* b) {
            auto x = console::primaryTopic(a->rec), y = console::primaryTopic(b->rec);
            return x == y ? a->rec.idx < b->rec.idx : x < y;
        });
        return listScreen(name, "categories", name, rows, count, pick, true);
    });
}

int Explorer::matches(const std::string& query, ListNode** rows) const {
    int count = 0;
    for (int tier = 1; tier <= 3; ++tier)
        for (int i = 0; i < papers.size(); ++i)
            if (paperMatchTier(ranked[i]->rec, query) == tier) rows[count++] = ranked[i];
    return count;
}

bool Explorer::recovery(const std::string& term, const std::string& back,
                        const Selection& pick, bool& leaveSearch) {
    int capacity = 0;
    for (auto* p = papers.first(); p; p = p->next) {
        ++capacity;
        for (char c : p->rec.keywords) if (c == ';') ++capacity;
    }
    std::string* tags = new std::string[capacity]{};
    ArrayCleanup releaseTags(tags);
    ListNode** suggestions = new ListNode*[papers.size()]{};
    ArrayCleanup releaseSuggestions(suggestions);
    int nTags = 0, nGroups = 0;
    const std::string words = " " + normalizeTitle(term) + " ";
    auto sameGroup = [](const Record& a, const Record& b) {
        return a.layer == b.layer && console::primaryTopic(a) == console::primaryTopic(b);
    };
    for (auto* p = papers.first(); p; p = p->next) {
        std::istringstream input(p->rec.keywords);
        std::string tag;
        while (std::getline(input, tag, ';')) {
            tag = normalizeTitle(tag);
            tags[nTags++] = tag;
            if (words.find(" " + tag + " ") == std::string::npos) continue;
            int group = 0;
            while (group < nGroups && !sameGroup(p->rec, suggestions[group]->rec)) ++group;
            if (group == nGroups) suggestions[nGroups++] = p;
        }
    }
    sortDisplay(tags, nTags, [](const std::string& a, const std::string& b) { return a < b; });
    int distinct = 0;
    for (int i = 0; i < nTags; ++i) {
        if (distinct && tags[distinct - 1] == tags[i]) continue;
        if (distinct != i) tags[distinct] = tags[i];
        ++distinct;
    }
    nTags = distinct;
    ListNode** rows = new ListNode*[papers.size()]{};
    ArrayCleanup releaseRows(rows);
    auto show = [&](const std::string& heading, const std::string& caller, int count) {
        return listScreen(heading, caller, heading, rows, count, pick);
    };
    while (true) {
        out << "\nNo matches for \"" << term << "\".\n";
        for (int i = 0; i < nTags; ++i)
            if (words.find(" " + tags[i] + " ") != std::string::npos)
                out << "Recognized tag: " << tags[i] << '\n';
        if (!nGroups && nTags) {
            out << "Try:";
            for (int i = 0; i < 3 && i < nTags; ++i) out << " " << tags[i];
            out << '\n';
        }
        for (int i = 0; i < nGroups; ++i) {
            int count = 0;
            for (auto* p = papers.first(); p; p = p->next)
                if (sameGroup(p->rec, suggestions[i]->rec)) ++count;
            out << i+1 << ". View " << console::primaryTopic(suggestions[i]->rec)
                << " papers (" << count << ")\n";
        }
        out << "K. Browse available keywords\nC. Browse categories\nR. Try another search\n0. Back to "
            << back << "\n> " << std::flush;
        std::string key;
        if (!std::getline(in, key)) return false;
        key = normalizeTitle(key);
        if (key == "0") { leaveSearch = true; return true; }
        if (key == "r") return true;
        if (key == "c") {
            if (!categories("search options", pick)) return false;
        } else if (key == "k") {
            while (true) {
                out << "Available keywords\n";
                for (int i = 0; i < nTags; ++i) out << i+1 << ". " << tags[i] << '\n';
                auto choice = console::readNumber(in, out, "Keyword (0 for Back): ", nTags);
                if (choice < 0) return false;
                if (choice == 0) break;
                const auto& tag = tags[choice-1];
                int count = 0;
                for (int i = 0; i < papers.size(); ++i) {
                    auto all = ";" + normalizeTitle(ranked[i]->rec.keywords) + ";";
                    if (all.find(";" + tag + ";") != std::string::npos) rows[count++] = ranked[i];
                }
                if (!show("Keyword: " + tag, "keywords", count)) return false;
            }
        } else {
            int group = 0;
            while (group < nGroups && key != std::to_string(group + 1)) ++group;
            if (group == nGroups) { out << "Choose a listed option.\n"; continue; }
            int count = 0;
            for (auto* p = papers.first(); p; p = p->next)
                if (sameGroup(p->rec, suggestions[group]->rec)) rows[count++] = p;
            if (!show(console::primaryTopic(suggestions[group]->rec), "search options", count)) return false;
        }
    }
}

bool Explorer::search(const std::string& back, const Selection& pick) {
    if (papers.size() == 0) {
        out << "No papers to search.\n";
        return console::readNumber(in, out, "0. Back to " + back + ": ", 0) >= 0;
    }
    out << "Try: " << papers.first()->rec.title;
    if (!papers.first()->rec.keywords.empty()) out << " | " << papers.first()->rec.keywords;
    out << '\n';
    while (true) {
        out << "\nSearch by title or keyword (0 for " << back << "): " << std::flush;
        std::string term;
        if (!std::getline(in, term)) return false;
        term = console::trim(term);
        if (term == "0") return true;
        const std::string query = normalizeTitle(term);
        if (query.empty()) { out << "Enter a search term.\n"; continue; }
        ListNode** rows = new ListNode*[papers.size()]{};
        ArrayCleanup releaseRows(rows);
        const int count = matches(query, rows);
        const std::string heading = "Search results for \"" + term + "\"";
        if (count) {
            out << count << (count == 1 ? " result\n" : " results\n");
            if (!listScreen(heading, "title search", heading, rows, count, pick)) return false;
        } else {
            bool leaveSearch = false;
            if (!recovery(term, back, pick, leaveSearch)) return false;
            if (leaveSearch) return true;
        }
    }
}
void printLookup(std::ostream& out, int id, const LookupResult& hit) {
    out << "ID " << id << (hit.node ? " found" : " missing");
    if (hit.bucket >= 0) out << " | Bucket " << hit.bucket << " | chain length " << hit.chainLength
                             << " | nodes examined " << hit.examined;
    out << '\n';
}

bool Explorer::lookup() {
    while (true) {
        out << "\nAdvanced ID lookup\nEnter a paper ID or 0 for Home.\n";
        auto id = console::readNumber(in, out, "> ", std::numeric_limits<int>::max());
        if (id < 0) return false;
        if (id == 0) return true;
        const auto hit = index.lookup(id);
        printLookup(out, id, hit);
        if (hit.node && !details(hit.node->rec, "ID lookup")) return false;
    }
}

void Explorer::compareLookups() {
    auto compare = [&](int id) {
        int examined = 0;
        const ListNode* node = papers.first();
        while (node) {
            ++examined;
            if (node->rec.id == id) break;
            node = node->next;
        }
        const auto hit = index.lookup(id);
        out << "List: " << (node ? "found" : "missing") << " | nodes examined " << examined
            << " | " << (hit.node == node ? "agree" : "DISAGREE") << " | Hash: ";
        printLookup(out, id, hit);
    };
    int maxId = 0;
    int i = 0;
    for (auto* node = papers.first(); node; node = node->next, ++i) {
        if (node->rec.id > maxId) maxId = node->rec.id;
        if (i == 0 || i == papers.size() / 2 || i == papers.size()-1) compare(node->rec.id);
    }
    int missing = maxId < std::numeric_limits<int>::max() ? maxId + 1 : 1;
    while (papers.findById(missing)) {
        if (missing == std::numeric_limits<int>::max()) return;
        ++missing;
    }
    compare(missing);
}

bool Explorer::diagnostics() {
    while (true) {
        out << "\nDiagnostics\n1. Compare sample lookups\n2. Force a collision\n3. Show timings\n0. Home\n";
        auto choice = console::readNumber(in, out, "> ", 3);
        if (choice < 0) return false;
        if (choice == 0) return true;
        if (choice == 1) compareLookups();
        if (choice == 2) {
            RecordList sample;
            HashTable demo(3);
            for (int id : {11, 14, 17}) {
                auto* node = sample.insertTail({id, "Sample", 2000, 1, 0, sample.size()});
                demo.insert(id, node);
            }
            out << "Temporary table: 3 buckets. Inserted 11, 14, 17 in order.\n";
            printLookup(out, 14, demo.lookup(14));
            printLookup(out, 20, demo.lookup(20));
        }
        if (choice == 3) out << measuredTimings;
        if (console::readNumber(in, out, "0. Back to Diagnostics: ", 0) < 0) return false;
    }
}

void Explorer::home(const std::string& directory) {
    while (true) {
        out << "\nNeuroLineage | AI Paper Lineage Explorer\nDataset: " << directory
            << "\n" << papers.size() << (papers.size() == 1 ? " paper loaded | " : " papers loaded | ") << edgeCount
            << " citations within this collection\n\n1. Search by title or keyword\n"
            << "2. Browse papers by category\n3. Most cited papers (Top K)\n4. View all papers\n"
            << "5. Look up a paper by ID (advanced)\n6. Diagnostics\n0. Exit\n\n";
        auto choice = console::readNumber(in, out, "Choice [0-6]: ", 6);
        if (choice < 0) return;
        if (choice == 0) { out << "Exiting NeuroLineage.\n"; return; }
        switch (choice) {
        case 1: if (!search()) return; break;
        case 2: if (!categories("Home")) return; break;
        case 3: if (!mostCited()) return; break;
        case 4: if (!catalogue()) return; break;
        case 5: if (!lookup()) return; break;
        case 6: if (!diagnostics()) return; break;
        }
    }
}
}

void runConsole(std::istream& in, std::ostream& out, const std::string& directory,
                const RecordList& papers, const RecordIndex& index,
                const EdgePair* edges, int edgeCount, const Graph* graph) {
    Explorer(in, out, papers, index, edges, edgeCount, graph).home(directory);
}
