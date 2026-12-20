# Attributions

## Responsibility and authorship

- **Abdul Moiz (B, CMS ID 541687) | Storage and record loading.** I own the linked list and the part of the CSV loader that appends accepted papers in input order. My list and loader tests check that appending a paper preserves earlier node addresses and that a duplicate ID leaves the first record intact.
- **Mohammed Abdullah (C, CMS ID 543896) | Validation and lookup.** My component indexes papers by ID, validates citations and compares hash lookup times with a list scan. My hash tests cover IDs that share a bucket. My part of the loader tests checks that a citation with a missing endpoint is rejected.
- **Abdullah Sethi (A, CMS ID 541476) | Graphs and traversals.** I own the citation graph, its queue and the breadth-first and depth-first traversals. My graph tests cover shortest citation paths and check that traversal stops when citations form a cycle.
- **Faeza Aamir (D, CMS ID 541330) | Ranking.** My component uses merge sort to rank papers by citation count, breaking ties by earlier year and then smaller ID. My ranking tests cover both tie-breaks and check the results when K is zero or exceeds the catalogue size.
- **Owais bin Fahim (E, CMS ID 542343) | Testing and integration.** I own the end-to-end check that loads 38 papers and 82 citations, verifies that ID lookups return the original list nodes, and checks the traversal from paper 410 and the Top 5 on that same catalogue. My edge-case suite also covers empty and single-paper datasets.

## Earlier attribution and checkpoint history

