// Component owner: Owais bin Fahim (independent verification).
// Independent lifetime check over one catalogue and one console session.
#include "fixture.h"

int main() {
    Catalogue f("data/fixtures/console8");
    const auto original = nodes(f.list);
    std::string keys;
    for (int start : {41, 43, 41}) {
        const int count = start == 41 ? 4 : 5;
        auto* p = f.paper(start);
        CHECK(Walk(*f.graph, p->rec.idx).order.size() == static_cast<std::size_t>(count));
        IDs order(f.graph->size());
        CHECK(f.graph->dfs(p->rec.idx, false, order.data()) == count);
        keys += "3\n2\n0\n5\n41\n3\n2\n4\n3\n0\n0\n0\n";
    }
    const auto transcript = f.console(keys + "0\n");
    std::size_t position = 0;
    for (int pass = 0; pass < 3; ++pass) {
        for (const char* marker : {"Top 2 |", "ID 41 found", "2 shared reachable references"}) {
            position = transcript.find(marker, position);
            CHECK(position != std::string::npos);
            if (position == std::string::npos) return checkSummary();
            ++position;
        }
    }
    CHECK(nodes(f.list) == original);
    for (std::size_t i = 0; i < original.size(); ++i) {
        auto* p = original[i];
        CHECK(f.index.find(p->rec.id) == p && f.graph->nodeAt(p->rec.idx) == p);
        CHECK(p->next == (i+1 < original.size() ? original[i+1] : nullptr));
    }
    return checkSummary();
}
