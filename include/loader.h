#ifndef LOADER_H
#define LOADER_H
// Component owner: Abdul Moiz (record loading) and Mohammed Abdullah (record and edge validation).

#include <string>
#include "linked_list.h"
#include "record_index.h"

struct LoadStats {
    int recordsLoaded;
    int recordsRejected;
    int edgesLoaded;
    int edgesRejected;
};

int countDataLines(const std::string& path);
int loadRecords(const std::string& path, RecordList& list, RecordIndex* index, LoadStats& stats);

#endif
