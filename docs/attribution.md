# Attributions

## AI use

Our team wrote all four core components of NeuroLineage. We used Codex for syntax lookup, boilerplate code and debugging.  Codex assisted with the automated CSV checks, verification packet, array cleanup and test helpers.

## Responsibility and authorship

- **Abdul Moiz (B, CMS ID 541687) | Storage and record loading.** I own the linked list and the part of the CSV loader that appends accepted papers in input order. My list and loader tests check that appending a paper preserves earlier node addresses and that a duplicate ID leaves the first record intact.
- **Mohammed Abdullah (C, CMS ID 543896) | Validation and lookup.** I own title and keyword matching. My component indexes papers by ID, validates citations and compares hash lookup times with a list scan. My hash tests cover IDs that share a bucket. My part of the loader tests checks that a citation with a missing endpoint is rejected.
- **Abdullah Sethi (A, CMS ID 541476) | Graphs and traversals.** I own the citation graph, its queue and the breadth-first and depth-first traversals. My graph tests cover shortest citation paths and check that traversal stops when citations form a cycle.
- **Faeza Aamir (D, CMS ID 541330) | Ranking.** My component uses merge sort to rank papers by citation count, breaking ties by earlier year and then smaller ID. My ranking tests cover both tie-breaks and check the results when K is zero or exceeds the catalogue size.
- **Unais bin Fahim (E, CMS ID 542343) | Testing and integration.** I own the end-to-end check that loads 38 papers and 82 citations, verifies that ID lookups return the original list nodes, and checks the traversal from paper 410 and the Top 5 on that same catalogue. My edge-case suite also covers empty and single-paper datasets.

## Verification and lab sources

