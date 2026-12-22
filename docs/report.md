# NeuroLineage design report

**Team 2 · CS-250 · Domain B · Track B · Fall 2026**

| Role | Member            | Reg. No. (CMS ID) | Responsibility                                                          |
| ---- | ----------------- | ------ | ----------------------------------------------------------------------- |
| A    | Abdullah Sethi    | 541476 | Citation data, graph, queue, BFS and DFS                                |
| B    | Abdul Moiz        | 541687 | Linked list and CSV record loading                                      |
| C    | Mohammed Abdullah | 543896 | Input validation, hash lookup, title and keyword search, lookup timings |
| D    | Faeza Aamir       | 541330 | Merge sort, ranking and Top K queries                                   |
| E    | Unais bin Fahim   | 542343 | Console integration, edge cases and integration tests                   |

We chose AI research papers because a citation gives a directed link between two records. Following those links shows which earlier papers a study builds on. Counting incoming links answers a different question about which papers the collection cites most often.

The console uses one linked-list catalogue for loading, lookup, traversal and ranking. The production run accepted all 38 papers and 82 citations with zero rejected rows. The independent integration executable checked every hash-to-list pointer, the outgoing reach of paper 410 and the Top 5 on that same in-memory collection.

## Scope and limitations

Citation counts cover only the 38 papers in this collection. The ranking cannot establish influence across the wider literature or show whether an application was deployed. Topic labels come from each paper’s first tag. The workbook marks all 82 edges as verified. The source log provides linked bibliography checks for ten of those pairs.

## Dataset and input

Abdullah Sethi, Abdul Moiz and Faeza Aamir collected the production dataset and manually verified each of its 38 papers.

The two frozen CSVs preserve workbook order. The four layers contain 8 ML foundations papers, 10 deep learning papers, 10 computer vision papers and 10 applications. The application tags group into Autonomous Driving (4), Robotics (3), Energy (2) and Medical Imaging (1). The sector target was two to three papers each. Autonomous Driving has four and Medical Imaging has one. Paper 401 has one documented citation into the core layers against a target of two. Bibliography URLs, reference locators and audit qualifications are described in [the source log](../data/SOURCES.md).

The loader stores accepted positive IDs and assigns a dense graph index. Duplicate IDs, unknown endpoints, duplicate edges and self-citations are reported with a source line. The normal CLI also rejects an edge to a later-year paper as specified on walkthrough p. 12. The lower-level loader retains its checkpoint warning mode for existing callers. Same-year cycles terminate under the visited rule.

Each record stores the paper ID, title, year and layer, plus the in-degree and dense index used by the algorithms. The trailing default-initialized `keywords{}` string was added after kickoff for search and browse. The legacy four-column header leaves tags empty. The fifth column in the production schema preserves the semicolon-delimited tags. The [attribution log](attribution.md) records the schema change.

Duplicate records are recoverable. For example, `data/fixtures/bad_dup.csv:4` repeats ID 2. The loader retains “Toy Paper 2”, reports one rejection and loads ID 3 on the next line. A fatal return of −1 has a different contract. Earlier writes remain in caller-owned objects. If index insertion fails after append, the list can even contain a node absent from the index. An edge read failure can leave written pairs and incremented in-degrees. Discard the partial load before retrying. The CLI exits on these errors and its local owners release their resources.

## Citation example

```mermaid
flowchart LR
    p410["410 · SegMarsViT"] -->|cites| p307["307 · Pyramid Scene Parsing"]
    p307 -->|cites| p208["208 · Batch Normalization"]
    p208 -->|cites| p102["102 · Adaptive Subgradient Methods"]
```

From paper 410, References prints `410 -> 307 -> 208 -> 102` at hop 3. From 307, Citing Papers includes 410 at hop 1. The demo follows these same edges. [Live console demo](demo.md)

## Component design and trade-offs

