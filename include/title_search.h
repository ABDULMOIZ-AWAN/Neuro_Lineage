// Component owner: Mohammed Abdullah (title and keyword matching).
#ifndef TITLE_SEARCH_H
#define TITLE_SEARCH_H
#include <string>

std::string normalizeTitle(const std::string& text);
// Pass a normalized query. 1 = exact, 2 = substring, 3 = all words, 0 = miss.
int titleMatchTier(const std::string& title, const std::string& query);
#endif