**Component responsibilities.** Abdul Moiz owns storage and record loading. Mohammed Abdullah owns validation, ID lookup, title search and keyword matching. Abdullah Sethi owns graph traversal, Faeza Aamir owns ranking, and Unais bin Fahim owns integration tests. The [worksheet assignments](../data/expected/hand_answers.md#comparison-and-member-verification) list the calculation and review roles separately.

### Lab code and project adaptations

According to the team's account, each member adapted code from their own labs for the project work listed below.

| Component and project owner            | Lab and topic                                                | Project files and changes                                                                                                                                                                                                                                                                                           |
| -------------------------------------- | ------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 1. Record storage / Abdul Moiz         | Lab 3, singly linked lists and value search                  | [linked_list.h](../include/linked_list.h) and [linked_list.cpp](../src/linked_list.cpp) replace integer values with paper records. `findById` searches by paper ID. A tail pointer lets [loader.cpp](../src/loader.cpp) call `insertTail` in constant time while preserving CSV order and previous node addresses. |
| 2. ID lookup / Mohammed Abdullah       | Lab 13, hashing and collision handling                       | [hash_table.h](../include/hash_table.h) and [hash_table.cpp](../src/hash_table.cpp) map IDs to existing list nodes, resolve collisions with bucket chains, reject duplicate IDs and count lookup comparisons.                                                                                                         |
| 3. Citation traversal / Abdullah Sethi | Lab 5, FIFO queues, and Lab 14, adjacency lists, BFS and DFS | [graph.cpp](../src/graph.cpp) tracks incoming and outgoing citations and records BFS distances and parents for shortest paths. [int_queue.cpp](../src/int_queue.cpp) replaces the linked printer queue with a circular array of vertex indices.                                                                       |
| 4. Ranking / Faeza Aamir               | Lab 6, recursive merge sort of student marks                 | [ranking.cpp](../src/ranking.cpp) sorts pointers to papers by descending citation count, then ascending year and ID. It returns the top K without rearranging the storage list.                                                                                                                                      |
| Integration / Unais bin Fahim          | Open-Ended Lab, Task 3, duplicate and empty-state tests.     | [test_edge_cases.cpp](../tests/test_edge_cases.cpp) checks duplicate IDs and empty catalogues. [test_integration.cpp](../tests/test_integration.cpp) checks storage, lookup, traversal and ranking on one dataset.                                                                                                    |

[Individual contribution statements](report.md#individual-contribution-statements)

## Closeout ownership

The team confirmed the A-E assignments. Unais bin Fahim owns the independent checks for repeated queries on one catalogue, cleanup after a fatal error with eight records loaded, and the combined production search and browse demo.

## Named test scenarios

The [test matrix](test_plan.md#owner-case-matrix) assigns 54 scenarios across nine groups in `tools/cases/`. Each scenario counts once, including cases with more than one owner.

| Test group | Scenarios | Responsibility |
| --- | ---: | --- |
| Linked list | 6 | Abdul Moiz |
| Loader | 6 | Abdul Moiz owns four record cases. Mohammed Abdullah owns edge validation. They share the file and buffer boundary case. |
| Hash lookup | 6 | Mohammed Abdullah |
| Graph and traversal | 6 | Abdullah Sethi |
| Ranking and Top K | 6 | Faeza Aamir |
| Edge cases | 6 | Unais bin Fahim |
| Integration | 6 | Unais bin Fahim leads with the component owners listed for each case. |
| Console UI | 6 | Unais bin Fahim leads with the feature owners listed for each case. |
| Smoke tests | 6 | Unais bin Fahim |

Unais bin Fahim maintains the shared runner, fixtures and subprocess launcher and coordinates the full test run.

## Additional implementation credits

The console walkthrough covered search recovery, topic display, comparison pickers and rejection of later-year citations. Unais bin Fahim owns console integration and the portable verification runner. Mohammed Abdullah owns the optimized timing harness and its results. This checkpoint also produced Makefile updates, the report, demo and evidence checklist.

Other acknowledgements

- Mohammed Abdullah owns hash diagnostics. Abdullah Sethi owns graph traversal and its comparison logic. Unais bin Fahim owns the independent hash and graph drivers and console transcript checks. The Toy6 reference in ascending ID order was recomputed by script.
- Faeza Aamir owns ranking, the Top K console action and ranking tests. Unais bin Fahim maintains the supplemental drivers in `tools/check_*.cpp` and `tools/check_*.py`.
- Abdul Moiz owns record loading and shares the CSV reader with Mohammed Abdullah, who owns validation and the index interface. The shared record schema gained a default-initialized keyword field. Unais bin Fahim owns the storage driver that exercises both schemas and the production dataset.
- [Lab topics and project owners](#lab-code-and-project-adaptations) are listed above.
- `tools/check_dataset.py` validates the supplied CSVs. [Dataset sources](../data/SOURCES.md)
- Abdul Moiz owns `tests/test_list.cpp`. Unais bin Fahim owns `tools/check_dataset.py`, `tests/test_dataset_checker.py` and the zero-check gate in `include/check.h`. The checkpoint also covered the fictional `data/fixtures/console8/` transcription, the README, data and fixture notes, test plan and attribution file.

## Component milestones

| Component                            | Author            | Scheduled checkpoint                |
| ------------------------------------ | ----------------- | ----------------------------------- |
| Linked list and record loading       | Abdul Moiz        | End of Week 11, 23 November 2026    |
| Record and edge validation           | Mohammed Abdullah | End of Week 11, 23 November 2026    |
| Merge-sort ranking and Top K         | Faeza Aamir       | End of Week 13, 7 December 2026     |
| Hash index and lookup comparison     | Mohammed Abdullah | Week 15 lab, 15 to 21 December 2026 |
| Citation graph, queue and traversals | Abdullah Sethi    | Week 16, 22 to 28 December 2026     |
| Final integration                    | Unais bin Fahim   | Week 16, 22 to 28 December 2026     |

## Console integration

Unais bin Fahim owns console integration, presentation and array cleanup. Mohammed Abdullah owns search, lookup and diagnostics, Abdullah Sethi owns traversal, and Faeza Aamir owns Top K.

| File                                                 | Implementation                                                                                                                                                                                                                                              |
| ---------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `src/main.cpp`                                     | Loads the two CSVs, builds the graph and starts the console. The list owns the nodes borrowed by the index and graph.                                                                                                                                       |
| `include/console.h`, `src/console.cpp`           | The console uses a manual merge sort for traversal displays, categories and tags. Top K uses the ranking component.                                                                                                                                         |
| `include/title_search.h`, `src/title_search.cpp` | Mohammed Abdullah owns text normalization and title matching. He also owns keyword matching in `src/console.cpp`.                                                                                                                                                            |
| `include/console_ui.h`, `src/console_ui.cpp`     | Added strict whole-line numeric input, EOF propagation, layer labels, category and numbered-row loops, paper detail formatting and destination-specific Back. Row views borrow list nodes. The caller retains the same ordered view while details are open. |
| `tests/test_console_ui.cpp`                        | Added executable tests using streams and display records. The tests exercise the production input, title-matching and navigation functions and observe the stable ID emitted by a selected row. They do not implement a hash, list, loader or sort.         |