- **Storage.** `RecordList` owns its nodes and disables copying. Tail insertion performs constant pointer work plus the cost of copying the title and keywords. Head, tail and count preserve insertion order and make size constant-time. A scan finds the head in Θ(1) and the tail or a missing ID in Θ(N). Destruction follows the next link and deletes each of N nodes iteratively. The list must outlive the borrowing hash index, graph and ranked view. A growable array improves scan locality but can move records on growth.
- **Lookup.** Separate chaining gives expected O(1 + N/M) search and duplicate-checked insert with M reasonably distributed buckets. A single crowded bucket costs Θ(N). Entries add an allocation and link per paper. Open addressing improves locality but needs spare capacity. A production index with 101 buckets holds 38 stable node pointers.
- **Reachability.** The graph keeps outgoing and incoming lists in paper-ID order. BFS records depth and one shortest-path parent. DFS marks a node before recursion. Each walk initializes N slots and scans the reached edges, O(N + E) worst case with O(N) working memory. Sorted insertion scans two neighbour lists. An adjacency matrix gives constant-time edge checks but requires Θ(N²) storage. Incoming lists double the edge entries and make reverse queries direct.
- **Ranking.** After `loadEdges` finalizes in-degrees, the console constructs an `Explorer`. Its constructor calls `buildRanking` once to gather the original node pointers and sort the inclusive range [0,N−1] by descending in-degree, ascending year, then ascending ID. Merge sort uses Θ(N log N) time, Θ(N) temporary pointer storage and O(log N) call depth. Scratch is freed after sorting. The Θ(N) ranked view lives for the session. Menu 3 calls `topK` on that view each time. For positive K it copies min(K,N) pointers, then the console formats each requested row. The node addresses, records, links and catalogue order stay intact. A small heap uses less workspace for a one-off small K.

Let N denote papers, E citations, M hash buckets and S the size of a record’s title and keywords in bytes.

| Component | Time | Space | Reason |
|---|---|---|---|
| Linked list | Append Θ(1 + S), scan O(N) | Θ(N) nodes plus strings | The tail points to the insertion point. A miss visits every node. |
| Hash index | Expected O(1 + N/M), worst Θ(N) | Θ(M + N) | Uniform hashing spreads keys across M chains. Collisions can put all N keys together. |
| Graph | BFS or DFS O(N + E) | Θ(N + E) graph, O(N) traversal | Each traversal initializes N slots and scans the reached adjacency lists. |
| Merge sort | Θ(N log N) for N ≥ 2 | Θ(N) extra | Each merge level processes N pointers. The sorted view is reused for Top K. |

[Operation-level bounds and loader costs](complexity_table.md)

## Timing comparison

| Papers | Buckets | List (ns/lookup) | Hash (ns/lookup) |
|---:|---:|---:|---:|
| 100 | 50 | 73.86 | 9.14 |
| 1000 | 500 | 1452.30 | 11.74 |
| 10000 | 5000 | 23002.74 | 54.78 |
| 50000 | 25000 | 424460.70 | 71.26 |

MSYS2 GCC 16.2.0 Rev3, C++17, `-O2`, Windows x86-64, Intel Core i5-1135G7. Each value is mean wall-clock ns per lookup over five trials of 1,000 uniformly sampled present IDs. Both structures received identical precomputed batches, with alternating execution order. Timing excluded construction, generation, validation and display. With N/2 buckets the load factor stayed at two.

The list took 73.86 ns at N = 100 and 424,460.70 ns at N = 50,000. Hash time also rose, from 9.14 to 71.26 ns. The experiment supports the expected difference in growth. Constant expected chain length does not guarantee constant elapsed time as memory footprints grow. Diagnostics shows these recorded values. [Benchmark commands and method](timing_results.md)

## Verification

