# Project verification

## Completed contributions

- [x] **Abdullah Sethi** implemented the citation graph and its breadth-first and depth-first traversals, and tested shortest paths and cycles.
- [x] **Abdul Moiz** implemented linked-list storage and CSV record loading, and tested insertion order, stable node addresses and duplicate-record handling.
- [x] **Mohammed Abdullah** implemented hash lookup and loader validation, tested collisions and invalid citations, and measured hash lookup against a list scan.
- [x] **Faeza Aamir** implemented merge-sort ranking and Top K, and tested ranking tie-breaks and the limits on K.
- [x] **Unais bin Fahim** integrated the four components, tested all five required edge cases, and verified shared record identity, citation traversal and Top 5 on the production dataset.

## Current verification

All nine course test executables passed, covering 499 assertions. The independent suite passed all 54 cases and 457 assertions. The full Windows run exited 0 on 12 December 2026 (Week 14). The Linux sanitizer run on 7 December 2026 (Week 13) passed with no reported memory errors or leaks. [Per-file test results](test_plan.md#results-by-file)

## Worksheet verification

**Hand checks.** The team reports completing the traversal from paper 410 and the Top 5 citation tally by hand. The table identifies the component owners and assigned roles.

### Worked examples by component

The [calculation packet](worksheets/verification.pdf) contains five generated examples. The links below open the corresponding project worksheets. Component owners are responsible for explaining the results. The [assignment table](../data/expected/hand_answers.md#comparison-and-member-verification) lists the separate calculation and review roles.

| Worked example | Component owner | Result checked against the CSV files |
| --- | --- | --- |
| [Production traversal from 410](worksheets/examples/production-bfs.png) | Abdullah Sethi | BFS and DFS reach the same seven other papers. The shortest path to 102 is 410 ? 307 ? 208 ? 102. |
| [Production citation tally and Top 5](worksheets/examples/production-top5.png) | Faeza Aamir | The 82 citations rank 103 (9), 102 (8), 208 (8), 206 (6) and 305 (6) first. Paper 305 wins the ID tie with 307. |
| [Toy6 and Sample20 ranking](worksheets/examples/fixture-ranking.png) | Faeza Aamir | Toy6 ranks 1, 3, 2, 4, 5, 6. The Sample20 Top 5 are 10, 9, 13, 8, 11. Mohammed Abdullah is assigned the first tally. |
| [Toy6 traversals and cycle](worksheets/examples/toy6-traversals.png) | Abdullah Sethi | From 6, BFS visits 6, 5, 3, 4, 1, 2 and DFS visits 6, 5, 3, 1, 4, 2. In the cycle fixture, the return edge to 1 adds no new vertex. |
| [Sample20 reachability](worksheets/examples/sample20-bfs.png) | Abdullah Sethi | Paper 20 reaches 16 other papers. Eighteen other papers reach 1. Paper 19 is isolated. |

**Reading the tally sheets.** In [Sample20](../data/fixtures/sample20_records.csv), papers 9 (2000) and 13 (2012) each have three citations. Paper 4 has one. Among the zero-count papers, 19 (1999) precedes 18 (2018) and 20 (2020). In the [production catalogue](../data/records.csv), paper 306 dates to 2016 and receives one citation.

### Test comparisons

**Automated cross-check.** A separate calculation from the CSV files reproduced the seven reachable papers, all 38 citation counts and the Top 5. The table lists the comparison results.

| Check | Component owner | Assigned member | Result |
| --- | --- | --- | --- |
| BFS from 410 | Abdullah Sethi | Abdullah Sethi | All eight queue states match. The shortest path to 102 has three edges. |
| Traversal comparison | Abdullah Sethi | Faeza Aamir | DFS and BFS reach the same seven other IDs. Every recorded parent and distance matches. |
| Citation tally | Faeza Aamir | Unais bin Fahim | All 38 counts match and sum to 82. |
| Ranking comparison | Faeza Aamir | Abdullah Sethi | 206 wins on year. 305 precedes 307 on ID. The Top 5 matches exactly. |

The [full Windows test run](worksheets/test-run.txt) on 19 December exited successfully. The independent suite passed 54 cases and 457 assertions. [Team worksheet assignments](../data/expected/hand_answers.md#comparison-and-member-verification)

## Shared record schema

[Record](../include/record.h) holds the unique ID, title, year, layer and optional keywords. The loader assigns the graph index and counts incoming citations. Legacy rows leave keywords empty. The loader tests passed for both formats. The historical agreement on the optional field still needs supporting evidence.
