// Component owner: Abdul Moiz (record loading) and Mohammed Abdullah (record and edge validation).
#ifndef LOADER_CSV_H
#define LOADER_CSV_H

#include <fstream>
#include <string>

namespace loader_csv {
struct Row {
    std::string field[5];
    int count = 0;
    std::size_t line = 0;
    std::string error;
};

class Reader {
    std::ifstream input;
    std::size_t line = 0;
public:
    explicit Reader(const std::string& path) : input(path, std::ios::binary) {}
    bool opened() const { return input.is_open(); }
    bool failed() const { return input.bad(); }
    bool next(Row& row);
};
}
#endif
