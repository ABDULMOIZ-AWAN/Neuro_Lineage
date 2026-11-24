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
