# NeuroLineage design report

**CS-250 · Domain B · Track B · 7 December 2026**

The console uses one linked-list catalogue for loading, lookup, traversal and ranking. The production run accepted all 38 papers and 82 citations with zero rejected rows. The independent integration executable checked every hash-to-list pointer, the outgoing reach of paper 410 and the Top 5 on that same in-memory collection.

## Scope and limitations

Citations count only inside this curated collection. Coverage of the literature is incomplete, and an application benchmark alone cannot establish deployment. Topics are presentation labels derived from the first tag and the walkthrough vocabulary. Legacy records without tags show “Topic unavailable.” The source workbook labels 82 edges verified. The project's human PDF spot-check log is blank. The member-written test and authorship requirements are still open.

## Dataset and input

The two frozen CSVs preserve workbook order. The four layers contain 8 ML foundations papers, 10 deep learning papers, 10 computer vision papers and 10 applications. The application tags group into Autonomous Driving (4), Robotics (3), Energy (2) and Medical Imaging (1). The frozen sample is uneven across sectors. Bibliography URLs, reference locators and audit qualifications are described in [the source log](../data/SOURCES.md).

The loader stores accepted positive IDs and assigns a dense graph index. Duplicate IDs, unknown endpoints, duplicate edges and self-citations are reported with a source line. The normal CLI also rejects an edge to a later-year paper as specified on walkthrough p. 12. The lower-level loader retains its checkpoint warning mode for existing callers. Same-year cycles terminate under the visited rule.

Each record stores the paper ID, title, year and layer, plus the in-degree and dense index used by the algorithms. The trailing default-initialized `keywords{}` string was added after kickoff for search and browse. The legacy four-column header leaves tags empty. The fifth column in the production schema preserves the semicolon-delimited tags. The attribution log identifies the addition, but no team agreement or schema commit was available in this checkout.

Duplicate records are recoverable. For example, `data/fixtures/bad_dup.csv:4` repeats ID 2. The loader retains “Toy Paper 2”, reports one rejection and loads ID 3 on the next line. A fatal return of −1 has a different contract. Earlier writes remain in caller-owned objects. If index insertion fails after append, the list can even contain a node absent from the index. An edge read failure can leave written pairs and incremented in-degrees. Discard the partial load before retrying. The CLI exits on these errors and its local owners release their resources.

## Citation example

```mermaid
flowchart LR
    p410["410 · SegMarsViT"] -->|cites| p307["307 · Pyramid Scene Parsing"]
    p307 -->|cites| p208["208 · Batch Normalization"]
    p208 -->|cites| p102["102 · Adaptive Subgradient Methods"]
```

From paper 410, References prints `410 -> 307 -> 208 -> 102` at hop 3. From 307, Citing Papers includes 410 at hop 1. The demo follows these same edges. [Live demo and viva script](demo.md)

## Component design and trade-offs

- **Storage.** `RecordList` owns its nodes and disables copying. Tail insertion performs constant pointer work plus the cost of copying the title and keywords. Head, tail and count preserve insertion order and make size constant-time. A scan finds the head in Θ(1) and the tail or a missing ID in Θ(N). Destruction follows the next link and deletes each of N nodes iteratively. The list must outlive the borrowing hash index, graph and ranked view. A growable array improves scan locality but can move records on growth.
- **Lookup.** Separate chaining gives expected O(1 + N/M) search and duplicate-checked insert with M reasonably distributed buckets. A single crowded bucket costs Θ(N). Entries add an allocation and link per paper. Open addressing improves locality but needs spare capacity. A production index with 101 buckets holds 38 stable node pointers.
- **Reachability.** The graph keeps outgoing and incoming lists in paper-ID order. BFS records depth and one shortest-path parent. DFS marks a node before recursion. Each walk initializes N slots and scans the reached edges, O(N + E) worst case with O(N) working memory. Sorted insertion scans two neighbour lists. An adjacency matrix gives constant-time edge checks but requires Θ(N²) storage. Incoming lists double the edge entries and make reverse queries direct.
- **Ranking.** After `loadEdges` finalizes in-degrees, the console constructs an `Explorer`. Its constructor calls `buildRanking` once to gather the original node pointers and sort the inclusive range [0,N−1] by descending in-degree, ascending year, then ascending ID. Merge sort uses Θ(N log N) time, Θ(N) temporary pointer storage and O(log N) call depth. Scratch is freed after sorting. The Θ(N) ranked view lives for the session. Menu 3 calls `topK` on that view each time. For positive K it copies min(K,N) pointers, then the console formats each requested row. The node addresses, records, links and catalogue order stay intact. A small heap uses less workspace for a one-off small K.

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

