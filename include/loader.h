#ifndef LOADER_H
#define LOADER_H
// Component owner: Abdul Moiz (record loading) and Mohammed Abdullah (record and edge validation).

#include <string>
#include "linked_list.h"
#include "record_index.h"

// Counts are per invocation. Loading records resets only the record counters.
// The corresponding rule applies to edges. Row diagnostics go to stderr.
// A fatal return (-1) does not roll back writes to caller-owned objects.
// Discard the incomplete catalogue/index or edge buffer and citation counts
// before retrying. The CLI returns from main and destroys its local objects.

struct LoadStats {
    int recordsLoaded;
    int recordsRejected;
    int edgesLoaded;
    int edgesRejected;
};

struct EdgePair {
    int fromId;
    int toId;
};

// Counts nonblank CSV records after a recognized header, including rejected rows.
// Check for -1 (I/O failure, absent header or integer overflow) before allocating.
int countDataLines(const std::string& path);

// Returns accepted count, or -1 on file/header/read failure or if the supplied
// index refuses an insertion after the node has been appended. The index must
// already index the list. Otherwise pass nullptr to use findById.
// Five-column tags are stored verbatim in Record::keywords. Legacy rows leave it empty.
int loadRecords(const std::string& path, RecordList& list, RecordIndex* index, LoadStats& stats);

// Load one edge file per catalogue. Only accepted pairs occupy slots and
// increment the target's inDegree. Extra valid rows beyond capacity are rejected.
// Null out is valid at capacity zero. Fatal I/O/header/argument errors return -1.
enum class LaterYear { warn, reject };
int loadEdges(const std::string& path, RecordList& list, RecordIndex* index,
              EdgePair* out, int capacity, LoadStats& stats, LaterYear laterYear = LaterYear::warn);

#endif
