# NeuroLineage

CS-250 Data Structures and Algorithms · BSAI-2K25-A · Fall 2026 · SEECS, NUST. NeuroLineage loads a directed citation network and lets a reader find papers, trace citations and compare shared references. The frozen production files contain **38 papers and 82 citations**. The fictional console8 walkthrough has eight of each.

## Build and run

Use the project directory containing `Makefile`, `src` and `data`. On Windows with PowerShell and MinGW GCC:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o neurolineage.exe
.\neurolineage.exe
.\neurolineage.exe data/fixtures/console8
python -B tools/verify.py --suite verification
python -B tools/verify.py --suite assessed
```

On Linux with GCC, GNU Make and Python 3:

```sh
make
./neurolineage
./neurolineage data/fixtures/console8
python3 -B tools/verify.py --suite verification --sanitize
make final
```

The handout specifies GCC and sanitizer flags (§§4, 12), test coverage (§9) and a GitHub repository with checkpoint history (§11). The commands above are project entry points. Use `python3 -B tools/verify.py --sanitize` on Linux to instrument the CLI and run the complete suite. The verification-only command omits six course files. Run the CLI before `make final`, which cleans local binaries. [Verification commands](docs/test_plan.md#reproduce)

Pass a directory containing `records.csv` and `edges.csv` as the only argument. The default is `data` relative to the working directory. The portable verification runner rebuilds the normal CLI, uses temporary binaries and treats warnings as errors. Its default suite runs all checks and reports each failure. The nine course-file executables pass. Each member wrote the code and course tests for their assigned component. [Commands and test results](docs/test_plan.md#reproduce)

## Use the console

1. **Search by title or keyword.** Exact titles come first, followed by exact tags or title phrases, then all query words. Within each tier the order follows Track B. After a miss, select a suggested topic, press K for loaded keywords, C for categories, R to retry or 0 to return.
2. **Browse by category.** Each layer shows all its papers on one screen, grouped by primary topic or application sector. Groups sort alphabetically and preserve catalogue order inside each group. The first tag supplies the heading, with walkthrough vocabulary such as vehicle/self-driving → Autonomous Driving. Records without tags show Topic unavailable.
3. **Most cited papers (Top K).** Choose K and select a rank. The ranking counts direct citations within this dataset.
4. **View all papers.** Select by row number in CSV acceptance order.
5. **Look up a paper by ID.** Enter the stable ID. The screen reports the bucket, chain length and nodes examined.
6. **Diagnostics.** Compare sample hash/list lookups, force a collision in a temporary table, or read the recorded timing experiment.

On a paper list, enter a row number to open details. You can also enter **R** for references, **C** for citing papers, or **M** to compare shared references. Then enter the row number of the paper you want. References and citing papers show direct links at hop 1. Compare lets you search or browse for the second paper. Back restores the calling list and its row numbers. [Four-minute console demo](docs/demo.md)

## Design and data

| Component | Core cost and trade-off |
|---|---|
| Linked list with tail | Θ(1) append, Θ(N) worst-case ID scan. Stable node addresses cost a link and an allocation per record. |
| Separate-chaining index | Expected O(1 + N/M) find/insert, Θ(N) worst case. Handles collisions at the cost of pointer chasing. |
| Directed adjacency lists | BFS/DFS O(N + E), graph space Θ(N + E). A second list per vertex makes incoming queries direct. |
| Track B merge sort | Θ(N log N) sorting time, Θ(N) scratch. A cached pointer ordering serves repeated Top K requests in Θ(K) time. |

The C++17 core uses hand-built structures. `include/` holds interfaces, `src/` implementations, `tests/` the course test slots and UI/smoke helpers, `tools/` independent verification and preparation scripts. Production records have `id,title,year,layer,keywords` with semicolon-delimited tags. Four-column legacy fixtures also load. Edges are `citing_id,cited_id`. The CLI rejects duplicate IDs, unknown endpoints, repeated citations, self-citations and citations to a later year. The four production layer counts are 8, 10, 10 and 10. [Sources and spot-check log](data/SOURCES.md)

Project conventions use snake_case filenames, CamelCase types, camelCase functions, four-space indentation and explicit ownership. The list outlives its borrowed pointers. Each test executable has its own main and uses the shared CHECK helper.

## Measured lookup time

| Papers | Buckets | List (ns/lookup) | Hash (ns/lookup) |
|---:|---:|---:|---:|
| 100 | 50 | 73.86 | 9.14 |
| 1000 | 500 | 1452.30 | 11.74 |
| 10000 | 5000 | 23002.74 | 54.78 |
| 50000 | 25000 | 424460.70 | 71.26 |

Five trials of 1,000 present IDs per size, identical batches, mean ns/lookup, GCC 16.2.0 `-O2`. Construction and printing are outside the timed loop. Hash cost rose as the working set grew, while list scans slowed much more. [Benchmark commands and methodology](docs/timing_results.md)

## Repository history

The team's original local repository contained a single commit (`1f2575a`, 9 December 2026) holding the whole project, pushed that day. On 17 December and again on 19–20 December the history was rewritten into a commit-by-commit history reconstructed from the team's records of who built which part and roughly when. Commit dates and author attributions on those reconstructed commits do not reflect when the work was actually committed. The original commit is preserved on branch `backup-initial-head`

## Team workflow and milestones

The project workflow calls for each member to commit their own work on their own branch, merge through a teammate-reviewed pull request, and include the check output. Shared interfaces are frozen at kickoff. Record agreed changes and reasons in the commit history. Two members compute hand answers independently and a third cross-checks them. Individual attribution and sign-offs belong in the project record.

Week 1 runs from Tuesday, 8 September through Monday, 14 September 2026. Each project week runs Tuesday through Monday.

| Due | Project milestone |
|---|---|
| End of Week 8 (27 October to 2 November 2026) | Register names, registration numbers and roles. Commit domain B, Track B, shared records, formats, coding conventions and sample20. |
| End of Week 10 (10 November to 16 November 2026) | Project target for freezing the dataset. The handout requires the final dataset by Checkpoint 1 (end of Week 11). |
| End of Week 11 (17 November to 23 November 2026) | Demonstrate the linked list, loader validation and storage tests. |
| End of Week 13 (1 December to 7 December 2026) | Demonstrate ranking over the shared store. |
| Week 15 lab (15 December to 21 December 2026) | Demonstrate hash/list agreement and a forced collision. |
| Week 16 (22 December to 28 December 2026) | Deliver graph traversal, timing, integration evidence, report, presentation, live demo. |

Week 9 (3 November to 9 November 2026) is the break. Weeks 17–18 have no main-project deliverable. The project plan sets code freeze three days ahead of the deadline.

## Submission status

The [named-case matrix](docs/test_plan.md#owner-case-matrix) gives six scenarios for each of nine independent test files, fixture inputs, independent results and the responsible team members. Run `python -B tools/verify.py --suite cases` for those 54 cases alone. The independent suite passed 54 cases and 457 assertions on Windows and Linux. Member-authored course evidence is tracked separately.

The independent integration test passed 50 assertions on one real-data load. It checked all 38 shared addresses, seven reachable references from 410 and the Top 5. Linux GCC 14.3 ASan/UBSan and leak detection ran the CLI and implemented tests without a sanitizer finding. The [automated CSV cross-check](data/expected/hand_answers.md#automated-csv-cross-check-8-december-2026-week-14) on 8 December 2026 (Week 14) matched both production results. The [lab attribution table](docs/attribution.md#lab-code-and-project-adaptations) maps lab topics to all five project roles. The remaining checkpoint evidence still needs confirmation.

**Verification results.** The team reports completing the traversal from paper 410 and the Top 5 citation tally by hand. The [worked examples](docs/worksheets/verification.pdf) show the expected results. The [integration test](tests/test_integration.cpp) checks both answers against the program output.

The team confirmed five registered members. Abdullah Sethi (A) owns graph and data, Abdul Moiz (B) storage, Mohammed Abdullah (C) validation, ID lookup and title and keyword matching, Faeza Aamir (D) ranking, and Unais bin Fahim (E) testing and integration. B and C share the assessed loader file. E owns both edge cases and integration. [Registered file owners and rerun commands](docs/test_plan.md#test-files) [Design report](docs/report.md) · [Final checklist](docs/verification.md)
