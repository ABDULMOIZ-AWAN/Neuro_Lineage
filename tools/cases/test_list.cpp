// Component owner: Owais bin Fahim (independent verification).
#include "fixture.h"

int main() {
    cases::run("Empty list", [] {
        RecordList list;
        EXPECT(list.size(), 0);
        EXPECT(list.first(), nullptr);
        EXPECT(list.findById(42), nullptr);
    });
    cases::run("Single insert", [] {
        RecordList list;
        auto* p = list.insertTail(record(30));
        EXPECT(p != nullptr, true);
        EXPECT(list.size(), 1);
        EXPECT(list.first(), p);
        EXPECT(p->next, nullptr);
    });
    cases::run("Insertion order", [] {
        RecordList list;
        for (int id : {30,10,20}) list.insertTail(record(id));
        auto rows = nodes(list);
        EXPECT(ids(rows), IDs({30,10,20}));
        EXPECT(rows.back()->next, nullptr);
    });
    cases::run("Lookup and pointer identity", [] {
        RecordList list;
        auto* p = list.insertTail({73,"Tidal learning",1997,3,0,0,"sea;vision"});
        auto* hit = list.findById(73);
        EXPECT(hit != nullptr, true);
        EXPECT(hit, p);
        EXPECT(hit->rec.title, "Tidal learning");
        EXPECT(hit->rec.year, 1997);
        EXPECT(hit->rec.layer, 3);
        EXPECT(hit->rec.keywords, "sea;vision");
    });
    cases::run("Missing ID", [] {
        RecordList list;
        for (int id : {30,10,20}) list.insertTail(record(id));
        const auto before = nodes(list);
        EXPECT(list.findById(99), nullptr);
        EXPECT(list.size(), 3);
        EXPECT(nodes(list), before);
        EXPECT(ids(nodes(list)), IDs({30,10,20}));
    });
    cases::run("Growth and lifetime", [] {
        RecordList list;
        auto* first = list.insertTail(record(1));
        for (int i = 2; i <= 1000; ++i) list.insertTail(record(i));
        EXPECT(list.size(), 1000);
        auto rows = nodes(list);
        EXPECT(rows.size(), std::size_t(1000));
        EXPECT(rows.front()->rec.id, 1);
        EXPECT(rows.back()->rec.id, 1000);
        EXPECT(list.findById(1), first);
        EXPECT(rows.front(), first);
    });
    return cases::finish();
}
