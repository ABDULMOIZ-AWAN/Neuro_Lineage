// Component owner: shared team schema, individual owner unconfirmed.
#ifndef RECORD_H
#define RECORD_H

#include <string>

// Shared record used by every component. FROZEN at kickoff:
// any change needs agreement from the whole team and a commit message saying so.
struct Record {
    int id;          // unique positive integer, never reused
    std::string title;
    int year;        // first public year (preprint counts)
    int layer;       // 1..4
    int inDegree;    // counted at load time (in-dataset citations received)
    int idx;         // 0..n-1, assigned after loading, used by the graph
    std::string keywords{};  // exact semicolon-separated tags; empty for legacy CSVs
};

#endif
