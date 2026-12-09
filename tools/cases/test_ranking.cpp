// Component owner: Owais bin Fahim (independent verification).
#include "fixture.h"
namespace {
void sort(std::vector<ListNode*>& rows, int lo, int hi) {
    std::vector<ListNode*> scratch(rows.size());
    mergeSort(rows.data(), scratch.data(), lo, hi);
}
}
int main() {
    cases::run("Toy6 full result", [] {
        Catalogue f("data/fixtures/toy6_records.csv","data/fixtures/toy6_edges.csv");
        EXPECT(ids(f.ranked()), IDs({1,3,2,4,5,6}));
    });
    cases::run("In-degree priority", [] {
        RecordList list;
        list.insertTail(record(1,0,1980,3));
        list.insertTail(record(2,1,2020,4));
        auto rows = nodes(list);
        sort(rows,0,1);
        EXPECT(ids(rows), IDs({2,1}));
    });
    cases::run("Both tie-breaks", [] {
        RecordList list;
        list.insertTail(record(8,0,2010,2));
        list.insertTail(record(4,1,2010,2));
        list.insertTail(record(9,2,1990,2));
        auto rows = nodes(list);
        sort(rows,0,2);
        EXPECT(ids(rows), IDs({9,4,8}));
    });
    cases::run("Merge sort boundaries", [] {
        RecordList list;
        std::vector<ListNode*> rows;
        sort(rows,0,-1);
        EXPECT(ids(rows), IDs{});
        rows.push_back(list.insertTail(record(5)));
        sort(rows,0,0);
        EXPECT(ids(rows), IDs({5}));
        for (int id : {1,4,2,3}) rows.push_back(list.insertTail(record(id)));
        sort(rows,0,4);
        EXPECT(ids(rows), IDs({1,2,3,4,5}));
    });
    cases::run("Inclusive subrange", [] {
        RecordList list;
        for (int id : {9,7,2,4,1}) list.insertTail(record(id));
        auto rows = nodes(list);
        const auto before = rows;
        sort(rows,1,3);
        EXPECT(ids(rows), IDs({9,2,4,7,1}));
        EXPECT(rows.front(), before.front());
        EXPECT(rows.back(), before.back());
    });
    cases::run("Top K and shared storage", [] {
        Catalogue f("data/fixtures/toy6_records.csv","data/fixtures/toy6_edges.csv");
        auto before = nodes(f.list);
        std::vector<Record> saved;
        for (auto* p : before) saved.push_back(p->rec);
        const std::vector<ListNode*> expected{f.paper(1),f.paper(3),f.paper(2),f.paper(4),f.paper(5),f.paper(6)};
        auto ranking = f.ranked();
        for (int k : {0,1,6,8,6}) {
            std::vector<ListNode*> out(7);
            const int count = std::min(k,6);
            EXPECT(topK(ranking.data(),6,k,out.data()), count);
            EXPECT(out[count], nullptr);
            out.resize(count);
            EXPECT(out, std::vector<ListNode*>(expected.begin(),expected.begin()+count));
        }
        EXPECT(nodes(f.list), before);
        for (std::size_t i = 0; i < saved.size(); ++i) {
            const auto& r = before[i]->rec;
            const auto& s = saved[i];
            EXPECT(IDs({r.id,r.year,r.layer,r.inDegree,r.idx}), IDs({s.id,s.year,s.layer,s.inDegree,s.idx}));
            EXPECT(r.title, s.title);
            EXPECT(r.keywords, s.keywords);
        }
    });
    return cases::finish();
}
