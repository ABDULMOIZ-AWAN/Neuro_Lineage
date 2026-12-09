// Component owner: Owais bin Fahim (independent verification).
#include "fixture.h"

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const fs::path dir(argv[1]);
    auto setup = [&](const std::string& papers, const std::string& edges) {
        writeFile(dir/"records.csv","id,title,year,layer\n"+papers);
        writeFile(dir/"edges.csv","citing_id,cited_id\n"+edges);
    };
    cases::run("Required - empty dataset", [&] {
        setup("","");
        Catalogue f(dir);
        EXPECT(f.stats.recordsLoaded, 0);
        EXPECT(f.stats.edgesLoaded, 0);
        const auto text = f.console("1\n0\n4\n0\n3\n0\n0\n");
        for (auto msg : {"No papers to search","No papers to display","No papers available","Exiting NeuroLineage"})
            cases::contains(text,msg);
    });
    cases::run("Required - one record", [&] {
        setup("88,Only,2000,1\n","");
        Catalogue f(dir);
        EXPECT(f.stats.edgesLoaded, 0);
        EXPECT(ids(f.ranked()), IDs({88}));
        EXPECT(f.paper(88)->rec.inDegree, 0);
        EXPECT(Walk(*f.graph,f.paper(88)->rec.idx).visited(), IDs({88}));
    });
    cases::run("Required - duplicate ID", [&] {
        setup("7,Original,2000,1\n7,Replacement,2010,2\n","");
        Messages messages;
        Catalogue f(dir);
        EXPECT(f.stats.recordsRejected, 1);
        EXPECT(ids(nodes(f.list)), IDs({7}));
        EXPECT(f.paper(7), f.list.first());
        EXPECT(f.paper(7)->rec.title, "Original");
        cases::contains(messages.log.str(),"duplicate paper ID 7");
    });
    cases::run("Required - missing ID lookup", [&] {
        setup("7,Only,2000,1\n","");
        Catalogue f(dir);
        EXPECT(f.index.lookup(999).node, nullptr);
        const auto text = f.console("5\n999\n7\n0\n0\n0\n");
        cases::contains(text,"ID 999 missing");
        cases::contains(text.substr(text.find("ID 999 missing")),"Paper ID 7");
        cases::contains(text,"Exiting NeuroLineage");
    });
    cases::run("Required - forced collision", [] {
        RecordList list;
        HashTable index(3);
        for (int id : {11,14,17}) EXPECT(index.insert(id,list.insertTail(record(id))), true);
        int probes = 0;
        for (int id : {11,14,17,20}) {
            const auto r = index.lookup(id);
            EXPECT(r.node, list.findById(id));
            EXPECT(r.bucket, 2);
            EXPECT(r.chainLength, 3);
            EXPECT(r.examined, std::min(++probes,3));
        }
    });
    cases::run("Additional - invalid edges and continued use", [&] {
        setup("1,A,2000,1\n2,B,2000,1\n3,C,2000,1\n","3,2\n2,2\n3,2\n2,99\n2,1\n");
        Messages messages;
        Catalogue f(dir);
        EXPECT(f.stats.edgesRejected, 3);
        EXPECT(f.stats.edgesLoaded, 2);
        for (auto reason : {"self-loop","duplicate citation","unknown cited ID 99"})
            cases::contains(messages.log.str(),reason);
        EXPECT(IDs({f.paper(1)->rec.inDegree,f.paper(2)->rec.inDegree,f.paper(3)->rec.inDegree}), IDs({1,1,0}));
        EXPECT(Walk(*f.graph,f.paper(3)->rec.idx).visited(), IDs({3,2,1}));
    });
    return cases::finish();
}
