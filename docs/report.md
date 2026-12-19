# NeuroLineage design report

**CS-250 · Domain B · Track B · 7 December 2026 (Week 13)**

The console uses one linked-list catalogue for loading, lookup, traversal and ranking. The production run accepted all 38 papers and 82 citations with zero rejected rows. The independent integration executable checked every hash-to-list pointer, the outgoing reach of paper 410 and the Top 5 on that same in-memory collection.

## Scope and limitations

Citations count only inside this curated collection. Coverage of the literature is incomplete, and an application benchmark alone cannot establish deployment. Topics are presentation labels derived from the first tag and the walkthrough vocabulary. Legacy records without tags show “Topic unavailable.” The source workbook labels 82 edges verified. Ten citation pairs have linked PDF reference checks in the source log. Each entry identifies the student who checked the citing bibliography.

## Dataset and input

Abdullah Sethi, Abdul Moiz and Faeza Aamir collected the production dataset and manually verified each of its 38 papers.

The two frozen CSVs preserve workbook order. The four layers contain 8 ML foundations papers, 10 deep learning papers, 10 computer vision papers and 10 applications. The application tags group into Autonomous Driving (4), Robotics (3), Energy (2) and Medical Imaging (1). The sector target was two to three papers each. Autonomous Driving has four and Medical Imaging has one. Paper 401 has one documented citation into the core layers against a target of two. Bibliography URLs, reference locators and audit qualifications are described in [the source log](../data/SOURCES.md).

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

Independent C++ runs covered list order and identity, loader validation, collisions, queue wraparound, reachable sets, visited handling, tie-breaking and Top K boundaries. The combined integration driver passed 50 assertions, including all 38 pointer identities. From 410 it required exactly seven other papers, IDs 102, 103, 207, 208, 307, 309 and 310. It required Top 5 IDs 103, 102, 208, 206 and 305 with counts 9, 8, 8, 6 and 6. The independent CSV tally accounts for every citation. Among the four papers with six citations, year places 206 first, ID places 305 ahead of 307, and 309 has the latest year. The FIFO trace reaches 208 before 207 and assigns 208 as the parent of 102. These results agree with the course integration executable, which passed 195 assertions on one load. The team reports completing its hand checks by 8 December 2026 (Week 14). The second independent production worksheets are not attached. [Worked CSV verification](../data/expected/hand_answers.md#production-verification)

The registered-owner closeout added 32 independent lifetime assertions beyond the 54 named cases (457 assertions). Repeated ranking, traversal, comparison and indexed lookup preserved all eight console8 addresses and links. The fatal missing-edges path ran after loading eight records.

Both production and console8 exercised all six options on the normal CLI. Checks covered search recovery, category groups, list actions and Back, both Compare pickers, nested EOF and loader rejection. On 7 December 2026 (Week 13), the nine course-file programs ran 56 scenarios and passed 499 assertions. The independent suite passed its 54 named cases and 457 assertions. Targeted list, loader and ranking programs passed 33, 38 and 40 assertions respectively. The independent storage driver passed 60 assertions, including a fatal index refusal after append. The full Linux ASan/UBSan rerun with leak detection exited 0 with no findings. The fresh Windows and Linux all-suite commands each exited 0. The course edge-case executable passed all five mandatory cases. [Commands and tested revision](verification.md#current-verification)

Scope, individual command results and remaining member work are in the [current test plan](test_plan.md). The [B and D rehearsal](demo.md) follows the same functions and production Top 5.

## Attribution and individual contributions
