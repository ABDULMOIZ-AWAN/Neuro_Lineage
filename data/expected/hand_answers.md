# Citation traversal and ranking worksheets

**Project milestones.** The ranking feature was due at the end of Week 13 (1 December to 7 December 2026). The production integration check belongs to the Week 16 final submission (22 December to 28 December 2026). Week 1 began on 8 September 2026. [Full milestone calendar](../../README.md#team-workflow-and-milestones)

Abdullah Sethi owns graph traversals, Faeza Aamir owns ranking, and Owais bin Fahim owns the integration test. The results below are worked references from the CSVs. The [review assignments](#comparison-and-member-verification) list the person assigned to each calculation and its reviewer.

Rule: two members compute these on paper BEFORE coding, then compare. Nobody verifies their own answers.
The historical toy6 orders below assume file-order adjacency. The current walkthrough calls for ascending paper-ID neighbours.
Ranking: in-degree descending, then year ascending, then id ascending.

## toy6 (data/fixtures/toy6_*.csv)

**Traversal owner — Abdullah Sethi. Ranking component owner — Faeza Aamir. Ranking worksheet assigned to Mohammed Abdullah.**

For the citation tally, group the seven edges by target. Papers 2 and 3 cite paper 1, paper 4 cites paper 2, papers 4 and 5 cite paper 3, paper 5 cites paper 4, and paper 6 cites paper 5. No paper cites 6. Papers 1 and 3 tie at two citations, so 1 (1990) ranks ahead of 3 (1992).

The traversal orders in this historical example use file-order neighbours. The current ascending-ID results follow the example.

- In-degrees: id1 = 2, id2 = 1, id3 = 2, id4 = 1, id5 = 1, id6 = 0
- Ranking: 1, 3, 2, 4, 5, 6
- BFS ancestry from 6 (out lists): 6, 5, 4, 3, 2, 1; depths 6:0, 5:1, 4:2, 3:2, 2:3, 1:3; lineage depth 3
- BFS descendants from 1 (in lists): 1, 3, 2, 4, 5, 6
- DFS from 6 (out lists): 6, 5, 4, 2, 1, 3
- Cycle fixture: BFS or DFS from 1 returns 1, 2, 3 and terminates

Current ascending-ID reference, independently recomputed from toy6_edges.csv using a Python FIFO and recursive DFS: outgoing BFS from 6 gives 6, 5, 3, 4, 1, 2. Outgoing DFS gives 6, 5, 3, 1, 4, 2. Incoming BFS from 1 gives 1, 2, 3, 4, 5, 6.

## Sample20 fixture

### Citation tally and ranking — worksheet assigned to Mohammed Abdullah

Read each row of [sample20_edges.csv](../fixtures/sample20_edges.csv) as one vote for its second ID. For example, 11, 12, 15 and 20 each cite paper 10, giving it four votes. Grouping all 20 papers by count gives:

| Citations per paper | Paper IDs in ranking order      | Citations accounted for |
| ------------------: | ------------------------------- | ----------------------: |
|                   4 | 10                              |                       4 |
|                   3 | 9, 13                           |                       6 |
|                   2 | 8, 11, 12, 14                   |                       8 |
|                   1 | 1, 2, 3, 4, 5, 6, 7, 15, 16, 17 |                      10 |
|                   0 | 19, 18, 20                      |                       0 |

The counts sum to **28**, matching the 28 edge rows. Read the ID column from top to bottom for the full ranking. The **Top 5 are 10, 9, 13, 8, 11**. At three citations, 9 (2000) precedes 13 (2012). At one citation, 16 and 17 both date to 2016, so the smaller ID comes first. [Record years](../fixtures/sample20_records.csv)

### Reachability — component owner Abdullah Sethi

Each bracket is one BFS layer in queue order. Visit each paper's neighbours in ascending ID order and mark a paper when it first enters the queue.

- **Outgoing from layer-4 paper 20:** [20] → [10, 13, 16, 17] → [9, 11, 12, 14] → [8] → [7] → [6] → [5] → [4] → [3] → [2] → [1]. For the second hop, 10 adds 9, 13 adds 11 and 12, and 16 points to papers already seen. Paper 17 then adds 14. The search reaches **16 other papers**.
- **Incoming to foundation paper 1:** [1] → [2] → [3] → [4] → [5] → [6] → [7] → [8] → [9, 11] → [10, 16, 18, 13] → [12, 15, 20, 14] → [17]. Here the search follows each citation backward to the citing paper. It reaches **18 other papers**.
- **Isolated paper 19:** No edge row contains 19 at either end. Both searches remove 19 from the queue and stop, reaching **zero other papers**.

<a id="production-verification"></a>

## Real dataset

These reference calculations use the ID and year columns of [records.csv](../records.csv) and the citing and cited IDs in [edges.csv](../edges.csv). L denotes the physical line of the edge file, counting the header as line 1.

### Outgoing BFS from 410

**Graph component owner — Abdullah Sethi. Worksheet calculation — Abdul Moiz.**

Start with queue [410], distance 0 and no parent. Remove from the front. For each outgoing citation in ascending target ID order, mark a newly discovered paper when it enters the queue, assign distance one greater than its parent's and record that parent. A previously discovered paper keeps its first parent.

| Queue before    | Remove | Outgoing target (edge line)     | Newly discovered (ID, distance, parent)     | Already discovered | Queue after     |
| --------------- | -----: | ------------------------------- | ------------------------------------------- | ------------------ | --------------- |
| [410]           |    410 | 307 (L83), 309 (L82), 310 (L81) | (307, 1, 410), (309, 1, 410), (310, 1, 410) | —                 | [307, 309, 310] |
| [307, 309, 310] |    307 | 208 (L46)                       | (208, 2, 307)                               | —                 | [309, 310, 208] |
| [309, 310, 208] |    309 | 207 (L48)                       | (207, 2, 309)                               | —                 | [310, 208, 207] |
| [310, 208, 207] |    310 | 208 (L49)                       | —                                          | 208                | [208, 207]      |
| [208, 207]      |    208 | 102 (L24)                       | (102, 3, 208)                               | —                 | [207, 102]      |
| [207, 102]      |    207 | 102 (L22), 103 (L23)            | (103, 3, 207)                               | 102                | [102, 103]      |
| [102, 103]      |    102 | —                              | —                                          | —                 | [103]           |
| [103]           |    103 | —                              | —                                          | —                 | []              |

In ascending ID order within each hop, the groups are **1:** {307, 309, 310}, **2:** {207, 208}, **3:** {102, 103}. The queue removes 208 first at hop 2 because its parent 307 comes before 309. Removing the start gives seven reachable papers, **{102, 103, 207, 208, 307, 309, 310}**.

Tracing parents backward gives 102 ← 208 ← 307 ← 410. Reversing the chain gives the three-edge shortest path **410 → 307 → 208 → 102** (L83, L46, L24). Paper 207 also cites 102, but 102 already has its distance and parent when 207 leaves the queue.

DFS with the same neighbour order visits **410, 307, 208, 102, 309, 207, 103, 310**. It first follows 307 through 208 to 102, then backtracks to 410. The branch through 309 and 207 skips the visited 102 and adds 103. Finally, 310 points back to the visited 208. Both traversals reach the same seven other papers.

### Direct citation tally and Top 5

**Ranking component owner — Faeza Aamir**

Initialize one counter to zero for each of the 38 record IDs. Read all 82 pairs on L2–L83. Both endpoints occur in the catalogue, every pair is unique, the two endpoints differ and the source year is at least the target year. For each pair add one to the target counter. Each citing ID and line in the last column contributes exactly one to that row.

| Cited ID | Year | In-degree | Citing IDs (edge lines)                                                                         |
| -------: | ---: | --------: | ----------------------------------------------------------------------------------------------- |
|      101 | 1986 |         2 | 201 (L2), 209 (L25)                                                                             |
|      102 | 2011 |         8 | 201 (L3), 202 (L8), 203 (L11), 204 (L14), 205 (L17), 207 (L22), 208 (L24), 209 (L26)            |
|      103 | 2014 |         9 | 201 (L4), 202 (L9), 203 (L12), 204 (L15), 205 (L18), 207 (L23), 301 (L50), 302 (L51), 402 (L55) |
|      104 | 1964 |         5 | 201 (L5), 202 (L10), 203 (L13), 204 (L16), 205 (L19)                                            |
|      105 | 1996 |         2 | 201 (L6), 206 (L20)                                                                             |
|      106 | 1995 |         1 | 201 (L7)                                                                                        |
|      107 | 2001 |         1 | 210 (L27)                                                                                       |
|      108 | 2012 |         1 | 206 (L21)                                                                                       |
|      201 | 2016 |         1 | 301 (L28)                                                                                       |
|      202 | 2019 |         1 | 301 (L29)                                                                                       |
|      203 | 2020 |         1 | 301 (L30)                                                                                       |
|      204 | 2019 |         2 | 301 (L31), 308 (L47)                                                                            |
|      205 | 2020 |         1 | 302 (L34)                                                                                       |
|      206 | 2014 |         6 | 301 (L32), 302 (L35), 303 (L37), 304 (L40), 305 (L42), 306 (L44)                                |
|      207 | 2017 |         2 | 309 (L48), 403 (L57)                                                                            |
|      208 | 2015 |         8 | 301 (L33), 302 (L36), 303 (L38), 304 (L41), 305 (L43), 306 (L45), 307 (L46), 310 (L49)          |
|      209 | 2012 |         1 | 303 (L39)                                                                                       |
|      210 | 2016 |         0 | —                                                                                              |
|      301 | 2020 |         0 | —                                                                                              |
|      302 | 2021 |         0 | —                                                                                              |
|      303 | 2016 |         0 | —                                                                                              |
|      304 | 2019 |         5 | 402 (L54), 404 (L62), 407 (L73), 408 (L76), 409 (L80)                                           |
|      305 | 2016 |         6 | 401 (L52), 402 (L53), 404 (L61), 405 (L66), 406 (L70), 409 (L79)                                |
|      306 | 2016 |         1 | 406 (L69)                                                                                       |
|      307 | 2016 |         6 | 404 (L60), 405 (L65), 406 (L68), 407 (L72), 408 (L75), 410 (L83)                                |
|      308 | 2021 |         1 | 409 (L78)                                                                                       |
|      309 | 2021 |         6 | 403 (L56), 404 (L59), 405 (L64), 408 (L74), 409 (L77), 410 (L82)                                |
|      310 | 2018 |         5 | 404 (L58), 405 (L63), 406 (L67), 407 (L71), 410 (L81)                                           |
|      401 | 2023 |         0 | —                                                                                              |
|      402 | 2024 |         0 | —                                                                                              |
|      403 | 2022 |         0 | —                                                                                              |
|      404 | 2024 |         0 | —                                                                                              |
|      405 | 2026 |         0 | —                                                                                              |
|      406 | 2019 |         0 | —                                                                                              |
|      407 | 2022 |         0 | —                                                                                              |
|      408 | 2026 |         0 | —                                                                                              |
|      409 | 2026 |         0 | —                                                                                              |
|      410 | 2022 |         0 | —                                                                                              |

The four ID ranges contribute 29 (101–108), 23 (201–210), 30 (301–310) and 0 (401–410). **29 + 23 + 30 + 0 = 82**, one increment for every citation row.

Rank by descending count, then ascending publication year, then ascending paper ID. The seven candidates at or above the fifth-place count are:

| Rank | Paper | Count | Year | Deciding comparison                      |
| ---: | ----: | ----: | ---: | ---------------------------------------- |
|    1 |   103 |     9 | 2014 | Sole nine-citation paper                 |
|    2 |   102 |     8 | 2011 | Earlier than 208 at eight citations      |
|    3 |   208 |     8 | 2015 | Second eight-citation paper              |
|    4 |   206 |     6 | 2014 | Earliest of the four six-citation papers |
|    5 |   305 |     6 | 2016 | Same year as 307, smaller ID             |
|    6 |   307 |     6 | 2016 | Larger ID at the cutoff                  |
|    7 |   309 |     6 | 2021 | Latest year in this tie                  |

All remaining papers have at most five citations. **Top 5 (ID, count): (103, 9), (102, 8), (208, 8), (206, 6), (305, 6).**

### Production cross-check, 8 December 2026 (Week 14)

Both production answers match the expected values in the integration test. The following check used the frozen CSV rows and ran independently of the C++ graph and ranking implementations.

- **Reachability from paper 410.** Worksheet assignment: Abdul Moiz. Reviewer assignment: Faeza Aamir. Starting with 410, each pass through the edge rows selected the targets cited by the previous layer and removed papers already reached. The three new layers were {307, 309, 310}, {207, 208} and {102, 103}. A fourth pass added no papers. All seven IDs and their distances matched the test.
- **Top 5.** Worksheet assignment: Faeza Aamir. Reviewer assignment: Abdullah Sethi. Counting one vote for the cited ID in each of the 82 rows and sorting the 38 papers by citation count, year and ID gave **103 (9), 102 (8), 208 (8), 206 (6), 305 (6)**. All five IDs and counts matched the test.

The automated cross-check ran in Week 14 (8 December to 14 December 2026). The team separately reports completing its hand checks. [Integration test](../../tests/test_integration.cpp)

### Comparison and member verification

**Integration component owner — Owais bin Fahim**

The hop groups, reachable set, parent path and ordered Top 5 agree with the supplied references. The [course integration test](../../tests/test_integration.cpp) checks membership and depths irrespective of order within a hop, checks each edge and parent on the path to 102, and checks every Top 5 ID and count on the same load. The separate [integration driver](../../tools/check_integration.cpp) checks the reachable set and ranked result. [Executable results](../../docs/test_plan.md#results-by-file)

The table records the review split supplied by the team. For the two production results, the team workflow also calls for a second independent worksheet. On 8 December 2026 (Week 14) the team identified Abdullah Sethi for the second BFS calculation and Faeza Aamir for Top 5. The team confirms that Faeza repeated her own Top 5 tally. The second-member calculation remains open.

| Worksheet                                           | Computed by (assigned owner) | Verified by (assigned reviewer) | Second independent calculation for production |
| --------------------------------------------------- | ---------------------------- | ------------------------------- | --------------------------------------------- |
| Toy6 and Sample20 citation counts and ranking       | Mohammed Abdullah            | Abdullah Sethi                  | owais-bin-faheem                              |
| Toy6 traversals and cycle fixture                   | Abdullah Sethi               | Abdul Moiz                      | Faeza Aamir                                   |
| Sample20 outgoing, incoming and isolated-paper BFS  | Abdullah Sethi               | Abdul Moiz                      | mohammad abdullah                             |
| Production BFS from 410 and DFS reachable-set check | Abdul Moiz                   | Faeza Aamir                     | Abdullah Sethi                                |
| Production citation tally and Top 5                 | Faeza Aamir                  | Abdullah Sethi                  | owais-bin-faheem                              |
