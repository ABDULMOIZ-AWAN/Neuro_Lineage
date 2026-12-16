// Component owner: Owais bin Fahim (console integration).
#include "console.h"
#include "console_ui.h"
#include "ranking.h"
#include "hash_table.h"
#include "graph.h"
#include "title_search.h"
#include "timing_snapshot.h"
#include <iostream>
#include <algorithm>
#include <memory>
#include <sstream>
// Stage 2: title search, category browsing, catalogue and row selection.
namespace {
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
          ranked(std::make_unique<ListNode*[]>(papers.size())), graph(graph) {
        buildRanking(papers, ranked.get());
    }

    void home(const std::string& directory);

private:
    std::istream& in;
    std::ostream& out;
    const RecordList& papers;
    const RecordIndex& index;
    const EdgePair* edges;
    int edgeCount;
    std::unique_ptr<ListNode*[]> ranked;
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

// Initial Explorer actions before Top K, diagnostics and graph integration.
// Added Explorer::mostCited (Top K) console action.
// Added lookup diagnostics and collision demonstration.
// Wired startup Graph pointer into Explorer.
