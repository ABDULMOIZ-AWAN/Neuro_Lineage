// Shared paper schema for all four components.
#ifndef RECORD_H
#define RECORD_H

#include <string>

struct Record {
    int id;          // unique positive integer, never reused
    std::string title;
    int year;        // first public year (preprint counts)
    int layer;       // 1..4
    int inDegree;    // counted at load time (in-dataset citations received)
    int idx;         // Dense graph index assigned as each record is accepted.
    std::string keywords{};  // exact semicolon-separated tags; empty for legacy CSVs
};

#endif
