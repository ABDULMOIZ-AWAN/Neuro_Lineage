// Component owner: Mohammed Abdullah (title and keyword matching).
#include "title_search.h"
#include <sstream>

std::string normalizeTitle(const std::string& text) {
    std::istringstream input(text);
    std::string word, result;
    while (input >> word) {
        if (!result.empty()) result += ' ';
        for (char c : word) {
            result += (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
        }
    }
    return result;
}

static std::string wordText(std::string text) {
    for (char& c : text) {
        const auto byte = static_cast<unsigned char>(c);
        if (byte < 128 && !(c >= 'a' && c <= 'z') && !(c >= '0' && c <= '9'))
            c = ' ';
    }
    return text;
}

int titleMatchTier(const std::string& title, const std::string& query) {
    if (query.empty()) return 0;
    const std::string normalized = normalizeTitle(title);
    if (normalized == query) return 1;
    if (normalized.find(query) != std::string::npos) return 2;
    const std::string words = " " + wordText(normalized) + " ";
    std::istringstream input(wordText(query));
    std::string word;
    bool hasWord = false;
    while (input >> word) {
        if (words.find(" " + word + " ") == std::string::npos) return 0;
        hasWord = true;
    }
    return hasWord ? 3 : 0;
}
