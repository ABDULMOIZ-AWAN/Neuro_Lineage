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
