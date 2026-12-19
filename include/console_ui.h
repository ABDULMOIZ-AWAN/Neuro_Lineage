// Component owner: Unais bin Fahim (console integration and presentation).
#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <functional>
#include <iosfwd>
#include <string>
#include "linked_list.h"

namespace console {
enum class PaperAction { details, references, citing, compare };
std::string trim(const std::string& text);
// Returns -1 on EOF. Zero is a valid menu choice.
int readNumber(std::istream& in, std::ostream& out,
               const std::string& prompt, int maximum);
const char* layerName(int layer);

// All screens return false on EOF and true on Back.
std::string primaryTopic(const Record& paper);
bool showDetails(std::istream& in, std::ostream& out, const Record& paper,
                 int directReferences, const std::string& origin,
                 const std::function<bool(int)>& action = {});
bool showRows(std::istream& in, std::ostream& out, const std::string& heading,
              const std::string& back, ListNode* const* rows, int count,
              const std::function<bool(int)>& openPaper, const std::string& prompt = "> ",
              bool grouped = false, const std::function<bool(int, PaperAction)>& runAction = {});
bool showCategories(std::istream& in, std::ostream& out, const std::string& back,
                    const int (&counts)[5], const std::function<bool(int)>& openLayer);
}
#endif
