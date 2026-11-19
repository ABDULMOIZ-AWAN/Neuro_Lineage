// Component owner: Abdul Moiz (record loading) and Mohammed Abdullah (record and edge validation).
#include "loader_csv.h"

namespace loader_csv {
namespace {
enum class State { start, plain, quoted, closed };
}

bool Reader::next(Row& row) {
    std::string part;
    row = {};
    do {
        if (!std::getline(input, part)) return false;
        ++line;
        if (line == 1 && part.compare(0, 3, "\xEF\xBB\xBF") == 0) part.erase(0, 3);
    } while (part.find_first_not_of(" \t\r") == std::string::npos);

    row.line = line;
    // If a broken quote runs into later rows, we can retry from the next
    // physical line. Valid quoted fields may contain newlines.
    const auto restart = input.eof() ? std::streampos(-1) : input.tellg();
    State state = State::start;
    row.count = 1;
    for (;;) {
        bool crlf = !input.eof() && !part.empty() && part.back() == '\r';
        if (crlf) part.pop_back();
        for (char c : part) {
            std::string& field = row.field[row.count - 1];
            if (state == State::quoted) {
                if (c == '"') state = State::closed;
                else field += c;
            } else if (c == ',') {
                if (row.count == 5) {
                    row.error = "too many fields";
                    break;
                }
                ++row.count;
                state = State::start;
            } else if (c == '"' && (state == State::closed || state == State::start)) {
                if (state == State::closed) field += '"';
                state = State::quoted;
            } else if (c == '"' || state == State::closed) {
                row.error = "invalid quoting";
                break;
            } else {
                field += c;
                state = State::plain;
            }
        }
        if (!row.error.empty() || state != State::quoted) break;
        row.field[row.count - 1] += crlf ? "\r\n" : "\n";
        if (!std::getline(input, part)) {
            row.error = "unterminated quoted field";
            break;
        }
        ++line;
    }
    if (!row.error.empty() && line > row.line && !input.bad()) {
        input.clear();
        input.seekg(restart);
        line = row.line;
    }
    return true;
}
}
