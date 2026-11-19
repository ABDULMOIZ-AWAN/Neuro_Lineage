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
}

int countDataLines(const std::string& path) {
    Reader input(path);
    if (!input.opened()) return fail(path, "cannot open file");
    Row row;
    if (!input.next(row) || !recordHeader(row)) {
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
    (void)index;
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
        if (error.empty() && list.findById(record.id)) {
            error = "duplicate paper ID " + std::to_string(record.id);
        }
        if (!error.empty()) {
            reject(path, row, stats.recordsRejected, error);
            continue;
        }
        record.idx = list.size();
        list.insertTail(record);
        ++stats.recordsLoaded;
    }
    return input.failed() ? fail(path, "read error") : stats.recordsLoaded;
}
