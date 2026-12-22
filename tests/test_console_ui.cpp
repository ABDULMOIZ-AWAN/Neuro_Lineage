// Component owner: Unais bin Fahim (testing and integration).
// UI verification: numeric input, title matching, selection by stable ID,
// returning to search/catalogue rows, category navigation and nested EOF.
// Full menu walkthroughs run in tools/cases/test_console_ui.cpp and the CLI drivers.

#include "check.h"
#include "console_ui.h"
#include "title_search.h"

#include <limits>
#include <sstream>

namespace {
void inputChecks() {
    for (const char* invalid : {"", "  ", "-1", "-0", "+2", "2abc", "2.0", "2 1",
                                "2147483648", "99"}) {
        std::istringstream in(std::string(invalid) + "\n \t2\r\n");
        std::ostringstream out;
        CHECK(console::readNumber(in, out, "> ", 4) == 2);
        CHECK(out.str().find("from 0 to 4") != std::string::npos);
    }
    std::istringstream ids("2147483647\n0");
    std::ostringstream out;
    CHECK(console::readNumber(ids, out, "> ", std::numeric_limits<int>::max()) == 2147483647);
    CHECK(console::readNumber(ids, out, "> ", 0) == 0);
    CHECK(console::readNumber(ids, out, "> ", 0) == -1);
}

void titleChecks() {
    const std::string query = normalizeTitle(" \tOBJECT   DeTection\r");
    CHECK(query == "object detection");
    CHECK(titleMatchTier("Object Detection", query) == 1);
    CHECK(titleMatchTier("Robust Object Detection", query) == 2);
    CHECK(titleMatchTier("Detection: One Object", query) == 3);
    CHECK(titleMatchTier("Detection for Objects", query) == 0);
    CHECK(titleMatchTier("Object Detection", "") == 0);
    CHECK(titleMatchTier("Object Detection", "vehicle") == 0);
    CHECK(titleMatchTier("Object Detection", "---") == 0);
}

// Supply only a display view. The callback observes the stable ID emitted by
// the real row screen. Hash resolution is exercised by the full console only.
void rowChecks(const std::string& heading, const std::string& back) {
    ListNode first{{73, "First result", 1999, 4, 3, 0}, nullptr};
    ListNode second{{510, "Second result", 2011, 4, 1, 1}, nullptr};
    ListNode* rows[]{&first, &second};
    std::istringstream in("3\n2\n1\n0\n0\n");
    std::ostringstream out;
    int selections = 0;
    CHECK(console::showRows(in, out, heading, back, rows, 2, [&](int id) {
        ++selections;
        CHECK(id == 510);
        return console::showDetails(in, out, second.rec, 2, heading);
    }));
    CHECK(selections == 1);
    const std::string transcript = out.str();
    const std::string screen = heading + "\n1. First result (1999)\n    | ID 73 | AI Applications | Direct citations: 3\n"
        + "2. Second result (2011)\n    | ID 510 | AI Applications | Direct citations: 1\n\n0. Back to " + back;
    const auto firstView = transcript.find(screen);
    const auto details = transcript.find("Second result (2011) | Paper ID 510");
    const auto restored = transcript.rfind(screen);
    CHECK(firstView != std::string::npos && firstView < details);
    CHECK(restored != std::string::npos && details < restored);
    CHECK(transcript.find("0. Back to " + heading, details) < restored);
    CHECK(transcript.find("Direct references: 2\nDirect citations received in this collection: 1") != std::string::npos);
}

void categoryChecks() {
    const int counts[]{0, 0, 0, 0, 1};
    ListNode paper{{87, "A selected paper", 2004, 4, 0, 0}, nullptr};
    ListNode* rows[]{&paper};
    for (bool eofInDetail : {false, true}) {
        std::istringstream in(eofInDetail ? "4\n1\n" : "1\n9\n0\n4\n1\n0\n0\n0\n");
        std::ostringstream out;
        bool back = console::showCategories(in, out, "search options", counts, [&](int layer) {
            return console::showRows(in, out, console::layerName(layer), "categories",
                                     rows, counts[layer], [&](int id) {
                CHECK(layer == 4 && id == 87);
                return console::showDetails(in, out, paper.rec, 0, "AI Applications");
            });
        });
        CHECK(back == !eofInDetail);
        const std::string transcript = out.str();
        CHECK(transcript.find("4. AI Applications (1)") != std::string::npos);
        CHECK(transcript.find("0. Back to search options") != std::string::npos);
        if (eofInDetail) {
            CHECK(transcript.find("Browse by category") == transcript.rfind("Browse by category"));
            CHECK(transcript.find("Paper ID 87") != std::string::npos);
        } else {
            CHECK(transcript.find("No papers to display.") != std::string::npos);
            CHECK(transcript.rfind("Browse by category") > transcript.find("Paper ID 87"));
        }
    }
}
}

int main() {
    inputChecks();
    titleChecks();
    rowChecks("Search results for \"Detection\"", "title search");
    rowChecks("Paper catalogue", "Home");
    categoryChecks();
    return checkSummary();
}
