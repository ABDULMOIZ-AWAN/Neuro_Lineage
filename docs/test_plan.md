# Test plan

## 54 named scenarios and member handoff

The nine groups of six independent scenarios live in [tools/cases/](../tools/cases/). All nine course-file executables now contain checks. The Week 13 run on 7 December 2026 below records the results for each test file. The list, UI and harness file headers describe their current executable coverage. The independent smoke cases use a bounded Python subprocess launcher to supply actual exit codes, stdout and stderr to C++ assertions. Independent UI cases drive the real console loop with loaded records, hash and graph. The independent runner prints every case name, counts assertions separately, and fails for any failed case, a scenario without assertions, or a group missing any of its six cases.

**Team testing.** Abdullah Sethi (A) tested the graph, queue and traversals. Abdul Moiz (B) tested linked-list storage and CSV record loading. Mohammed Abdullah (C) tested hash lookups, collisions and loader validation. Faeza Aamir (D) tested merge sort, ranking tie-breaks and Top K. Owais bin Fahim (E) tested the required edge cases and checked all four components together on the production dataset.

<a id="six-pending-assessed-files"></a>

### Registered owners of the six former stubs

The table lists the six assessed files and the members responsible for running them. The [case matrix](#owner-case-matrix) gives each owner's six scenarios, fixtures and expected outputs. From the project root on Linux, run the command for the file you change. On Windows the shared rerun is `python -B tools/verify.py --suite assessed`.

| Registered owner | Assessed file and responsibility | Linux rerun |
|---|---|---|
| Abdullah Sethi · Graph and data | `tests/test_graph.cpp` and the fixture traversal worksheets | `make -B test_graph && ./test_graph` |
| Abdul Moiz · Storage, Mohammed Abdullah · Validation and lookup | `tests/test_loader.cpp`. Abdul Moiz covers record loading and Mohammed Abdullah covers edge validation. The independent matrix below details their assigned scenarios. | `make -B test_loader && ./test_loader` |
| Mohammed Abdullah · Validation and lookup | `tests/test_hash.cpp` | `make -B test_hash && ./test_hash` |
| Faeza Aamir · Smart feature | `tests/test_ranking.cpp` and the Top 5 worksheet for Owais bin Fahim | `make -B test_ranking && ./test_ranking` |
| Owais bin Fahim · Test and integration | `tests/test_edge_cases.cpp` | `make -B test_edge_cases && ./test_edge_cases` |
| Owais bin Fahim · Test and integration | `tests/test_integration.cpp`. Abdul Moiz and Faeza Aamir are assigned the production BFS and Top 5 worksheets, respectively. | `make -B test_integration && ./test_integration` |

**Production results.** The reference worksheets trace the BFS queue from paper 410 and tally all 82 citations across 38 papers. The reachable set, hop groups, parent path and ranked counts match the course integration test. The team reports completing the hand checks on 8 December 2026 (Week 14). The worksheet lists the assigned reviewers. [Worked CSV verification](../data/expected/hand_answers.md#production-verification)

### Results by file

On 7 December 2026 (Week 13) the default all-suite command exited 0 on Windows. The same live inputs passed the Linux sanitizer all-suite command with exit 0. Both runs reported zero failed checks. [Commands and tested input fingerprint](verification.md#current-verification)

Windows used MinGW GCC 16.2.0 with C++17, `-O2 -Wall -Wextra -Wpedantic -Werror`. Linux GCC 14.3 used the same warning flags with ASan, UBSan and leak detection. Counts are per run. The independent runner counts named cases. The course-file case counts below count distinct scenario setups in the live source; the CHECK helper reports assertions.

| File | Independent cases passed | Independent assertions passed | Course-file cases / assertions passed | Course-file responsibility and scope |
|---|---:|---:|---:|---|
| test_list.cpp | 6 | 25 | 3 / 33 | Abdul Moiz. Includes the 1,000-node growth case. |
| test_loader.cpp | 6 | 72 | 6 / 38 | Abdul Moiz records and Mohammed Abdullah validation. |
| test_hash.cpp | 6 | 49 | 6 / 53 | Mohammed Abdullah. |
| test_ranking.cpp | 6 | 43 | 6 / 40 | Faeza Aamir. |
| test_graph.cpp | 6 | 40 | 7 / 59 | Abdullah Sethi. |
| test_edge_cases.cpp | 6 | 45 | 5 / 22 | Owais bin Fahim. All five mandatory cases ran. |
| test_integration.cpp | 6 | 86 | 6 / 195 | Owais bin Fahim. Abdul Moiz is assigned the production BFS worksheet and Faeza Aamir the Top 5 worksheet. |
| test_console_ui.cpp | 6 | 78 | 16 / 57 | Owais bin Fahim. UI helper verification. |
| test_smoke.cpp | 6 | 19 | 1 / 2 | Owais bin Fahim checked the test harness. |
| **Total** | **54** | **457** | **56 / 499** | **All executables exited 0.** |

**List coverage.** The three setups cover an empty list; appending 10, 42 and 7 with metadata, order, lookup and miss checks; and T1.4. T1.4 appends IDs 1–1000, walks from head to the terminating node, checks both endpoint IDs and verifies that lookup 17 returns the address saved at insertion with ID 17 and index 16 intact. The test uses `checkSummary()` as its only exit gate.

**Course unit-test minimum.** List, hash, graph and ranking each exercise at least three scenarios. UI and the smoke harness contribute zero to the 12 component unit tests.

**Abdul Moiz and Faeza Aamir handoff.** The owner matrix below gives exact inputs and expected outputs for each member to use when writing personal tests. Abdul Moiz owns the six list cases, the four records-side loader cases and the records-file part of the boundary case. The existing course loader tests check first-record retention and continued loading on a duplicate, but lack explicit checks for five-column field values, empty legacy tags and malformed-record recovery with line diagnostics. The independent records suite covers all three. Mohammed Abdullah owns edge validation, counting and buffer protection. The course loader file keeps its unknown-endpoint and duplicate/self-loop checks in separately named edge cases.

Faeza Aamir owns the six ranking cases in the matrix. The existing course file exercises Toy6, both tie-breaks, inclusive bounds and K=0,1,N,>N. A dedicated case where a newer, more-cited paper beats an older one remains for the owner (IDs 2 then 1). The six independent ranking scenarios already exercise that distinction. The assignment table gives the Linux rerun commands; for Abdul Moiz's list run `make -B test_list && ./test_list`. Faeza Aamir's production tally and second independent check for Owais bin Fahim remain unsigned.

**Mandatory cases and integration.** The five named edge cases passed 22 assertions in Owais bin Fahim's course file. The production integration executable passed 195 assertions including all 38 address identities, the complete reach from 410, and Top 5 on the same catalogue. The reachable papers and the ordered Top 5 match the worksheet results.

**Additional regression evidence.** The checkpoint drivers report assertions without named-case totals: storage 60, hash 57, graph 48, ranking 17, ranked catalogue 47 and integration 50 (279 total). The lifetime driver adds 32. These 311 assertions are separate from the 54 named cases. The verification command also reruns the course list, UI and smoke programs; their counts appear only once in the course column. Three CLI transcripts, the dataset checker and four Python regression tests passed.

### Owner case matrix

Production means `data/records.csv` and `data/edges.csv`. Console8 means `data/fixtures/console8/`. Toy6 uses `data/fixtures/toy6_{records,edges}.csv`. Synthetic CSVs use the normal header followed by the listed rows. Unspecified synthetic graph vertices share a year; vertex indices follow the given ID order. The result column records the independent executable. The owner column identifies the members responsible for each scenario. The five **Required** rows under `test_edge_cases.cpp` are the handout's mandatory cases.

| Course file | Named scenario | Owner | Requirement, fixture input and expected result | Independent result |
|---|---|---|---|---|
| test_list.cpp | Empty list | Abdul Moiz | New list, lookup 42 → size 0, null head and miss. | Pass |
| test_list.cpp | Single insert | Abdul Moiz | Append 30 → size 1, head is returned pointer, next null. | Pass |
| test_list.cpp | Insertion order | Abdul Moiz | Append 30, 10, 20 → traverse exactly those IDs in that order, then null. | Pass |
| test_list.cpp | Lookup and pointer identity | Abdul Moiz | Insert (73, Tidal learning, 1997, layer 3, sea;vision) → lookup 73 returns same address and all four fields. | Pass |
| test_list.cpp | Missing ID | Abdul Moiz | Append 30,10,20, snapshot pointers, find 99 → null, size 3 and identical sequence of pointers and IDs. | Pass |
| test_list.cpp | Growth and lifetime | Abdul Moiz | Append IDs 1…1000 while retaining the first address → size 1000, head 1, tail 1000, lookup 1 identical. Destroy at scope exit under LSan. | Pass |
| test_loader.cpp | Production schema | Abdul Moiz | Five columns: (73,Tide,1997,3,sea;vision), (9,Wave,2001,2,radar) → both records exact, indices 0/1, zero in-degree and rejections. | Pass |
| test_loader.cpp | Legacy schema and formatting | Abdul Moiz | BOM + four-column CRLF header, 7 with quoted title `Sea, "West"`, 9 Final without terminal newline → both titles survive, tags empty, indices 0/1. | Pass |
| test_loader.cpp | Malformed records and recovery | Abdul Moiz | Four-column file, lines 2–6: ID 2147483648, layer 5, spaces-only title, short row, extra field. Line 7 valid ID 9 → only 9 stored, five rejections, each diagnostic includes path, line and reason. | Pass |
| test_loader.cpp | Duplicate record ID | Abdul Moiz | Two rows for 7, Original/1998/L1 then Later/2020/L4 → one rejection at line 3, one original node in list and index. | Pass |
| test_loader.cpp | Edge validation and counting | Mohammed Abdullah | IDs 1–3, years 2001–2003. Lines 2–7: 3→1, 99→1, 3→99, 3→1, 2→2, 1→2. Default loader accepts first/last in order, warns at line 7, rejects lines 3–6, degrees 1/1/0. | Pass |
| test_loader.cpp | File and buffer boundaries | Abdul Moiz and Mohammed Abdullah | Missing record file and header `label,id` → −1 with diagnostics. Capacity 1 for 3→1 then 3→2 → only 3→1 accepted, line 3 buffer-full, target 2 unchanged, guard (−31,−41) intact. | Pass |
| test_hash.cpp | Empty table | Mohammed Abdullah | Empty M=3, lookup 11 → size 0, null in bucket 2, length/examined 0/0. | Pass |
| test_hash.cpp | Normal hit | Mohammed Abdullah | Insert 17 into M=5 → original node, bucket 2, length/examined 1/1. | Pass |
| test_hash.cpp | Duplicate key | Mohammed Abdullah | Two different nodes with ID 11 in M=3 → second insertion false, size 1, first address retained. | Pass |
| test_hash.cpp | Forced collision | Mohammed Abdullah | M=3, append 11,14,17 → bucket 2 length 3, exact pointers after 1/2/3 probes. | Pass |
| test_hash.cpp | Miss in a populated chain | Mohammed Abdullah | Same three entries, lookup 20 → null, bucket 2, length 3, examined 3. | Pass |
| test_hash.cpp | Ownership and independent buckets | Mohammed Abdullah | M=3 with 6/7 → buckets 0/1, each length 1. Negative lookup → bucket −1, invalid bucket length 0. Destroy index, then traverse and find both original nodes. | Pass |
| test_ranking.cpp | Toy6 full result | Faeza Aamir | Load toy6 records and seven edges → full ranking 1,3,2,4,5,6. | Pass |
| test_ranking.cpp | In-degree priority | Faeza Aamir | (ID 1, 1980, count 3), (2, 2020, 4) → sorted IDs 2,1. | Pass |
| test_ranking.cpp | Both tie-breaks | Faeza Aamir | Count 2 for (8,2010), (4,2010), (9,1990) → 9,4,8. | Pass |
| test_ranking.cpp | Merge sort boundaries | Faeza Aamir | Empty range → empty, singleton [5] → [5], equal-count/year [5,1,4,2,3] → [1,2,3,4,5]. | Pass |
| test_ranking.cpp | Inclusive subrange | Faeza Aamir | Equal counts/years [9,7,2,4,1], sort inclusive indices 1…3 → [9,2,4,7,1], identical outer pointers. | Pass |
| test_ranking.cpp | Top K and shared storage | Faeza Aamir | Toy6 K=0,1,6,8,6 → lengths 0,1,6,6,6, appropriate prefix of the six original ranked pointers. Sentinel, list order, metadata and degrees survive. | Pass |
| test_graph.cpp | Outgoing BFS on a chain | Abdullah Sethi | IDs 90→701→12 assigned indices 0,1,2 → visits in that order, depths 0/1/2, parents −1/0/1, path 90→701→12. | Pass |
| test_graph.cpp | Incoming BFS | Abdullah Sethi | 90→701→12 and 40→12. Incoming from 12 → 12,40,701,90 at depths 0,1,1,2. | Pass |
| test_graph.cpp | Diamond and direct shortcut | Abdullah Sethi | 90→70/20, both →88, 88→99 and 90→99. In original and reversed edge order expect 90→20→88 at depth 2, 90→99 at depth 1. | Pass |
| test_graph.cpp | DFS and cycle safety | Abdullah Sethi | 90→70/20, 20→70, 70→90 → DFS IDs 90,20,70 exactly once. BFS reaches the same three. | Pass |
| test_graph.cpp | Empty isolated and invalid start | Abdullah Sethi | Empty graph start 0 → BFS/DFS 0. With 90→70 and isolated 20, query 90 then 20 then invalid −1 then 20 → two visits, singleton, empty, singleton with fresh depths −1/−1/0. | Pass |
| test_graph.cpp | Queue wraparound | Abdullah Sethi | Capacity 3 → empty pop false, push 10/20/30, push 40 false, pop 10, push 40, drain 20/30/40 then empty. | Pass |
| test_edge_cases.cpp | Required - empty dataset | Owais bin Fahim | Header-only CSVs → 0/0. Search, catalogue and Top K each show their empty state and return Home. | Pass |
| test_edge_cases.cpp | Required - one record | Owais bin Fahim | Single 88, no edges → ranks first with zero in-degree, BFS visits only 88. | Pass |
| test_edge_cases.cpp | Required - duplicate ID | Owais bin Fahim | ID 7 Original and 7 Replacement → one rejection, one original indexed node. | Pass |
| test_edge_cases.cpp | Required - missing ID lookup | Owais bin Fahim | Catalogue with ID 7 → 999 missing, then lookup 7 in the same console session and exit normally. | Pass |
| test_edge_cases.cpp | Required - forced collision | Owais bin Fahim | Three buckets, 11/14/17 → three original pointers from bucket 2, 1/2/3 probes. Absent 20 exhausts the same three entries. | Pass |
| test_edge_cases.cpp | Additional - invalid edges and continued use | Owais bin Fahim | Same-year 1/2/3. Rows 3→2, 2→2, 3→2, 2→99, 2→1 → three rejections, two accepted, degrees 1/1/0, BFS 3→2→1. | Pass |
| test_integration.cpp | Production import | Owais bin Fahim, Abdul Moiz and Mohammed Abdullah | Frozen pair → 38 accepted, 82 accepted, zero rejected records/edges, layers 8/10/10/10. | Pass |
| test_integration.cpp | Shared identity | Owais bin Fahim and Mohammed Abdullah | Frozen pair → index size and traversal length 38. For every list node, lookup by its ID must equal its exact address. | Pass |
| test_integration.cpp | Citation counts | Owais bin Fahim and Faeza Aamir | Frozen pair → sum of in-degrees 82. IDs 103/102/208/206/305 have counts 9/8/8/6/6. | Pass |
| test_integration.cpp | Real BFS | Owais bin Fahim and Abdullah Sethi | Start 410 → hops {307,309,310}, {207,208}, {102,103} only. Parent path to 102 is 410→307→208→102. Verify each pair in the accepted edges. | Pass |
| test_integration.cpp | Real Top 5 | Owais bin Fahim and Faeza Aamir | Frozen pair → Top 5 IDs 103,102,208,206,305, counts 9/8/8/6/6. Each selected pointer equals its index entry. Original list order survives. | Pass |
| test_integration.cpp | Cross-feature query | Owais bin Fahim and Abdullah Sethi | Console8 41 vs 43 → intersection {11,21}. Paths 41→21, 43→32→21, and each appends →11 for the other destination. Check hops, accepted edges and shared graph/list/index addresses. | Pass |
| test_console_ui.cpp | Search | Owais bin Fahim and Faeza Aamir | Console8 search OBJECT DETECTION → 31 before 41. Keyword vehicle → 41,42. Miss automatic vehicle cleaner → vehicle suggestion, keywords/categories/retry. | Pass |
| test_console_ui.cpp | Browse and catalogue | Owais bin Fahim and Faeza Aamir | Console8 layers 2/1/2/3. Applications → Autonomous Driving (41,42) then Medical Imaging (43). Select row 3 and Back. Catalogue row 8 opens 43 and returns to row 8. | Pass |
| test_console_ui.cpp | Top K | Owais bin Fahim and Faeza Aamir | Production K=39 → range prompt, K=2 → 103,102, select rank 2 → paper 102, Back restores both ranks. | Pass |
| test_console_ui.cpp | Advanced lookup and diagnostics | Owais bin Fahim and Mohammed Abdullah | Console8 lookup 999 → bucket 90, 0/0. ID 41 → bucket 41, 1/1. Back restores prompt. Diagnostics → list/hash agree, 14 hit after 2, 20 misses after 3, recorded timing table displayed. | Pass |
| test_console_ui.cpp | Paper actions | Owais bin Fahim and Abdullah Sethi | Console8 41 References → direct 21/31 and indirect 11. Citing 41 → none. Compare 41/43 → shared 21/11 with both routes. Citing 21 → two layers, five results. | Pass |
| test_console_ui.cpp | Input and exit | Owais bin Fahim | Blank, 2abc, 2147483648, 7 at Home → four reprompts. Catalogue → paper 41 → Compare → search medical imaging, then EOF at rows 32/43 → return cleanly without another Home; outer timeout 90 s. | Pass |
| test_smoke.cpp | Default launch | Owais bin Fahim | Run with no args in project root, stdin EOF → 38 papers, 82 citations, Home menu, exit 0. | Pass |
| test_smoke.cpp | Explicit fixture directory | Owais bin Fahim | Pass absolute console8 directory, stdin EOF → 8 papers, 8 citations, exit 0. | Pass |
| test_smoke.cpp | Immediate exit | Owais bin Fahim | Default production, input 0 → exit message, exit 0. | Pass |
| test_smoke.cpp | Missing records file | Owais bin Fahim | Temporary directory containing only edges.csv → records.csv cannot-open diagnostic, no Home, exit 1. | Pass |
| test_smoke.cpp | Missing edges file | Owais bin Fahim | Temporary directory containing only records.csv → edges.csv cannot-open diagnostic, no Home, exit 1. | Pass |
| test_smoke.cpp | Too many arguments | Owais bin Fahim | Pass two directory arguments → usage on stderr, empty stdout, exit 1. | Pass |

### Reproduce

Run from the live project root. Each command below exited 0 on 7 December 2026 (Week 13). The first two use separate fresh Windows GCC builds with C++17, warnings enabled and warnings treated as errors.

```powershell
python -B tools/verify.py --suite assessed
python -B tools/verify.py --suite verification
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -w /work gcc:14-bookworm python3 -B tools/verify.py --sanitize
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -e ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 -e UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 gcc:14-bookworm sh -c 'cp -r /work /tmp/project && cd /tmp/project && make -B -j2 test_list test_loader test_ranking && ./test_list && ./test_loader && ./test_ranking'
```

The assessed command ran the nine course files. The independent command ran the 54 named cases and the supplemental checks listed above. The combined Linux sanitizer run repeated both groups with leak detection and reported zero findings. Paths included list growth and destruction, the partial load after index refusal, malformed CSV recovery, both schemas, repeated Top K, UI navigation and fatal CLI exit after a missing edges file. The three targeted Makefile executables each exited 0 (list 3 cases / 33 assertions, loader 6 / 38, ranking 6 / 40). The loader printed the expected duplicate-ID diagnostic for line 4 of `bad_dup.csv`.

On supported Linux, `make named-cases` runs only the 54 independent cases. The normal `make tests` includes these cases and retains the separate zero-check gate for the course files. For all independent cases plus the earlier drivers use `python3 -B tools/verify.py --suite verification --sanitize`. The dataset commands within that runner are `python3 -B tools/check_dataset.py data/records.csv data/edges.csv` and `python3 -B -m unittest discover -s tests -p test_dataset_checker.py -v`.

Historical Week 13 Make run on 6 December 2026 in a disposable project copy:

```powershell
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -e ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 -e UBSAN_OPTIONS=halt_on_error=1 gcc:14-bookworm sh -c 'cp -r /work /tmp/project && cd /tmp/project && make -j2 tests'
```

On the earlier revision, Make compiled all nine course targets. Its independent prerequisite passed all 54 cases. Course smoke passed 2 assertions and list passed 28, then Make stopped at hash with `passed 0, failed 0` and `[Makefile:28: tests] Error 1`. The combined portable run above executed the remaining course targets individually. Two isolated harness probes also returned exit 1 as intended: one registered zero cases, the other reported a named mismatch with expected 3 and observed 2.

## Historical verification, 6 December 2026 (Week 13)

The [final evidence and checklist](verification.md) maps the four components, five edge cases and real-data integration test to actual runs and member evidence. It records the earlier run. Use the results at the top of this plan for the current checkout. The [report](report.md) records the measured timings and Linux sanitizer outcome.

## Checkpoint history and integration contracts

The production build integrates storage, loading, ranking, the hash, the graph and its queue. The independent drivers in `tools/` check how the components work together. The course tests for each component are listed above.

For Abdul Moiz's storage tests, exercise these public methods and invariants:

- `RecordList::RecordList()`, `ListNode* RecordList::first() const` and `int RecordList::size() const` on an empty list should give a null head and zero count.
- `ListNode* RecordList::insertTail(const Record& r)` appends without traversing, returns the stored node and preserves earlier addresses. After 1,000 insertions expect the first node at the head, the last returned node at position 1,000 with null next, and size 1,000.
- `ListNode* RecordList::findById(int id) const` returns the identical stored pointer on a hit and null on a miss. Use non-contiguous IDs and look for head, interior, tail and missing IDs.
- `RecordList::~RecordList()` deletes each owned node once. Exercise empty and populated scope exit under a supported memory checker.

For the loader tests shared by Abdul Moiz and Mohammed Abdullah, use the exact declarations in include/loader.h. `loadRecords` keeps the first valid ID, assigns dense indices in acceptance order and starts in-degree at zero. Four-column rows have empty tags. Five-column tags retain their original case and delimiters. `countDataLines` supplies edge capacity. `loadEdges` writes accepted citing/cited ID pairs in input order and increments only the target. Exercise missing files, invalid headers, quoted commas, BOM/CRLF, extra/missing fields, bad numbers, repeated IDs/edges, unknown endpoints, self-loops, and undersized buffers. On the production pair expect 38 records, 82 edges, zero rejections and in-degree sum 82.

`data/fixtures/console8/` contains the fictional walkthrough dataset. Expected Top K IDs are 21, 31, 11, 12, 32, 41, 42, 43; 41 and 43 share references 21 and 11. The topic headings from the walkthrough require a separately agreed mapping because the CSV has no topic field. Independently check the expected answers before relying on them.

The walkthrough specifies ascending paper-ID neighbours. Historical and current toy6 orders are distinguished in data/expected/hand_answers.md.

Every member writes the unit tests for their own code. Tests use the CHECK macro in include/check.h.
Run the full suite under the sanitizer build (make fresh) at every checkpoint.

## Historical unit-test checkpoint and planned cases

Track B verification on 6 December 2026 (Week 13) used the commands under the storage and Track B sections of the README. The list passed 28 checks, storage passed 56, the ranking interface passed 17, and the loaded-catalogue plus console driver passed 47. The Python production checker and its four regression tests passed. The existing UI suite passed 57 checks. Running from the project directory, the additional commands were:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_console_ui.cpp src/console_ui.cpp src/title_search.cpp -o checkpoint_ui.exe
.\checkpoint_ui.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -O2 src/main.cpp src/console.cpp src/console_ui.cpp src/title_search.cpp src/linked_list.cpp src/hash_table.cpp src/int_queue.cpp src/graph.cpp src/ranking.cpp src/loader.cpp src/loader_csv.cpp -o checkpoint_app.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -g '-fsanitize=address,undefined' tools/check_ranking.cpp src/ranking.cpp src/linked_list.cpp -o checkpoint_rank_san.exe
```

The application link failed on the missing HashTable constructor and destructor. The sanitizer link failed on missing libasan and libubsan. The ranking driver built with debug symbols ran the production console loop using the scan lookup in the verifier. Two earlier integration build attempts without debug symbols left no runnable executable.

| Id | Group | Test | Expected |
|---|---|---|---|
| T1.1 | List | insert 6 toy records, traverse | order 1..6 as inserted, size 6 |
| T1.2 | List | findById(3) | title of id 3 |
| T1.3 | List | findById(99) | null |
| T1.4 | List | insert 1,000 records | size 1000, head and tail hold the first and last records |
| T2.1 | Hash | insert and find all 6 ids | every find returns the matching list node pointer |
| T2.2 | Hash | insert an existing id | returns false, count unchanged |
| T2.3 | Hash | table size 1, insert 2 ids | both in bucket 0, bucketLength 2, both found |
| T2.4 | Hash | find a missing id | null |
| T3.1 | Graph | BFS ancestry from 6 | 6, 5, 3, 4, 1, 2 with depth 3 |
| T3.2 | Graph | BFS descendants from 1 | 1, 2, 3, 4, 5, 6 |
| T3.3 | Graph | cycle file, BFS and DFS from 1 | terminates, 1, 2, 3 |
| T3.4 | Graph | BFS from the isolated paper | visits only itself |
| T4.1 | Ranking | rank the toy fixture | 1, 3, 2, 4, 5, 6 |
| T4.2 | Ranking | two papers with equal in-degree | earlier year first, then smaller id |
| T4.3 | Ranking | topK with K larger than n | returns n results |
| T4.4 | Ranking | sort an empty array | no crash, zero results |
| L1-L4 | Loader (separate group) | bad_dup, bad_edge, duplicate edge, self-loop | each rejected and reported; the other lines load |

## The five required edge cases
1. Empty dataset: loads, menu works, queries report that no data exists.
2. Single record: ranking and BFS return that one record.
3. Duplicate-id insert attempt: rejected and reported.
4. Lookup of an id that does not exist: not found, no crash.
5. Forced hash collision: table size 1 or 2, collision shown handled correctly with bucketLength.

## Integration test (at least one)
1. Load the real dataset.
2. For every node in the list, hash.find(id) returns the same node pointer.
3. BFS from a chosen paper matches the hand-computed reachable set in data/expected/hand_answers.md.
4. The top-5 ranking matches the hand-computed answer on the same dataset.

## Definition of done for a test file
It contains real CHECKs, it has no TODO left, and "passed N" is greater than 0 in the make tests output.

## Historical hash and graph verification

Run from the project directory in PowerShell. The verification drivers and scripts exercise the production code separately from assessed member tests. The final command probes sanitizer support.

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude src/main.cpp src/console.cpp src/console_ui.cpp src/title_search.cpp src/linked_list.cpp src/hash_table.cpp src/int_queue.cpp src/graph.cpp src/ranking.cpp src/loader.cpp src/loader_csv.cpp -o nl_check.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude tools/check_hash.cpp src/linked_list.cpp src/hash_table.cpp src/loader.cpp src/loader_csv.cpp -o verify_hash.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude tools/check_graph.cpp src/graph.cpp src/int_queue.cpp src/linked_list.cpp -o verify_graph.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude tools/check_ranked_catalogue.cpp src/console.cpp src/console_ui.cpp src/title_search.cpp src/linked_list.cpp src/hash_table.cpp src/ranking.cpp src/loader.cpp src/loader_csv.cpp src/graph.cpp src/int_queue.cpp -o verify_ranked.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_list.cpp src/linked_list.cpp -o verify_list.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude tools/check_storage.cpp src/linked_list.cpp src/loader.cpp src/loader_csv.cpp -o verify_storage.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude tools/check_ranking.cpp src/ranking.cpp src/linked_list.cpp -o verify_ranking.exe
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_console_ui.cpp src/console_ui.cpp src/title_search.cpp -o verify_ui.exe
.\verify_hash.exe
.\verify_graph.exe
.\verify_ranked.exe
.\verify_list.exe
.\verify_storage.exe verify_storage_scratch
.\verify_ranking.exe
.\verify_ui.exe
python -B tools/check_hash_console.py .\nl_check.exe
python -B tools/check_graph_console.py .\nl_check.exe
python -B tools/check_dataset.py data/records.csv data/edges.csv
python -B -m unittest discover -s tests -p test_dataset_checker.py -v
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude '-fsanitize=address,undefined' tools/check_hash.cpp src/linked_list.cpp src/hash_table.cpp src/loader.cpp src/loader_csv.cpp -o verify_hash_san.exe
```

The normal application accepted 38 papers and 82 edges with zero rejections. Hash verification passed 57 checks, including pointer identity for every record and sum of in-degrees 82. Graph and queue verification passed 48 checks. Both normal-executable transcript scripts passed. List, storage, ranking, loaded catalogue and console helpers passed 28, 56, 17, 47 and 57 checks respectively. The production dataset checker and four Python regressions passed. The banned-container scan found no matches in src/ and include/. The MinGW sanitizer link failed on missing libasan and libubsan. Sanitizer and leak coverage and the optimized timing experiment are pending.