From the project root, build with `g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude src/*.cpp -o neurolineage.exe` in PowerShell. Run `python -B tools/verify.py --suite verification` for independent evidence and `python -B tools/verify.py` to include the assessed files. Benchmark reproduction and Linux sanitizer commands are linked below.

Independent C++ runs covered list order and identity, loader validation, collisions, queue wraparound, reachable sets, visited handling, tie-breaking and Top K boundaries. The combined integration driver passed 50 assertions, including all 38 pointer identities. From 410 it required exactly seven other papers, IDs 102, 103, 207, 208, 307, 309 and 310. It required Top 5 IDs 103, 102, 208, 206 and 305 with counts 9, 8, 8, 6 and 6. The independent CSV tally accounts for every citation. Among the four papers with six citations, year places 206 first, ID places 305 ahead of 307, and 309 has the latest year. The FIFO trace reaches 208 before 207 and assigns 208 as the parent of 102. These results agree with the course integration executable, which passed 195 assertions on one load. The team reports completing its hand checks by 8 December 2026. The second independent production worksheets are not attached. [Worked CSV verification](../data/expected/hand_answers.md#production-verification)

The registered-owner closeout added 32 independent lifetime assertions beyond the 54 named cases (457 assertions). Repeated ranking, traversal, comparison and indexed lookup preserved all eight console8 addresses and links. The fatal missing-edges path ran after loading eight records.

Both production and console8 exercised all six options on the normal CLI. Checks covered search recovery, category groups, list actions and Back, both Compare pickers, nested EOF and loader rejection. On 7 December the nine course-file programs ran 56 scenarios and passed 499 assertions. The independent suite passed its 54 named cases and 457 assertions. Targeted list, loader and ranking programs passed 33, 38 and 40 assertions respectively. The independent storage driver passed 60 assertions, including a fatal index refusal after append. The full Linux ASan/UBSan rerun with leak detection exited 0 with no findings. The fresh Windows and Linux all-suite commands each exited 0. The course edge-case executable passed all five mandatory cases. [Commands and tested revision](verification.md#current-verification)

Scope, individual command results and remaining member work are in the [current test plan](test_plan.md). The [B and D rehearsal](demo.md) follows the same functions and production Top 5.

## Attribution and individual contributions

The team completed the four project components. All nine course test executables passed, including the production integration test. The project began with supplied interfaces for the linked list, hash index, graph and ranker. Individual lab sources and any reused teammate code still need to be identified for the report. [Test results](test_plan.md#results-by-file) | [Implementation and test credits](attribution.md)

### File ownership

The team confirmed the following role split on 8 December 2026. Abdul Moiz owns storage, Mohammed Abdullah owns validation and lookup, Abdullah Sethi owns the graph and traversals, Faeza Aamir owns ranking, and Owais bin Fahim owns testing and integration. The production worksheets record the calculation and reviewer assignments and the results of the dated cross-check. [Production cross-check](../data/expected/hand_answers.md#production-cross-check-8-december-2026)

The labels below identify component responsibility. Each filename pair gives the header and its implementation where both exist. The assessed unit tests belong to the corresponding component owner. The independent verification files fall under testing and integration. The case matrix records individual feature reviewers. [Test plan](test_plan.md#owner-case-matrix)

| Component owner | Files and scope |
|---|---|
| Abdul Moiz | `include/linked_list.h`, `src/linked_list.cpp`, `tests/test_list.cpp`. Storage and record loading in the shared loader files below. |
| Mohammed Abdullah | `include/hash_table.h`, `src/hash_table.cpp`, `include/record_index.h`, `tests/test_hash.cpp`, `timing/timing.cpp`, `include/timing_snapshot.h`. Lookup, diagnostics and hash/list timing. Record and edge validation in the shared loader. |
| Abdul Moiz and Mohammed Abdullah | `include/loader.h`, `src/loader.cpp`, `src/loader_csv.h`, `src/loader_csv.cpp`, `tests/test_loader.cpp`. Abdul Moiz handles record loading. Mohammed Abdullah handles record and edge validation. Both paths use the CSV reader. |
| Abdullah Sethi | `include/graph.h`, `src/graph.cpp`, `include/int_queue.h`, `src/int_queue.cpp`, `tests/test_graph.cpp`. Graph storage and traversals. |
| Faeza Aamir | `include/ranking.h`, `src/ranking.cpp`, `tests/test_ranking.cpp`. Merge sort and Top K. |
| Owais bin Fahim | `src/main.cpp`, `include/console.h`, `src/console.cpp` for integration. In `src/console.cpp`, Mohammed Abdullah covers lookup and diagnostics, Abdullah Sethi traversal and Faeza Aamir Top K. |
| Owais bin Fahim | `include/check.h`, `tests/test_{edge_cases,integration,console_ui,smoke}.cpp`, `tests/test_dataset_checker.py`, `tools/verify.py`, every `tools/check_*.cpp` and `tools/check_*.py`, and all sources and headers under `tools/cases/`. Testing and integration, including independent checks. |
| Individual owner unconfirmed | `include/record.h` is the shared team schema. The agreed split does not assign the generic presentation helpers `include/console_ui.h`, `src/console_ui.cpp`, the text-matching helpers `include/title_search.h`, `src/title_search.cpp`, or the proposed, unimplemented preparation script `tools/build_dataset.py` to an individual. |

**Owner labels before this review.** Six headers already named a component owner: `linked_list.h`, `loader.h`, `hash_table.h`, `graph.h`, `int_queue.h` and `ranking.h` in `include/`. All nine `tests/*.cpp` named the responsible person under the earlier label “Responsible member.” The names agreed with the supplied split. The loader wording needed the validation boundary made explicit. Every other source, header and Python file in the table lacked a named owner label. The table and comments now use “Component owner” and flag unconfirmed assignments.

### Individual contribution statements

The following drafts reflect the agreed roles. Each member still needs to confirm their personal work, lab sources and commits.

**Abdullah Sethi (CMS ID 541476) — Graphs, traversals and citation data.** My responsibility is to trace how papers cite one another. In `src/graph.cpp`, BFS follows outgoing citations to find the fewest hops to a reference, and DFS marks papers as visited so a cycle terminates. BFS uses the queue in `src/int_queue.cpp`. My part connects Mohammed’s validated citation pairs to Owais’s integration check. For paper 410, that check follows the parents back from 102 to recover the path 410 → 307 → 208 → 102. The graph unit cases and the team’s independent BFS trace fall within my role. [Member record](contributions/member_A.md)

**Abdul Moiz (CMS ID 541687) — Storage and record loading.** I’m responsible for loading accepted paper records into the linked list and keeping them in input order. In `src/loader.cpp`, `loadRecords` adds records to the store implemented in `src/linked_list.cpp`. A paper’s node keeps the same address as later papers are appended. That lets Mohammed’s index return the original node and Faeza’s ranking reorder pointers while preserving catalogue order. My test responsibilities cover the list and the record-loading side of the shared loader tests, including what happens to the first record when an ID appears twice. [Member record](contributions/member_B.md)

**Mohammed Abdullah (CMS ID 543896) — Validation, lookup and hashing.** I’m responsible for ID lookup and for validating records and citation edges. The hash table in `src/hash_table.cpp` indexes the nodes in Abdul Moiz’s list and uses separate chains when IDs share a bucket. My part of `src/loader.cpp` covers duplicate IDs and checks that both ends of a citation exist. Each accepted edge supplies Abdullah’s graph with a directed pair and adds one to the cited paper’s count for Faeza’s ranking. My scope also includes the collision cases and the hash-versus-list lookup comparison in `timing/timing.cpp`. [Member record](contributions/member_C.md)

**Faeza Aamir (CMS ID 541330) — Merge sort and Top K.** I’m responsible for the Track B ranking. In `src/ranking.cpp`, `buildRanking` collects pointers to the stored papers and merge-sorts them by citation count, then by earlier year and smaller ID. `topK` takes the requested prefix for the console. The fifth place illustrates why both tie-breaks matter: papers 305 and 307 each have six citations and the same publication year, so 305 comes first. My role includes the ranking unit cases and providing Owais with a member-checked Top 5 tally for the integration comparison. [Member record](contributions/member_D.md)

**Owais bin Fahim (CMS ID 542343) — Testing and integration.** I’m responsible for checking that all four components work on one catalogue. In `tests/test_integration.cpp`, the production test loads 38 papers and 82 citations, checks that every hash lookup returns the exact node held by the list, then checks the BFS result from 410 and the ordered Top 5 on that same load. My scope also covers `tests/test_edge_cases.cpp`, which exercises empty and single-record datasets, duplicate insertion, a missing ID and a forced collision. The report brings those results together with the team’s hand checks and the separate independent-suite results. [Member record](contributions/member_E.md)
