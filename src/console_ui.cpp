// Component owner: unconfirmed (shared console presentation).
#include "console_ui.h"

#include "title_search.h"
#include <charconv>
#include <iostream>

namespace console {
std::string trim(const std::string& text) {
    const char* spaces = " \t\n\r\f\v";
    const auto start = text.find_first_not_of(spaces);
    if (start == std::string::npos) return {};
    return text.substr(start, text.find_last_not_of(spaces) - start + 1);
}

static std::optional<int> parseNumber(const std::string& line, int maximum) {
    if (line.empty() || line.front() < '0' || line.front() > '9') return std::nullopt;
    int number = 0;
    const char* end = line.data() + line.size();
    auto parsed = std::from_chars(line.data(), end, number);
    if (parsed.ec == std::errc{} && parsed.ptr == end && number <= maximum) return number;
    return std::nullopt;
}

std::optional<int> readNumber(std::istream& in, std::ostream& out,
                              const std::string& prompt, int maximum) {
    std::string line;
    while (true) {
        out << prompt << std::flush;
        if (!std::getline(in, line)) return std::nullopt;
        if (auto number = parseNumber(trim(line), maximum)) return number;
        if (maximum == 0) out << "Enter 0 to go back.\n";
        else out << "Enter a whole number from 0 to " << maximum << ".\n";
    }
}

const char* layerName(int layer) {
    switch (layer) {
    case 1: return "ML Foundations";
    case 2: return "Deep Learning";
    case 3: return "Computer Vision";
    case 4: return "AI Applications";
    default: return "Unknown layer";
    }
}

std::string primaryTopic(const Record& paper) {
    std::string tag = normalizeTitle(paper.keywords.substr(0, paper.keywords.find(';')));
    if (tag.empty()) return "Topic unavailable";
    if (paper.layer == 1 && tag == "learning") return "Statistical Learning";
    if (paper.layer == 2 && tag == "visual features") return "Neural Networks";
    if (paper.layer == 3 && tag == "vision") return "Detection";
    if (paper.layer == 3 && tag == "medical imaging" && titleMatchTier(paper.title, "segmentation"))
        return "Segmentation";
    if (paper.layer == 4 && (tag == "vehicle" || tag == "self-driving")) return "Autonomous Driving";
    if (tag == "cnn") return "CNN";
    bool capitalize = true;
    for (char& c : tag) {
        if (capitalize && c >= 'a' && c <= 'z') c += 'A' - 'a';
        capitalize = c == ' ';
    }
    return tag;
}

bool showDetails(std::istream& in, std::ostream& out, const Record& paper,
                 int directReferences, const std::string& origin,
                 const std::function<bool(int)>& action) {
    while (true) {
        out << '\n' << paper.title << " (" << paper.year << ") | Paper ID " << paper.id
            << '\n' << layerName(paper.layer) << " / " << primaryTopic(paper);
        if (!paper.keywords.empty()) out << "\nTags: " << paper.keywords;
        out << "\nDirect references: " << directReferences
            << "\nDirect citations received in this collection: " << paper.inDegree << '\n';
        if (action) out << "1. Explore references\n2. Explore citing papers\n3. Compare shared references\n";
        out << "0. Back to " << origin << '\n';
        auto choice = readNumber(in, out, "> ", action ? 3 : 0);
        if (!choice) return false;
        if (*choice == 0) return true;
        if (!action(*choice)) return false;
    }
}

bool showCategories(std::istream& in, std::ostream& out, const std::string& back,
                    const int (&counts)[5], const std::function<bool(int)>& openLayer) {
    while (true) {
        out << "\nBrowse by category\n";
        for (int layer = 1; layer <= 4; ++layer) {
            out << layer << ". " << layerName(layer) << " (" << counts[layer] << ")\n";
        }
        out << "0. Back to " << back << '\n';
        auto choice = readNumber(in, out, "> ", 4);
        if (!choice) return false;
        if (*choice == 0) return true;
        if (!openLayer(*choice)) return false;
    }
}

bool showRows(std::istream& in, std::ostream& out, const std::string& heading,
              const std::string& back, ListNode* const* rows, int count,
              const std::function<bool(int)>& openPaper, const std::string& prompt, bool grouped,
              const std::function<bool(int, PaperAction)>& runAction) {
    while (true) {
        out << '\n' << heading << '\n';
        if (count == 0) out << "No papers to display.\n";
        int groupEnd = 0;
        for (int i = 0; i < count; ++i) {
            if (grouped && i == groupEnd) {
                const auto topic = primaryTopic(rows[i]->rec);
                while (groupEnd < count && primaryTopic(rows[groupEnd]->rec) == topic) ++groupEnd;
                out << topic << " (" << groupEnd - i << ")\n";
            }
            const Record& rec = rows[i]->rec;
            out << i + 1 << ". " << rec.title << " (" << rec.year << ") | ID " << rec.id
                << " | " << layerName(rec.layer) << " | Direct citations: " << rec.inDegree << '\n';
        }
        const bool hasActions = count > 0 && runAction;
        if (hasActions) {
            out << "Enter a paper number for details, or choose an action:\n"
                << "R. View references\nC. View citing papers (direct citations first)\n"
                << "M. Compare shared references with another paper\n";
        }
        out << "0. Back to " << back << '\n';
        std::optional<int> row;
        PaperAction action = PaperAction::details;
        if (hasActions) {
            while (true) {
                out << prompt << std::flush;
                std::string key;
                if (!std::getline(in, key)) return false;
                key = trim(key);
                row = parseNumber(key, count);
                if (row) break;
                if (key == "r" || key == "R") action = PaperAction::references;
                else if (key == "c" || key == "C") action = PaperAction::citing;
                else if (key == "m" || key == "M") action = PaperAction::compare;
                else {
                    out << "Enter a listed paper number, R, C, M, or 0 for Back.\n";
                    continue;
                }
                row = readNumber(in, out, "Which paper? Enter its row number (1-" +
                                 std::to_string(count) + ", 0 to cancel): ", count);
                break;
            }
        } else {
            row = readNumber(in, out, prompt, count);
        }
        if (!row) return false;
        if (*row == 0) {
            if (action == PaperAction::details) return true;
            continue;
        }
        const int id = rows[*row - 1]->rec.id;
        if (action == PaperAction::details ? !openPaper(id) : !runAction(id, action)) return false;
    }
}
}
