// Component owner: Abdul Moiz (record loading) and Mohammed Abdullah (record and edge validation).
#include "loader.h"
#include "loader_csv.h"

#include <charconv>
#include <iostream>
#include <limits>

namespace {
using loader_csv::Reader;
using loader_csv::Row;

bool positive(const std::string& text, int& n) {
    const char* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, n);
    return parsed.ec == std::errc{} && parsed.ptr == end && n > 0;
}

int fail(const std::string& path, const std::string& why) {
    std::cerr << path << ": " << why << '\n';
    return -1;
}

void reject(const std::string& path, const Row& row, int& rejected, const std::string& why) {
    ++rejected;
    std::cerr << path << ':' << row.line << ": REJECTED: " << why << '\n';
}

ListNode* lookup(const RecordList& list, const RecordIndex* index, int id) {
    return index ? index->find(id) : list.findById(id);
}

bool recordHeader(const Row& r) {
    return r.error.empty() && (r.count == 4 || (r.count == 5 && r.field[4] == "keywords"))
        && r.field[0] == "id" && r.field[1] == "title" && r.field[2] == "year" && r.field[3] == "layer";
}

bool validKeywords(const std::string& keywords) {
    const std::string delimited = ";" + keywords + ";";
    std::size_t start = 0;
    for (;;) {
        const auto end = keywords.find(';', start);
        const auto tag = keywords.substr(start, end - start);
        if (tag.empty() || tag.find_first_not_of(" \t\r\n") != 0
                        || tag.find_last_not_of(" \t\r\n") != tag.size() - 1) return false;
        if (delimited.find(";" + tag + ";") != start) return false;
        if (end == std::string::npos) return true;
        start = end + 1;
    }
}

std::string parseRecord(const Row& row, int columns, Record& r) {
    if (!row.error.empty()) return row.error;
    if (row.count != columns) return "expected " + std::to_string(columns) + " fields";
    if (!positive(row.field[0], r.id)) return "invalid paper ID";
    if (row.field[1].find_first_not_of(" \t\r\n") == std::string::npos) return "blank title";
    if (!positive(row.field[2], r.year)) return "invalid year";
    if (!positive(row.field[3], r.layer) || r.layer > 4) return "invalid layer (expected 1..4)";
    if (columns == 5 && !validKeywords(row.field[4])) return "invalid semicolon-delimited keywords";
    r.title = row.field[1];
    r.keywords = row.field[4];
    return {};
}

bool edgeHeader(const Row& r) {
    return r.error.empty() && r.count == 2 && r.field[0] == "citing_id" && r.field[1] == "cited_id";
}

bool contains(const EdgePair* edges, int count, int from, int to) {
    for (int i = 0; i < count; ++i) {
        if (edges[i].fromId == from && edges[i].toId == to) return true;
    }
    return false;
}
}

int countDataLines(const std::string& path) {
    Reader input(path);
    if (!input.opened()) return fail(path, "cannot open file");
    Row row;
    if (!input.next(row) || !(edgeHeader(row) || recordHeader(row))) {
        return fail(path, "missing or invalid CSV header");
    }
    int n = 0;
    while (input.next(row)) {
        if (n == std::numeric_limits<int>::max()) return fail(path, "too many rows");
        ++n;
    }
    return input.failed() ? fail(path, "read error") : n;
}

int loadRecords(const std::string& path, RecordList& list, RecordIndex* index, LoadStats& stats) {
    stats.recordsLoaded = stats.recordsRejected = 0;
    Reader input(path);
    if (!input.opened()) return fail(path, "cannot open file");
    Row row;
    if (!input.next(row) || !recordHeader(row)) {
        return fail(path, "line " + std::to_string(row.line ? row.line : 1) + ": missing or invalid records header");
    }
    const int columns = row.count;
    while (input.next(row)) {
        Record record{};
        std::string error = parseRecord(row, columns, record);
        if (error.empty() && lookup(list, index, record.id)) {
            error = "duplicate paper ID " + std::to_string(record.id);
        }
        if (!error.empty()) {
            reject(path, row, stats.recordsRejected, error);
            continue;
        }
        record.idx = list.size();
        ListNode* node = list.insertTail(record);
        if (index && !index->insert(record.id, node)) {
            return fail(path, "index disagrees with lookup; discard incomplete catalogue");
        }
        ++stats.recordsLoaded;
    }
    return input.failed() ? fail(path, "read error") : stats.recordsLoaded;
}

int loadEdges(const std::string& path, RecordList& list, RecordIndex* index,
              EdgePair* out, int capacity, LoadStats& stats, LaterYear laterYear) {
    stats.edgesLoaded = stats.edgesRejected = 0;
    if (capacity < 0 || (capacity > 0 && !out)) return fail(path, "invalid edge buffer");
    Reader input(path);
    if (!input.opened()) return fail(path, "cannot open file");
    Row row;
    if (!input.next(row) || !edgeHeader(row)) {
        return fail(path, "line " + std::to_string(row.line ? row.line : 1) + ": missing or invalid edge header");
    }
    while (input.next(row)) {
        int from = 0, to = 0;
        std::string error = row.error;
        if (error.empty() && (row.count != 2 || !positive(row.field[0], from) || !positive(row.field[1], to))) {
            error = "expected two positive integer IDs";
        }
        if (!error.empty()) {
            reject(path, row, stats.edgesRejected, error);
            continue;
        }
        ListNode* source = lookup(list, index, from);
        ListNode* target = lookup(list, index, to);
        if (!source) error = "unknown citing ID " + std::to_string(from);
        else if (!target) error = "unknown cited ID " + std::to_string(to);
        else if (from == to) error = "self-loop";
        else if (contains(out, stats.edgesLoaded, from, to)) error = "duplicate citation";
        else if (laterYear == LaterYear::reject && source->rec.year < target->rec.year)
            error = "cited year is later than citing year";
        else if (stats.edgesLoaded == capacity) error = "edge buffer full";
        else if (target->rec.inDegree == std::numeric_limits<int>::max()) error = "in-degree overflow";
        if (!error.empty()) {
            reject(path, row, stats.edgesRejected, error);
            continue;
        }
        out[stats.edgesLoaded++] = {from, to};
        ++target->rec.inDegree;
        if (source->rec.year < target->rec.year) {
            std::cerr << path << ':' << row.line << ": WARNING: " << from << " -> " << to
                      << ": cited year is later than citing year\n";
        }
    }
    return input.failed() ? fail(path, "read error") : stats.edgesLoaded;
}
