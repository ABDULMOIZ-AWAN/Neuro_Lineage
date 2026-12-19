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

**Worked examples.** The five worked examples cover Toy6 and Sample20 ranking, Toy6 traversals and cycle detection, Sample20 reachability, BFS and DFS from paper 410, and the production Top 5. The [six-page packet](worksheets/verification.pdf) contains a summary and five computer-generated worksheets.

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