Follow the [build commands](../README.md#build-and-run) from the project root. Run `python -B tools/verify.py` for all tests or `python3 -B tools/verify.py --sanitize` on Linux for sanitizer checks.

The independent integration driver passed 50 assertions, including all 38 pointer identities. The course integration executable passed 195 assertions on one load. The [separate CSV check](../data/expected/hand_answers.md#automated-csv-cross-check-8-december-2026-week-14) agreed with both production answers.

- **Traversal.** From 410, BFS reaches seven other papers in queue order 307, 309, 310, 208, 207, 102, 103. It visits 208 before 207, so 208 becomes the parent of 102. The shortest path is 410 → 307 → 208 → 102. [Queue trace](../data/expected/hand_answers.md#outgoing-bfs-from-410)
- **Ranking.** The 82 citations give a Top 5 of 103 (9), 102 (8), 208 (8), 206 (6) and 305 (6). Among the four papers with six citations, 206 has the earliest year. Papers 305 and 307 share a year, so the smaller ID takes fifth place. Paper 309 is newer than both. [Citation tally](../data/expected/hand_answers.md#direct-citation-tally-and-top-5)
- **Storage.** All 33 linked-list assertions passed. After 1,000 insertions, a lookup for ID 17 returned the same node saved at insertion. [Linked-list test](../tests/test_list.cpp)

The worksheets were completed and verified by the team. The [worksheet index](verification.md#worked-examples-by-component) lists each component owner and links the five [worksheets](../data/expected/hand_answers.md#comparison-and-member-verification) for Toy6, Sample20 and the production data.

A separate lifetime test checked 32 assertions beyond the 54 named cases. Repeated ranking, traversal, comparison and indexed lookup preserved all eight node addresses and links in console8. The fatal missing-edges path ran after loading eight records.

The walkthrough exercised all six menu options on both datasets, including search recovery, navigation, comparisons and invalid inputs. All five required edge cases passed. The nine course test programs passed 499 assertions across 56 scenarios. The independent suite passed 457 assertions across 54 cases. Linux checks used ASan and UBSan with leak detection. [Verification commands](test_plan.md#reproduce)

The [test plan](test_plan.md) lists inputs and results. The [console demo](demo.md) shows traversal and the production Top 5.

## Attribution and individual contributions

All nine course test executables passed, including the production integration test. The project began with supplied interfaces for the linked list, hash index, graph and ranker. [Test results](test_plan.md#results-by-file) | [Implementation and test credits](attribution.md)

### Lab code and project adaptations

Each member adapted code from their own labs as shown below.

| Component and project owner            | Lab and topic                                                | Project files and changes                                                                                                                                                                                                                                                                                           |
| -------------------------------------- | ------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 1. Record storage / Abdul Moiz         | Lab 3, singly linked lists and value search                  | [linked_list.h](../include/linked_list.h) and [linked_list.cpp](../src/linked_list.cpp) replace integer values with paper records. `findById` searches by paper ID. A tail pointer lets [loader.cpp](../src/loader.cpp) call `insertTail` in constant time while preserving CSV order and previous node addresses. |
| 2. ID lookup / Mohammed Abdullah       | Lab 13, hashing and collision handling                       | [hash_table.h](../include/hash_table.h) and [hash_table.cpp](../src/hash_table.cpp) map IDs to existing list nodes, resolve collisions with bucket chains, reject duplicate IDs and count lookup comparisons.                                                                                                         |
| 3. Citation traversal / Abdullah Sethi | Lab 5, FIFO queues, and Lab 14, adjacency lists, BFS and DFS | [graph.cpp](../src/graph.cpp) tracks incoming and outgoing citations and records BFS distances and parents for shortest paths. [int_queue.cpp](../src/int_queue.cpp) replaces the linked printer queue with a circular array of vertex indices.                                                                       |
| 4. Ranking / Faeza Aamir               | Lab 6, recursive merge sort of student marks                 | [ranking.cpp](../src/ranking.cpp) sorts pointers to papers by descending citation count, then ascending year and ID. It returns the top K without rearranging the storage list.                                                                                                                                      |
| Integration / Unais bin Fahim          | Open-Ended Lab, Task 3, duplicate and empty-state tests.     | [test_edge_cases.cpp](../tests/test_edge_cases.cpp) checks duplicate IDs and empty catalogues. [test_integration.cpp](../tests/test_integration.cpp) checks storage, lookup, traversal and ranking on one dataset.                                                                                                    |

### AI use

The team wrote the four core components. Codex assisted with boilerplate, syntax corrections and the automated CSV check.

### File ownership

The team confirmed the following role split on 28 October 2026 (Week 8). Abdul Moiz owns storage, Mohammed Abdullah owns validation and lookup, Abdullah Sethi owns the graph and traversals, Faeza Aamir owns ranking, and Unais bin Fahim owns testing and integration.

Each component owner is responsible for the corresponding unit tests in `tests/` and independent scenarios in `tools/cases/`. The [owner matrix](test_plan.md#owner-case-matrix) identifies shared responsibilities for loading, integration and the console. Unais bin Fahim coordinates the full suite.

| Component owner                    | Files and scope                                                                                                                                                                                                                                                                                                                           |
| ---------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Abdul Moiz                         | `include/linked_list.h`, `src/linked_list.cpp`, `tests/test_list.cpp`. Storage and record loading in the shared loader files below.                                                                                                                                                                                                 |
| Mohammed Abdullah                  | `include/hash_table.h`, `src/hash_table.cpp`, `include/record_index.h`, `include/title_search.h`, `src/title_search.cpp`, `tests/test_hash.cpp`, `timing/timing.cpp`, `include/timing_snapshot.h`. Lookup, diagnostics and hash/list timing. Record and edge validation in the shared loader.                             |
| Abdul Moiz and Mohammed Abdullah   | `include/loader.h`, `src/loader.cpp`, `src/loader_csv.h`, `src/loader_csv.cpp`, `tests/test_loader.cpp`. Abdul Moiz handles record loading. Mohammed Abdullah handles record and edge validation. Both paths use the CSV reader.                                                                                                |
| Abdullah Sethi                     | `include/graph.h`, `src/graph.cpp`, `include/int_queue.h`, `src/int_queue.cpp`, `tests/test_graph.cpp`. Graph storage and traversals.                                                                                                                                                                                           |
| Faeza Aamir                        | `include/ranking.h`, `src/ranking.cpp`, `tests/test_ranking.cpp`. Merge sort and Top K.                                                                                                                                                                                                                                             |
| Unais bin Fahim                    | `src/main.cpp`, `include/console.h`, `src/console.cpp`, `include/console_ui.h`, `src/console_ui.cpp` and `include/array_cleanup.h` for integration. In `src/console.cpp`, Mohammed Abdullah covers title and keyword matching, ID lookup and diagnostics, Abdullah Sethi traversal and Faeza Aamir Top K.                   |
| Unais bin Fahim                    | `include/check.h`, `tests/test_{edge_cases,integration,console_ui,smoke}.cpp`, `tests/test_dataset_checker.py`, `tools/verify.py`, the supplemental `tools/check_*` drivers and the shared headers, launcher and lifetime checks in `tools/cases/`. Owns edge cases and smoke tests and leads integration and console checks. |
| Shared schema and supporting files | All four components use `include/record.h`. The loader reads the supplied CSV files directly.                                                                                                                                                                                         |

### Individual contribution statements

**Abdullah Sethi (CMS ID 541476) — Graphs, traversals and citation data.** My component is the citation graph. Breadth-first search records hop counts and a parent for each reachable paper. Starting from paper 410, those parents give the shortest path to paper 102 through 307 and 208. The graph tests also cover reverse traversal and a three-paper cycle. I collected and manually verified the papers in Layer 3 and Layer 4 robotics. [Member record](contributions/member_A.md)

**Abdul Moiz (CMS ID 541687) — Storage and record loading.** My component is the linked list and the record-loading side of the CSV loader. Accepted papers stay in input order, and each paper keeps its original node address as the list grows. The storage tests check that an early node keeps its address after 1,000 insertions and that loading a duplicate ID preserves the first record. I collected and manually verified the papers in Layer 1 and Layer 4 self-driving. [Member record](contributions/member_B.md)

**Mohammed Abdullah (CMS ID 543896) — Validation, lookup and hashing.** I own the hash index, CSV validation, title search and keyword matching. The search normalizes case and spacing and checks for exact titles, substrings and whole words. The index looks up the original list node by paper ID and uses separate chains for IDs that land in the same bucket. Validation rejects duplicate IDs and citations with an unknown endpoint. My test responsibilities cover these cases, and my timing comparison measures hash lookup against a scan of the same list. [Member record](contributions/member_C.md)

**Faeza Aamir (CMS ID 541330) — Merge sort and Top K.** My component is the Track B ranking and Top K query. Merge sort orders pointers to papers by citation count, then by earlier publication year and smaller ID. Papers 305 and 307 tie on count and year, so 305 takes fifth place in the production ranking. The ranking tests cover both tie-breaks and the limits on K. I collected and manually verified the papers in Layer 2 and Layer 4 energy and medical imaging. [Member record](contributions/member_D.md)

**Unais bin Fahim (CMS ID 542343) — Testing and integration.** My responsibility is testing and integration across the four components. The production integration test loads 38 papers and 82 citations, checks that all 38 indexed IDs return their original list nodes, and verifies the path from paper 410 to 102 and the ordered Top 5 on that same catalogue. My edge-case suite covers an empty dataset, a single record, a duplicate ID, a missing lookup and a forced hash collision. [Member record](contributions/member_E.md)
