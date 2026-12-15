// Component owner: Abdullah Sethi.
#include "check.h"
#include "graph.h"

static void bindPapers(Graph& graph, RecordList& list) {
        std::cout << "Case: bounded FIFO wraparound\n";
        IntQueue queue(2);
        int out = 0;
        // A freed slot can be reused while the older entry stays first.
        CHECK(!queue.pop(out));
        CHECK(queue.push(10) && queue.push(20));
        CHECK(!queue.push(30));
        CHECK(queue.pop(out) && out == 10);
        CHECK(queue.push(30));
        CHECK(queue.pop(out) && out == 20);
        CHECK(queue.pop(out) && out == 30);
        CHECK(!queue.pop(out));
    }
    return checkSummary();
}
