// Component owner: Owais bin Fahim (independent verification).
#include "cases.h"
#include <filesystem>
#include <fstream>

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const std::filesystem::path scratch(argv[1]);
    auto read = [&](const std::string& name) {
        std::ifstream in(scratch/name);
        if (!in) throw std::runtime_error("missing launcher capture " + name);
        std::string content(std::istreambuf_iterator<char>(in), {});
        if (name.find(".err") != std::string::npos) {
            for (auto finding : {"AddressSanitizer", "LeakSanitizer", "runtime error:"})
                if (content.find(finding) != std::string::npos)
                    throw std::runtime_error("expected clean sanitizer output, observed " + content);
        }
        return content;
    };
    cases::run("Default launch", [&] {
        EXPECT(read("default.code"), "0");
        EXPECT(read("default.err"), "");
        cases::contains(read("default.out"),"38 papers loaded | 82 citations");
        cases::contains(read("default.out"),"Choice [0-6]");
    });
    cases::run("Explicit fixture directory", [&] {
        EXPECT(read("fixture.code"), "0");
        EXPECT(read("fixture.err"), "");
        cases::contains(read("fixture.out"),"8 papers loaded | 8 citations");
    });
    cases::run("Immediate exit", [&] {
        EXPECT(read("exit.code"), "0");
        EXPECT(read("exit.err"), "");
        cases::contains(read("exit.out"),"Exiting NeuroLineage.");
    });
    cases::run("Missing records file", [&] {
        EXPECT(read("missing_records.code"), "1");
        cases::contains(read("missing_records.err"),"records.csv: cannot open file");
        EXPECT(read("missing_records.out").find("Choice [0-6]") == std::string::npos, true);
    });
    cases::run("Missing edges file", [&] {
        EXPECT(read("missing_edges.code"), "1");
        cases::contains(read("missing_edges.err"),"edges.csv: cannot open file");
        EXPECT(read("missing_edges.out").find("Choice [0-6]") == std::string::npos, true);
    });
    cases::run("Too many arguments", [&] {
        EXPECT(read("usage.code"), "1");
        cases::contains(read("usage.err"),"Usage: neurolineage [dataset-directory]");
        EXPECT(read("usage.out"), "");
    });
    return cases::finish();
}
