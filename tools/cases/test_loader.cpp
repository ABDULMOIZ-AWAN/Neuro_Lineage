// Test responsibility: Abdul Moiz (records) and Mohammed Abdullah (validation), with shared boundary checks.
#include "fixture.h"

namespace {
const std::string header = "id,title,year,layer\n";
const std::string edgeHeader = "citing_id,cited_id\n";
struct Load {
    RecordList list;
    HashTable index{7};
    LoadStats stats{};
    int records(const fs::path& path) {
        return loadRecords(path.string(), list, &index, stats);
    }
    int edges(const fs::path& path, EdgePair* buffer, int capacity) {
        return loadEdges(path.string(), list, &index, buffer, capacity, stats);
    }
    void seed() {
        for (int i = 1; i <= 3; ++i)
            if (!index.insert(i, list.insertTail(record(i,i-1,2000+i))))
                throw std::runtime_error("seed insert failed");
    }
};
void fields(const Record& r, const Record& expected) {
    EXPECT(r.id, expected.id);
    EXPECT(r.title, expected.title);
    EXPECT(r.year, expected.year);
    EXPECT(r.layer, expected.layer);
    EXPECT(r.keywords, expected.keywords);
    EXPECT(r.idx, expected.idx);
    EXPECT(r.inDegree, 0);
}
}
int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const auto file = fs::path(argv[1]) / "test.csv";
    cases::run("Production schema", [&] {
        writeFile(file, "id,title,year,layer,keywords\n73,Tide,1997,3,sea;vision\n9,Wave,2001,2,radar\n");
        Load f;
        EXPECT(f.records(file), 2);
        auto rows = nodes(f.list);
        EXPECT(rows.size(), std::size_t(2));
        fields(rows[0]->rec, {73,"Tide",1997,3,0,0,"sea;vision"});
        fields(rows[1]->rec, {9,"Wave",2001,2,0,1,"radar"});
        EXPECT(f.stats.recordsRejected, 0);
    });
    cases::run("Legacy schema and formatting", [&] {
        writeFile(file, "\xEF\xBB\xBF" "id,title,year,layer\r\n7,\"Sea, \"\"West\"\"\",2000,1\r\n9,Final,2002,2");
        Load f;
        EXPECT(f.records(file), 2);
        auto rows = nodes(f.list);
        EXPECT(rows.size(), std::size_t(2));
        fields(rows[0]->rec, {7,"Sea, \"West\"",2000,1,0,0});
        fields(rows[1]->rec, {9,"Final",2002,2,0,1});
    });
    cases::run("Malformed records and recovery", [&] {
        writeFile(file, header + "2147483648,A,2000,1\n2,B,2000,5\n3,   ,2000,1\n4,C,2000\n5,D,2000,1,x\n9,OK,2002,2\n");
        Messages messages;
        Load f;
        EXPECT(f.records(file), 1);
        EXPECT(f.stats.recordsRejected, 5);
        EXPECT(ids(nodes(f.list)), IDs({9}));
        int line = 2;
        for (const char* reason : {"invalid paper ID","invalid layer","blank title","expected 4 fields","expected 4 fields"})
            cases::contains(messages.log.str(), file.string()+":"+std::to_string(line++)+": REJECTED: "+reason);
    });
    cases::run("Duplicate record ID", [&] {
        writeFile(file, header + "7,Original,1998,1\n7,Later,2020,4\n");
        Load f;
        Messages messages;
        EXPECT(f.records(file), 1);
        EXPECT(f.stats.recordsRejected, 1);
        EXPECT(ids(nodes(f.list)), IDs({7}));
        EXPECT(f.index.find(7), f.list.first());
        fields(f.list.first()->rec, {7,"Original",1998,1,0,0});
        cases::contains(messages.log.str(), file.string()+":3: REJECTED: duplicate paper ID 7");
    });
    cases::run("Edge validation and counting", [&] {
        writeFile(file, edgeHeader + "3,1\n99,1\n3,99\n3,1\n2,2\n1,2\n");
        Load f;
        f.seed();
        Messages messages;
        EdgePair pairs[6]{};
        EXPECT(f.edges(file,pairs,6), 2);
        EXPECT(f.stats.edgesRejected, 4);
        EXPECT(IDs({pairs[0].fromId,pairs[0].toId,pairs[1].fromId,pairs[1].toId}), IDs({3,1,1,2}));
        IDs degrees;
        for (auto* p : nodes(f.list)) degrees.push_back(p->rec.inDegree);
        EXPECT(degrees, IDs({1,1,0}));
        int line = 3;
        for (const char* reason : {"unknown citing ID 99","unknown cited ID 99","duplicate citation","self-loop"})
            cases::contains(messages.log.str(), file.string()+":"+std::to_string(line++)+": REJECTED: "+reason);
        cases::contains(messages.log.str(), file.string()+":7: WARNING: 1 -> 2");
    });
    cases::run("File and buffer boundaries", [&] {
        Load f;
        Messages messages;
        const auto missing = file.parent_path()/"absent.csv";
        EXPECT(f.records(missing), -1);
        cases::contains(messages.log.str(), missing.string()+": cannot open file");
        writeFile(file, "label,id\n");
        EXPECT(f.records(file), -1);
        cases::contains(messages.log.str(), "line 1: missing or invalid records header");
        f.seed();
        writeFile(file, edgeHeader+"3,1\n3,2\n");
        EdgePair guarded[]{{0,0},{-31,-41}};
        EXPECT(f.edges(file,guarded,1), 1);
        EXPECT(f.stats.edgesRejected, 1);
        EXPECT(IDs({guarded[0].fromId,guarded[0].toId,guarded[1].fromId,guarded[1].toId}), IDs({3,1,-31,-41}));
        cases::contains(messages.log.str(), file.string()+":3: REJECTED: edge buffer full");
        auto* target = f.list.findById(2);
        EXPECT(target != nullptr, true);
        EXPECT(target->rec.inDegree, 0);
    });
    return cases::finish();
}
