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

