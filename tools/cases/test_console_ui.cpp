// Test responsibility: Unais bin Fahim (console integration), with feature owners listed in docs/test_plan.md.
#include "fixture.h"
#include "timing_snapshot.h"

namespace {
// Compare visible words in order. Ignore spaces, tabs, line endings and alignment.
std::string words(const std::string& text) {
    std::istringstream in(text);
    std::string result, word;
    while (in >> word) result += word + ' ';
    return result;
}
void sequence(const std::string& text, std::initializer_list<std::string> fragments) {
    std::string remaining = words(text);
    for (const auto& fragment : fragments) {
        const auto needle = words(fragment);
        cases::contains(remaining,needle);
        remaining.erase(0,remaining.find(needle)+needle.size());
    }
}
}
int main() {
    cases::run("Search", [] {
        Catalogue f("data/fixtures/console8");
        const auto text = f.console("1\nOBJECT DETECTION\n0\nvehicle\n0\nautomatic vehicle cleaner\n0\n0\n");
        sequence(text,{"2 results","ID 31 |","ID 41 |","2 results","ID 41 |","ID 42 |",
                       "Recognized tag: vehicle","Autonomous Driving papers (2)","K.","C.","R."});
    });
    cases::run("Browse and catalogue", [] {
        Catalogue f("data/fixtures/console8");
        const auto text = f.console("2\n4\n3\n0\n0\n0\n4\n8\n0\n0\n0\n");
        sequence(text,{"ML Foundations (2)","Deep Learning (1)","Computer Vision (2)","AI Applications (3)",
                       "Autonomous Driving (2)","1. Road Scene Analysis","2. Lane Tracker",
                       "Medical Imaging (1)","3. Clinical Scan Analysis","Paper ID 43",
                       "Autonomous Driving (2)","1. Road Scene Analysis","2. Lane Tracker",
                       "Medical Imaging (1)","3. Clinical Scan Analysis","Paper catalogue",
                       "8. Clinical Scan Analysis","Paper ID 43","Paper catalogue","8. Clinical Scan Analysis"});
    });
    cases::run("Top K", [] {
        Catalogue f;
        const auto text = f.console("3\n39\n2\n2\n0\n0\n0\n");
        sequence(text,{"from 0 to 38.","Top 2 |","ID 103 |","ID 102 |","Paper ID 102",
                       "Back to Top 2","Top 2 |","ID 103 |","ID 102 |"});
    });
    cases::run("Advanced lookup and diagnostics", [] {
        Catalogue f("data/fixtures/console8");
        const auto text = f.console("5\n999\n41\n0\n0\n6\n1\n0\n2\n0\n3\n0\n0\n0\n");
        sequence(text,{"ID 999 missing | Bucket 90 | chain length 0 | nodes examined 0",
                       "ID 41 found | Bucket 41 | chain length 1 | nodes examined 1",
                       "Paper ID 41","Back to ID lookup","Advanced ID lookup","Diagnostics",
                       "agree | Hash:","ID 14 found | Bucket 2 | chain length 3 | nodes examined 2",
                       "ID 20 missing | Bucket 2 | chain length 3 | nodes examined 3",measuredTimings});
    });
    cases::run("Paper actions", [] {
        Catalogue f("data/fixtures/console8");
        const auto text = f.console("5\n41\n1\n0\n2\n0\n3\n2\n4\n3\n0\n0\n21\n2\n0\n0\n0\n0\n");
        sequence(text,{"References of Road Scene Analysis","Hop 1 (direct)","ID 21 |","ID 31 |",
                       "Hop 2 (indirect)","ID 11 |","No papers in this collection cite Road Scene Analysis.",
                       "Shared ID 21","41 -> 21","43 -> 32 -> 21","Shared ID 11","41 -> 21 -> 11",
                       "43 -> 32 -> 21 -> 11","2 shared reachable references","Citing papers for Visual Feature Learning",
                       "Hop 1 (direct)","Hop 2 (indirect)","5 distinct papers"});
    });
    cases::run("Input and exit", [] {
        Catalogue f("data/fixtures/console8");
        const auto text = f.console("\n2abc\n2147483648\n7\n4\n6\n3\n1\nmedical imaging\n");
        sequence(text,{"from 0 to 6.","from 0 to 6.","from 0 to 6.","from 0 to 6.","Paper catalogue",
                       "Paper ID 41","First paper: Road Scene Analysis","ID 32 |","ID 43 |"});
        EXPECT(text.find("Choice [0-6]",text.find("Paper ID 41")) == std::string::npos, true);
    });
    return cases::finish();
}
