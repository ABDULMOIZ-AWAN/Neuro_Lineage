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