The production worksheets show the graph calculation assigned to Abdul Moiz, the ranking calculation assigned to Faeza Aamir, and the integration comparison assigned to Owais bin Fahim. [Worked calculations and member review fields](../data/expected/hand_answers.md#production-verification)

| Component            | Started from                                                   | What changed                                                                               | Component owner   |
| -------------------- | -------------------------------------------------------------- | ------------------------------------------------------------------------------------------ | ----------------- |
| 1 Linked list        | Existing team header. No lab implementation supplied.          | Constructor, destruction, tail insertion, traversal access, size and ID lookup             | Abdul Moiz        |
| 2 Hash table         | Existing declarations                                          | Bucket chains, insertion, lookup metrics, cleanup                                          | Mohammed Abdullah |
| 3 Graph + IntQueue   | Existing declarations                                          | Ordered outgoing/incoming adjacency, parent and distance tracking, BFS/DFS, circular queue | Abdullah Sethi    |
| 4 Merge sort ranking | Existing ranking declarations. No lab implementation supplied. | Comparator, inclusive merge sort, catalogue pointer ranking and Top K                      | Faeza Aamir       |

The members wrote the implementations and course tests for their assigned components. Their contribution statements describe the division of work. Individual lab sources remain to be documented. [Individual contribution statements](report.md#individual-contribution-statements)

## Closeout ownership

The team confirmed the A-E assignments. Owais bin Fahim owns the independent checks for repeated queries on one catalogue, cleanup after a fatal error with eight records loaded, and the combined production search and browse demo.

## Named test scenarios

Owais bin Fahim is responsible for the 54 independent scenarios in `tools/cases/`, the runner and the subprocess launcher. The nine course test files and test plan identify the checks assigned to each owner. [Test plan](test_plan.md)

## Final verification and submission preparation, 6 December 2026 (Week 13)

The console walkthrough covered search recovery, topic display, comparison pickers and rejection of later-year citations. Owais bin Fahim owns console integration and the portable verification runner. Mohammed Abdullah owns the optimized timing harness and its results. This checkpoint also produced Makefile updates, the report, demo and evidence checklist.

Other acknowledgements

- Mohammed Abdullah owns hash diagnostics. Abdullah Sethi owns graph traversal and its comparison logic. Owais bin Fahim owns the independent hash and graph drivers and console transcript checks. The Toy6 reference in ascending ID order was recomputed by script.
- Track B, 6 December 2026 (Week 13). Faeza Aamir owns the ranking implementation, its Top K console action and the assessed ranking tests. Owais bin Fahim owns the two independent verification drivers. At this checkpoint the assessed tests and the team's independent hand tally were pending.
- Checkpoint verification on 6 December 2026 (Week 13): MinGW g++ compiled the isolated targets with C++17, Wall, Wextra and Wpedantic. The list executable passed 28 checks and the storage driver passed 56. The C++ loader accepted 38 production records and 82 citations with zero rejected rows and an in-degree sum of 82. The Python validator and four checker regressions passed. The native combined ASan/UBSan link failed on missing libasan and libubsan. Leak checking remains pending. The README records the reproducible checkpoint commands.
- Abdul Moiz owns record loading and shares the CSV reader with Mohammed Abdullah, who owns validation and the index interface. The shared record schema gained a default-initialized keyword field. Owais bin Fahim owns the storage driver that exercises both schemas and the production dataset.
- Teammate code reused (who wrote it, who reused it):
- Python data script and its source of citation data: tools/build_dataset.py, tools/check_dataset.py
- Additional file ownership at this checkpoint is listed below.
  - Abdul Moiz owns `tests/test_list.cpp`. Owais bin Fahim owns `tools/check_dataset.py`, `tests/test_dataset_checker.py` and the zero-check gate in `include/check.h`. The checkpoint also covered the fictional `data/fixtures/console8/` transcription, the README, data and fixture notes, test plan and attribution file.

## Component milestones

| Component | Author | Scheduled checkpoint |
|---|---|---|
| Linked list and record loading | Abdul Moiz | End of Week 11, 23 November 2026 |
| Record and edge validation | Mohammed Abdullah | End of Week 11, 23 November 2026 |
| Merge-sort ranking and Top K | Faeza Aamir | End of Week 13, 7 December 2026 |
| Hash index and lookup comparison | Mohammed Abdullah | Week 15 lab, 15 to 21 December 2026 |
| Citation graph, queue and traversals | Abdullah Sethi | Week 16, 22 to 28 December 2026 |
| Final integration | Owais bin Fahim | Week 16, 22 to 28 December 2026 |

## Historical inspection

The following Stage 1 and Stage 2 notes describe the checkout inspected on 26 November 2026 (Week 12). The table above gives the component deadlines.

The initial inspection mapped the project's interfaces using its build instructions, headers, sources, tests and fixtures. The only edit at that checkpoint was this attribution entry. The project records do not identify the original labs.

| Command or inspection                                                                                                                                                                                      | Observed outcome                                                                                                                                                                                                                                                                         |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| PowerShell `Get-ChildItem`, `Get-Content`, `Get-Command`, `Get-Item` and `rg --files`                                                                                                            | Read project files and checked tool locations. The six core and loader files were still stubs in the inspected checkout. The CLI and timing driver are placeholders. Of eight test sources, only smoke and list contain checks. The default CSVs are header-only.                |
| `git rev-parse --show-toplevel`                                                                                                                                                                          | Reported `D:/`. The Makefile and project files are in the nested project directory above.                                                                                                                                                                                              |
| `g++ --version`                                                                                                                                                                                          | MSYS2 MinGW-w64 g++ 16.2.0, Rev3.                                                                                                                                                                                                                                                        |
| `make fresh` from the project directory in PowerShell                                                                                                                                                    | Exit 1. PowerShell could not find make. Neither make nor mingw32-make was found in the inspected MSYS2 and Git installations. No recipe ran.                                                                                                                                             |
| `wsl --list --quiet`, then `wsl.exe --cd /mnt/d/Neuro_Lineage/neurolineage --exec make fresh` and `wsl.exe --list --verbose`                                                                         | The sandbox denied the initial enumeration. The approved target invocation exited 1 because WSL could neither enter the directory nor execute make. The approved listing showed only docker-desktop. A local `docker image ls` probe also failed to connect to the engine.             |
| `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -fsyntax-only src/main.cpp src/linked_list.cpp src/hash_table.cpp src/int_queue.cpp src/graph.cpp src/ranking.cpp src/loader.cpp tests/test_list.cpp` | Exit 0 with no compiler diagnostics. Syntax checking does not resolve missing definitions.                                                                                                                                                                                               |
| `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_smoke.cpp -o <temp.exe>`, then run the temporary executable                                                                                | Exit 0. Two checks passed, zero failed. The temporary executable was removed.                                                                                                                                                                                                            |
| `g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude tests/test_list.cpp src/linked_list.cpp -o <temp.exe>`                                                                                                | Exit 1 at link. Undefined references to the RecordList constructor, destructor, size, first, findById and insertTail. The list tests could not start.                                                                                                                                    |
| `g++ -std=c++17 -Wall -Wextra -g '-fsanitize=address,undefined' -Iinclude tests/test_smoke.cpp -o <temp.exe>`                                                                                            | PowerShell rejected an initial unquoted comma. With the option quoted, the linker reported missing -lasan and -lubsan, exit 1. No sanitizer or leak results.                                                                                                                             |
| `python tools/check_dataset.py --fixture data/fixtures/sample20_records.csv data/fixtures/sample20_edges.csv`                                                                                            | Exit 0. The helper reported 20 papers, 28 accepted edges, isolated ID 19 and zero rejections.                                                                                                                                                                                            |
| `python tools/check_dataset.py --fixture data/fixtures/toy6_records.csv data/fixtures/cycle_edges.csv`                                                                                                   | Exit 1. This deliberate pairing uses existing files. For the three valid endpoints pairs, the override expects three accepted citations and a year warning for 1 to 2 (1990 to 1995). The Python helper reported two accepted edges and rejected line 2. C++ loader behavior is pending. |

The eight-paper regression fixture, verified collection and its hand answers are pending. The build/test gates, protected code, fixtures and personal submission templates were preserved.

## Stage 2 console and discovery

The console used the existing public headers and the supplied stage instructions. Owais bin Fahim owns console integration. Mohammed Abdullah owns the lookup actions, Abdullah Sethi the traversal actions and Faeza Aamir the Top K action. Individual ownership of the generic UI and title-search helpers is unconfirmed.

| Artifact                                             | Changes recorded                                                                                                                                                                                                                                                     |
| ---------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `src/main.cpp`                                     | Replaced the menu placeholder with dataset-directory selection (default `data`), attempted paths, production loader calls, accepted/rejected totals and console startup. The list outlives the non-owning hash entries.                                            |
| `include/console.h`, `src/console.cpp`           | Added Home, title search with recovery, all four categories, catalogue, and advanced ID lookup. Selection calls `HashTable::find` once per attempt. Details count direct references from accepted edge pairs and read received citations from the selected record. |
| `include/title_search.h`, `src/title_search.cpp` | Added ASCII case folding, whitespace normalization, exact-title, substring and all-word matching. Search uses the protected inclusive-range `mergeSort` on pointers within each match tier.                                                                        |
| `include/console_ui.h`, `src/console_ui.cpp`     | Added strict whole-line numeric input, EOF propagation, layer labels, category and numbered-row loops, paper detail formatting and destination-specific Back. Row views borrow list nodes. The caller retains the same ordered view while details are open.          |
| `tests/test_console_ui.cpp`                        | Added executable tests using streams and display records. The tests exercise the production input, title-matching and navigation functions and observe the stable ID emitted by a selected row. They do not implement a hash, list, loader or sort.                  |
| `Makefile`, `.gitignore`                         | Included the console sources in the optimized demo build, added the independent UI test to the existing sanitizer suite and ignored its root test binary. Existing check, fresh, final and banned-container checks are retained.                                     |
| `docs/attribution.md`                              | Recorded Stage 2 changes, execution evidence and remaining dependencies.                                                                                                                                                                                             |

### Commands and observed results

Working directory was `D:\Neuro_Lineage\neurolineage`. Inspection used `rg --files --hidden`, `Get-Content`, `Get-ChildItem` and `Get-Command`. `g++ --version` reported MSYS2 MinGW-w64 16.2.0 Rev3. In the PowerShell invocations below, `$buildProbe` was a fresh temporary directory and each executable variable was a unique path in the system temporary directory. Successful temporary build products were removed.

```powershell
foreach ($unit in 'main','console','console_ui','title_search') {
    g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude -c "src/$unit.cpp" -o (Join-Path $buildProbe.FullName "$unit.o")
}
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude tests/test_console_ui.cpp src/console_ui.cpp src/title_search.cpp -o $testExe
& $testExe
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/console.cpp src/console_ui.cpp src/title_search.cpp src/linked_list.cpp src/hash_table.cpp src/int_queue.cpp src/graph.cpp src/ranking.cpp src/loader.cpp -o $consoleExe
g++ -std=c++17 -Wall -Wextra -Wpedantic -g '-fsanitize=address,undefined' -Iinclude tests/test_console_ui.cpp src/console_ui.cpp src/title_search.cpp -o $sanExe
$ban = ((Select-String -Path Makefile -Pattern '^BANNED = ').Line).Substring(9)
rg -n -e $ban src include
make fresh
```

- All four console objects compiled, exit 0, with no compiler diagnostics.
- The independent UI test compiled and ran, exit 0, **57 checks passed, 0 failed**. Cases included malformed/overflow choices, CRLF, final input without a newline, EOF, three title-match tiers, stable paper ID from row 2, identical search/catalogue lists after Back, an empty category, and nested EOF inside paper details.
- The production link exited 1 with undefined references to the `RecordList` constructor, destructor, `first`, `size`; the `HashTable` constructor, destructor, `find`; `countDataLines`, `loadRecords`, `loadEdges`; and `mergeSort`. No production executable was launched. Hash selection, loader acceptance and search tie ordering still need end-to-end verification.
- The sanitizer link exited 1 because the native linker could not find `-lasan` or `-lubsan`. No sanitizer or leak result is available.
- Searching `src` and `include` with the existing Makefile's banned-container pattern returned no matches. PowerShell `make fresh` exited 1 because make was unavailable. No target recipe ran.

### Outstanding interface contracts

- `record.h` and `loader.h` expose title, year and layer. A read-only primary topic and iterable keywords per accepted paper would enable topic headings, keyword examples/search, keyword browsing, matched-tag suggestions and detail metadata. A legacy record needs an empty result. Regression example: paper 41 has topic Autonomous Driving and tags vehicle and object detection. Until then, categories use one clearly labeled topic-unavailable group in catalogue order.
- `hash_table.h` exposes `find(id)` and `bucketLength(bucket)`. An instrumented find returning the node (or null), selected bucket and number of entries examined would let the screen obtain chain length from the existing public method. For a miss in a two-entry bucket the probe count should be two.
- End-to-end Stage 2 also requires the definitions reported by the linker, including working list append and hash insertion for the loader to populate the same store. `loadEdges` must fill accepted pairs, update the cited record once and print year warnings independently of rejections. Warnings may be printed by the loader with the current API. No graph, BFS, DFS, Top K or timing call is on the Stage 2 console path.

### Stage 2 integration verification retry

The integration retry began with the production link in `D:\Neuro_Lineage\neurolineage`. The only file edited during that retry was this attribution record.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/console.cpp src/console_ui.cpp src/title_search.cpp src/linked_list.cpp src/hash_table.cpp src/int_queue.cpp src/graph.cpp src/ranking.cpp src/loader.cpp -o $app
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude tests/test_console_ui.cpp src/console_ui.cpp src/title_search.cpp -o $testExe
& $testExe
make fresh
```

Both output variables designated unique temporary executable paths. The production link exited 1 with 11 distinct undefined symbols: RecordList constructor, destructor, first and size; HashTable constructor, destructor and find; countDataLines, loadRecords, loadEdges and mergeSort. Compilation emitted no diagnostics before the link. A workspace inventory with `rg --files --hidden --no-ignore -g '!.git' ..` and inspection with `Get-Content` showed that the four corresponding source files were still stubs in the inspected checkout. The Makefile already lists them all.

The independent UI executable exited 0 and printed `passed 57, failed 0`. Its display-record tests checked row 2 emitting ID 510 and Back restoring the search and catalogue views. Dataset loading, counts from accepted edges, production hash resolution and the two requested console journeys remain unverified because the link produced no executable. The current record and loader headers expose no topics or tags. The hash header exposes bucketLength for a known bucket, but find does not report the selected bucket or entries examined. PowerShell returned exit 1 for `make fresh` because make was unavailable. The temporary UI executable was removed.

### Stage 2 Component 1 checklist

Abdul Moiz owns the linked-list component. The inspected checkout contained a storage stub. The review mapped six declared methods to the existing assertions, list ownership and stable node addresses. It involved no code changes or test runs.

**Owners responsible for reviewing the six assessed test files**

- Mohammed Abdullah owns `tests/test_hash.cpp`.
- Abdullah Sethi owns `tests/test_graph.cpp`.
- Faeza Aamir owns `tests/test_ranking.cpp`.
- Abdul Moiz and Mohammed Abdullah share `tests/test_loader.cpp` for record loading and validation, respectively.
- Owais bin Fahim owns `tests/test_edge_cases.cpp` and `tests/test_integration.cpp`.

7 December 2026 (Week 13). The console lists gained paper-action shortcuts and row selection. Owais bin Fahim owns the integration walkthrough, which exercised selection, cancellation, Back and end-of-file. The README documents the controls.

### Storage and Track B review, 7 December 2026 (Week 13)

The review covered append cost and behavior after a fatal load error in Abdul Moiz's storage component. Four additional assertions in the independent storage driver cover an index refusal after append. All 60 assertions passed. The list, loader and ranking executables, assessed and independent suites, and combined Linux sanitizer and leak checks each exited 0. [Per-file results and exact commands](test_plan.md#reproduce)

 The recorded rehearsals used disposable copies. The team confirmed the role assignments. The remaining evidence covers commits, the schema agreement and signed worksheets. [Viva prompts](demo.md)
