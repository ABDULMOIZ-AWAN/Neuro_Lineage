// Component owner: Owais bin Fahim (console integration).
#ifndef CONSOLE_H
#define CONSOLE_H
#include <iosfwd>
#include <string>
#include "loader.h"
class Graph;

void runConsole(std::istream& in, std::ostream& out, const std::string& directory,
                const RecordList& papers, const RecordIndex& index,
                const EdgePair* edges, int edgeCount, const Graph* graph = nullptr);
#endif
