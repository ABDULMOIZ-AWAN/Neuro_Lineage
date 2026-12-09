# Final verification and submission checklist

## Current verification

**Technical readiness: passed. Handout compliance: unresolved.** On 7 December 2026 the nine course executables passed 499 assertions, including all six former stubs. The independent suite separately passed 54 named cases and 457 assertions. The independent CSV calculations match both integration results. [Per-file results](test_plan.md#results-by-file) · [Full working](../data/expected/hand_answers.md#production-verification)

Run from the directory containing the Makefile. Each command exited **0** with zero failed checks.

```powershell
python -B tools/verify.py
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -w /work gcc:14-bookworm python3 -B tools/verify.py --sanitize
```

Native Windows used MinGW GCC 16.2.0 Rev3. Linux GCC 14.3.0 rebuilt the CLI and tests with warnings as errors, ASan and UBSan. The runner set `ASAN_OPTIONS=detect_leaks=1:halt_on_error=1` and `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`. No sanitizer or leak finding occurred. The native MinGW smoke-test sanitizer link again exited 1 because libasan and libubsan were unavailable. Linux supplied current sanitizer coverage.

The enclosing Git root was `D:/`, with no tracked project files or commits on its current branch. These runs used the live files after the role-comment edits. The SHA-256 of the 75 build, test and CSV inputs is `3914e0ac26a89d31cbdce83a87e96774d0ad3aae5411cbe20d361c473e73878a`. To reproduce it, select Makefile and every .cpp, .h, .py and .csv under the project root. Sort relative paths lexicographically using forward slashes. For each file append its lowercase SHA-256, two spaces, its path and LF to a UTF-8 manifest, then hash the manifest bytes.

### Command compliance

The references below are to the original *CS-250 Semester Project Handout, Fall 2026*. “Required” identifies an explicit tool, flag or deliverable. “Project equivalent” identifies a local command that exercises a required outcome. “Optional helper” identifies additional evidence or convenience. The handout specifies no binary name, Make target, Python runner, Docker image, ZIP format or submission shell command.

| Command in README, Makefile or verification notes | Classification and handout reference | Review result |
|---|---|---|
| `g++`, `-Wall -fsanitize=address,undefined` | **Required.** §§4, 12, final self-check 1. §1 assigns checkpoint sanitizer builds to Test & Integration. | Linux GCC instrumented the CLI and tests. Full run exited 0 with leak detection. Native MinGW link probe exited 1, missing `-lasan` and `-lubsan`. |
| Windows `g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o neurolineage.exe`, including the historical `-Werror` variant. Linux `make`, `make all`, `make neurolineage`. | **Project equivalents.** §§3–4, 11. These build the ordinary local CLI. A separate instrumented build supplies §12 evidence. | Fresh native optimized build and Linux `make -j2 all timing` exited 0. `all` is the default and depends on `neurolineage`. The CLI recipe supplies its own optimized flags. |
| `.\neurolineage.exe` or `./neurolineage`, optionally followed by `data/fixtures/console8` | Production CLI is a **project equivalent** (§§1, 6–7, 11). Console8 is an **optional helper** for demonstration. | All four launches exited 0 in disposable builds. Production accepted 38/82 and the fixture 8/8. Launching the CLI is only the software part of the live demo. |
| `python -B tools/verify.py` and Linux `python3 -B tools/verify.py --sanitize` | **Project equivalents.** §9 unit, edge and production integration coverage. The Linux variant also covers §12. | Both exited 0. Nine course executables passed 499 assertions, separately from 54 independent named cases and 457 assertions. The default suite also ran supplemental drivers and CLI checks. |
| `python -B tools/verify.py --suite assessed`, `make test_<name> && ./test_<name>`, including the explicit `test_console_ui` rule and `make -B` rebuilds | **Project equivalents** for the corresponding §9 cases. UI and arithmetic smoke are **optional helpers**. | Assessed runner exited 0. Linux Make built and ran all nine course binaries through `final`. Compiling an individual target alone does not run it. |
| `python -B tools/verify.py --suite verification`, Linux equivalent with `--sanitize`, `--suite cases`, `make named-cases` | **Optional helpers** for §§9, 12. The verification suite runs independent cases, supplemental checks and the course list, UI and smoke. Cases-only runs the 54 independent cases. | Windows verification, Windows cases-only and Linux sanitized verification each exited 0. The Make prerequisite ran cases-only under sanitizers. Use the default suite for the combined course and independent results. |
| `make tests`, `make check`, `make fresh`, `make final` | `tests` and the clean sanitizer rebuild are **project equivalents** for §9 and checkpoint hygiene (§§1, 12). Container grep supports §4. The TODO scan and `final` target are **optional project gates**. | Linux `make -j2 final` exited 0. Its prerequisite chain ran `clean`, `check`, `tests` and `named-cases`. Zero container matches and zero TODO markers in the scanned paths. This target runs a different set of supplemental checks from the full Python runner. |
| `make clean`, recipe `rm -f neurolineage timing_bin $(TESTS)` | **Optional helper.** §12 build hygiene. | Ran within the disposable Linux copy. It removes local build products, including the ordinary CLI. Run `make` again to launch the CLI after `final`. |
| `make timing && ./timing_bin`, Windows optimized `g++ … timing/timing.cpp src/linked_list.cpp src/hash_table.cpp -o timing_bin.exe` and `.\timing_bin.exe` | **Project equivalents.** §8 requires one wall-clock hash-versus-list comparison at four or five increasing sizes. | Windows and Linux benchmark builds and runs exited 0 and produced four sizes. The report retains its original measured values and environment. |
| `python -B tools/check_dataset.py data/records.csv data/edges.csv`, `python -B -m unittest discover -s tests -p test_dataset_checker.py -v` | **Optional helpers.** Support §§6–7, 9. | Both exited 0. The dataset checker and its four Python regressions supplement the C++ loader and integration tests. |
| `python -B tools/check_walkthrough.py`, `tools/check_graph_console.py`, `tools/check_hash_console.py`, each taking a freshly built executable | **Optional helpers.** Exercise §§6–9 and the §11 demo workflow. | All three exited 0 on the fresh Windows binary. The full verifier also replayed the CLI. |
| `docker run … gcc:14-bookworm` with either Python sanitizer command, or `sh -c` to copy the project and run GNU Make | **Optional environment** for the §§9, 12 checks. `cp`, `cd`, `-j`, `-B`, the bind mount and image tag are project choices. | Both sanitizer suites and Make ran on Linux. The bind mount uses a machine-specific source path. A writable disposable copy was used for Make because its recipes create and remove local binaries. |
| `Get-FileHash data/records.csv,data/edges.csv`, `python -B -m zipfile -t ../NeuroLineage-closeout.zip` | **Optional helpers.** §6 dataset evidence and §11 packaging context. §11 requires a GitHub repository with history from kickoff, the report and the live deliverables. | Both commands succeeded. CSV hashes match the frozen values. The ZIP passes CRC validation and predates this review. GitHub submission and checkpoint history remain unverified. |

**Paths and scope.** Start in the directory containing `Makefile` and `data/`. GNU Make was unavailable on the native PowerShell PATH. The original handout and separate console walkthrough paths in the historical notes exist on this machine. The Docker source path `D:\Neuro_Lineage\neurolineage` must be replaced on other hosts. The sibling ZIP path resolves in this workspace and may be absent inside an extracted archive. Historical executable paths refer to their respective builds. Rebuild before replaying them. The unimplemented `tools/build_dataset.py` is outside the frozen-data build, run and test commands.

The Linux Make replay used a read-only mount and a disposable build directory. All commands in this chain succeeded. The two CLI launches used EOF at the first prompt.

```powershell
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -w /work -e ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 -e UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 gcc:14-bookworm sh -ec 'cp -r /work /tmp/project && cd /tmp/project && make -j2 all timing && ./neurolineage </dev/null && ./neurolineage data/fixtures/console8 </dev/null && ./timing_bin && make -j2 final && make -q -W include/hash_table.h test_hash && make -q -W include/console_ui.h test_console_ui'
```

**Makefile findings.** The individual test rules and timing target omit header prerequisites. After the clean Linux run, both `make -q -W include/hash_table.h test_hash` and `make -q -W include/console_ui.h test_console_ui` returned 0, incorrectly treating those binaries as current after a simulated header change. A recipe/dependency change would be needed for reliable incremental builds, for example generated dependency files or explicit prerequisites with compile inputs kept separate. Use `make -B test_hash`, another forced target, or a clean rebuild meanwhile. In the grep gates, the shell also treats a grep read error like an empty match set. To make these gates fail on unreadable inputs, distinguish grep exits 1 and 2. The observed checks ran on readable inputs. No recipe change was applied.

### Archive and preservation checks

The sibling `NeuroLineage-closeout.zip` is the previous 92-entry closeout. Its members matched the live tree before this review. The comments and documents reviewed here are newer. This pass was limited to comments and documentation.

The diff baseline was a byte snapshot taken before editing. Every changed line outside Markdown was a full-line C++, Python or Makefile comment. All executable statements, test assertions, data files, fixtures and existing binaries matched the baseline. The enclosing Git repository has no project commit for comparison.

### Submission checklist against the handout

Numbers refer to the handout’s final self-check.

| Items | Status | Evidence or remaining action |
|---|---|---|
| 1 · Build hygiene | Passed | Both warning-clean builds passed. The Linux run exercised the CLI and all tests with leak detection. |
| 2 · Shared record and conventions | Current interfaces used. Kickoff evidence pending | Build, schema and conventions are documented. The team must substantiate the kickoff agreement and subsequent schema change for keywords. |
| 3–7 · Containers, validation, collision and shared lookup | Passed | The container scan passed. Tests reject and report duplicate IDs and unknown endpoints, recover colliding records, and check all 38 production hash/list addresses. |
| 8–9 · Reachability and smart feature | Executable comparisons passed. Team reports hand checks complete | The seven reachable references, parent path to 102 and Top 5 counts match the worksheets. Toy traversal and cycle cases pass. |
| 10–13 · Complexity, timing, alternatives and limitations | Documented | The report links the four-component complexity table, discusses trade-offs, includes four hash/scan measurements and identifies dataset and verification limitations. [Report](report.md) |
| 14 · Attribution | Known assistance disclosed. Compliance unresolved | Members must substantiate lab and teammate sources. Instructor confirmation of the permitted assistance with core logic and assessed tests is outstanding. |
| 15 · Contributions and kickoff roles | Pending | The report lists all five CMS IDs with the contribution drafts. Member confirmation of personal work, lab provenance and supporting checkpoint commits/PRs is pending. |
| 16 · Presentation and viva | Pending | The demo is scripted. The presentation, live demo and individual vivas require the members. [Demo](demo.md) |
| 17–18 · Bonus and scope | No bonus claimed | Local C++ citation CLI, CSV input, four components and Track B. |
| §§1, 9 · Test obligations | Executable minimum met. Personal authorship unresolved | List, hash, graph and ranking exercise 3, 6, 7 and 6 known-output scenarios respectively, excluding UI and smoke. All five mandatory edge cases and production integration pass. [Test plan](test_plan.md) |
| §§10–12 · Repository and checkpoints | Pending | The team must supply its GitHub repository and kickoff-through-checkpoint history. The source ZIP cannot establish who contributed at each stage. |

The team’s process calls for two independent calculations and a third-member comparison. The team reports completing the hand checks by 8 December 2026. The worksheet lists the owners and assigned reviewers. The team identified Abdullah Sethi for the second BFS calculation and Faeza Aamir for Top 5 on 8 December 2026. The team confirms that Faeza repeated her own Top 5 tally. A second member calculation remains outstanding. Named human citation spot checks are also pending. [Source log](../data/SOURCES.md)

## Historical evidence · 6 December 2026

The remaining sections preserve the earlier runs. Their failed builds, empty test slots and pending technical gates describe those checkpoints.

The [six assessed file assignments](test_plan.md#six-pending-assessed-files) identify the five registered owners. The [case matrix](test_plan.md#owner-case-matrix) lists the missing scenarios, fixture inputs and expected outputs.

**6 December 2026 · live `neurolineage/` project.** The executable and independent checks passed. The course submission gate is red. Six member-test slots execute zero assertions. The handout also requires evidence of authorship and hand calculation.

The grading reference was `D:\Downloads\CS250_Semester_Project_Handout_Fall2026.pdf`, especially §§4–9 and 11–12. Console cases came from pp. 2–12 of `D:\Downloads\NeuroLineage_Detailed_Console_Walkthrough.pdf` plus the requested sixth Home option, Diagnostics. Production checks use the frozen CSVs. Every malformed-input example below used a separate temporary directory.

### Historical — Registered-team closeout

**BLOCKED FOR SUBMISSION.** The team confirmed A (graph/data), B (storage), C (validation/lookup), D (smart feature) and E (test/integration). The six files in the [owner handoff](test_plan.md#six-pending-assessed-files) each returned exit 1 with zero assertions on this checkout. The five mandatory assessed cases — empty dataset, one record, duplicate ID, missing ID lookup and forced collision — are all pending in E’s `test_edge_cases.cpp`. E’s assessed integration file likewise supplies no executable evidence for pointer identity, BFS or Top 5. The independent suite exercises all of them.

Run these commands from `D:\Neuro_Lineage\neurolineage`:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -Iinclude src/*.cpp -o neurolineage.exe
python -B tools/check_dataset.py data/records.csv data/edges.csv
python -B tools/check_walkthrough.py .\neurolineage.exe
python -B tools/check_graph_console.py .\neurolineage.exe
python -B tools/verify.py --suite verification
python -B tools/verify.py
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -w /work gcc:14-bookworm python3 -B tools/verify.py --sanitize
```

The first five commands exited 0. Native GCC 16.2.0 Rev3 built without warnings. The frozen production data passed with 38 papers, 82 citations and layer counts 8/10/10/10. Both console replays passed. Windows verification and the Linux run each passed 54 named cases and 457 associated assertions. Outside those totals, six checkpoint drivers passed 275 assertions, the lifetime driver passed 32, and retained list/UI/smoke programs passed 87. All four Python dataset regressions passed. The last two commands exited 1 solely on the six zero-check assessed files.

Linux GCC 14.3.0 instrumented both the real CLI and the test binaries with `-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined`. Leak detection and halt-on-error were enabled for ASan and UBSan as documented below. The final source revision exercised ordinary production Exit, nested EOF, empty and singleton catalogues, malformed input recovery, and a fatal missing-edges load after eight records entered the list and hash. Hash collision and index-destruction tests inspected the borrowed list nodes afterward. The lifetime driver performed three Top K and Compare actions in one session plus BFS/DFS from alternating starts; all eight original node addresses, links and index/graph identities survived. Other drivers covered queue wraparound and cycles. No sanitizer finding was reported. The native MinGW probe again failed to link `-lasan` and `-lubsan`.

The production demo opened 410 by searching SegMarsViT, browsed the four application sectors, displayed `410 -> 307 -> 208 -> 102`, found seven common references with 404 and showed six direct citing papers for 307. Top 5 gave 103/102/208/206/305. In the forced collision, 14 hit on probe two and 20 missed after three. The cycle fixture reached 2 and 3 and terminated. Diagnostics reproduced all four recorded timing rows from the optimized experiment. [Demo inputs](demo.md) · [Timing method and units](timing_results.md)

**Human evidence.** A owns the 410 worksheet and D the Top 5 tally. Each records an independent calculation and obtains the cross-check in [hand answers](../data/expected/hand_answers.md). E incorporates the reviewed answers in the integration test and reruns `make -B test_integration && ./test_integration` under Linux. All five members complete and review their [individual statements](contributions/) against their actual repository commits and lab provenance. A coordinates the outstanding named citation spot-check log in [data sources](../data/SOURCES.md). The team delivers the live demo and each member's viva. The clean source ZIP preserves these open items.

### Historical — Commands and results

Run from `D:\Neuro_Lineage\neurolineage`. The following commands built the normal executable, replayed the actual menu, ran all test files and measured the lookup batches on Windows.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o neurolineage.exe
python -B tools/check_walkthrough.py .\neurolineage.exe
python -B tools/check_graph_console.py .\neurolineage.exe
python -B tools/check_hash_console.py .\neurolineage.exe
python -B tools/verify.py
python -B tools/verify.py --suite verification
python -B tools/check_dataset.py data/records.csv data/edges.csv
python -B -m unittest discover -s tests -p test_dataset_checker.py -v
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude timing/timing.cpp src/linked_list.cpp src/hash_table.cpp -o timing_bin.exe
.\timing_bin.exe
Get-FileHash data/records.csv,data/edges.csv
```

MinGW-w64 GCC 16.2.0 Rev3 built the normal executable without warnings. The three console scripts passed. The independent verification suite built with `-Werror`, passed 362 C++ assertions across nine executables, ran the CLI scripts, passed the dataset checker and its four Python regressions, and found zero banned-container matches in `src/` and `include/`. The combined run exited 1 after running all six empty test programs. Benchmark exit 0 produced the [recorded four-row timing table](timing_results.md).

The SHA-256 hashes before and after were identical:

```text
records.csv  219C595EFDFF3D2094A29173701E8F199CABA8C9690C21C460F728E973037CF9
edges.csv    ECA1625AF56A4FBD371FC7DCA82ECF9358EBD8C15C71FC8EE354F2D201FB4CDE
```

### Linux sanitizers and Make

The Windows probe `g++ -std=c++17 -g '-fsanitize=address,undefined' -Iinclude tests/test_smoke.cpp -o "$env:TEMP\neurolineage_sanitizer_probe.exe"` exited 1 with `cannot find -lasan: No such file or directory` and `cannot find -lubsan: No such file or directory`. The WSL inventory contained only docker-desktop. Docker Desktop was started for this run, and the official GCC image was downloaded. Its digest was `sha256:5e927c284bf55a7dc796262e311a0703344f62f41f5621eb56843111b1d37e15`.

```powershell
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -w /work gcc:14-bookworm python3 -B tools/verify.py --sanitize
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -w /work gcc:14-bookworm python3 -B tools/verify.py --suite verification --sanitize
docker run --rm --network none --mount 'type=bind,src=D:\Neuro_Lineage\neurolineage,dst=/work,readonly' -e ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 -e UBSAN_OPTIONS=halt_on_error=1 gcc:14-bookworm sh -c 'cp -r /work /tmp/project && cd /tmp/project && make -j4 all timing && make -j4 final'
```

GCC 14.3.0, Python 3.11.2, GNU Make 4.3. The sanitizer runner used `-O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -Wall -Wextra -Wpedantic -Werror`, `ASAN_OPTIONS=detect_leaks=1:halt_on_error=1` and `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`. The normal menu and implemented checks ran with no sanitizer diagnostic. The all-suite run returned 1 on the same six zero-check programs. Make built the CLI and optimized benchmark in the disposable copy, then its clean final gate stopped at `test_hash` after smoke and list passed. The program printed `passed 0, failed 0` and returned 1. Make reported `[Makefile:38: fresh] Error 2`. The portable runner continues past individual failures to enumerate every affected file.

### Historical — Observed console flows

| Entry or branch | Inputs and observed result |
|---|---|
| Startup and invalid input | Default directory produced 38/82, console8 produced 8/8, both with zero rejected rows. Home rejected `abc` and 99. Empty search, invalid ID text, out-of-range rows, negative and oversized K prompted again. |
| Title and keyword search | On console8, `OBJECT DETECTION` gave IDs 31 then 41. `scene ana` and `analysis road` found 41. `medical imaging` gave 32 then 43. Production `Random Forests` opened 107. Back restored the search rows. |
| Miss recovery | `automatic vehicle cleaner` recognized vehicle and offered Autonomous Driving (2). Rows 1/2 opened 41/42. K listed seven sorted tags, keyword 2 opened 32/43. C opened all categories, R restarted search, 0 returned Home. `zzzquux` showed loaded keyword examples, with no group suggestion. An invalid recovery key reprinted choices. |
| Browse | Fixture layer counts were 2/1/2/3. Foundations showed Probability then Statistical Learning. Applications showed Autonomous Driving (41, 42) then Medical Imaging (43), with continuous numbering. Production sector counts were 4/2/1/3 in alphabetical order. Production paper 308 appeared under Medical Imaging. |
| Top K | Fixture Top 8 was 21, 31, 11, 12, 32, 41, 42, 43. Rank 2 opened 31. Its incoming list contained 41 and 42. Production Top 5 was 103, 102, 208, 206, 305. |
| Catalogue and ID | Each catalogue rejected a row past its end and opened its final row. On console8 row 8 opened ID 43. ID 999 missed and left the ID prompt available. A hit opened details and Back restored that prompt. Search, browse, Top K and catalogue returned byte-identical row screens. |
| References | Fixture 41 reached 3 distinct references over two hops, and 43 reached 4 over three. Paper 12 had none. Production 410 reached 307/309/310, then 207/208, then 102/103. Its path to 102 was `410 -> 307 -> 208 -> 102`. |
| Citing Papers | Fixture 21 had 3 direct and 5 total citing papers. Paper 41 had none. Production 307 had 6 direct citing papers, including 410. |
| Compare | Fixture 41 versus 43 through either search or grouped browse gave shared IDs 21 and 11. The paths to 11 were `41 -> 21 -> 11` and `43 -> 32 -> 21 -> 11`. Self-selection prompted again, comparison with 12 gave zero, and Cancel restored 41. Production 410 versus 404 gave 7 shared references. |
| Diagnostics | Sample production list/hash probes agreed for IDs 101 (1/1 nodes), 302 (20/2), 410 (38/4) and missing 411 (38/3). The forced chain had three entries in bucket 2. ID 14 hit after two probes and 20 missed after three. Timing option 3 matched the entire recorded table on both datasets. |
| Custom path, bad rows and EOF | A path containing a space loaded. Missing records stopped before Home with exit 1. Header-only and single-record files worked. The damaged console8 copy rejected one duplicate paper and four edges (duplicate, unknown, self-citation, later year), leaving 8/8. EOF at a nested Compare result returned exit 0 without another Home. |
| Cycle | A same-year two-paper cycle returned only the other paper at hop one. A separate three-paper cycle returned IDs 2, 3 and stopped. |

### Historical — Handout §9 evidence by component

Counts below describe executable assertions. The handout requires at least three known-output unit cases per component and each member to write tests for their own code.

| Component | Executed cases and expected values | Assessed evidence still needed |
|---|---|---|
| 1. List / storage | `test_list` 28, `check_storage` 56. Empty head/null lookup, stable append chain 10→42→7, tail lookup/miss, 1,000 appends retaining head and tail. Loader additionally checks malformed records and accepted counts. | Abdul Moiz owns the list tests. Individual assertion authorship still needs confirmation. Loader slot executes zero checks. |
| 2. Hash | `check_hash` 57. First insertion finds the original pointer, duplicate 14 preserves size 3, collision hit 14 examines 2 nodes, miss 20 examines 3. | C's `tests/test_hash.cpp` executes zero checks. |
| 3. Graph / queue | `check_graph` 48. Sorted outgoing BFS indices 0,4,2,1,3 and DFS 0,4,2,3,1, reverse traversal reaches 5, isolated 7 gives one visit, queue wraps at capacity 2. | A's `tests/test_graph.cpp` executes zero checks. |
| 4. Track B | `check_ranking` 17, `check_ranked_catalogue` 47. Higher count wins, older year breaks a tie, smaller ID breaks a double tie. Handles empty, singleton and oversized K. Toy6 order is 1,3,2,4,5,6. | D's `tests/test_ranking.cpp` executes zero checks. |
| Integration / UI | `check_integration` 50, UI helper 57, smoke 2, three normal-CLI scripts. Single production load, 38 pointer identities, exact BFS set from 410 and exact Top 5 with counts. | E's `tests/test_integration.cpp` and `tests/test_edge_cases.cpp` execute zero checks. Team members must supply the independent hand worksheets and sign-offs. |

**Five named edge cases.** (1) Header-only CSVs load 0/0 and empty queries return. (2) Singleton ID 88 ranks first and BFS reaches no other paper. (3) A duplicate 41 is rejected, and duplicate hash insertion preserves the original pointer. (4) Missing 999 leaves lookup available. (5) IDs 11/14/17 collide in bucket 2, retain all entries and allow a full-chain miss. All five ran in independent drivers or the normal CLI. Member-owned edge-case evidence remains open.

### Historical — Submission checklist

**Verified**

- [x] All four components integrated on the frozen production dataset, with all 38 hash pointers equal to the corresponding list node.
- [x] All six menu options and all three detail actions exercised. Grouped selection, recovery, caller restoration, invalid input, alternate directory and nested EOF replayed.
- [x] Four-size optimized lookup experiment measured and cross-checked against the actual Diagnostics screen and submission documents.
- [x] Known-output independent cases for all four components and all five required edges. Fixed-reference BFS and Top 5 checks pass on the same dataset.
- [x] Warning-clean native and Linux builds, banned-container scan, sanitized normal CLI and implemented regressions, including leak detection.
- [x] Report, three labelled citation arrows, executable demo path and cycle viva example prepared.

**Failed checks**

- [ ] Six course test files return 1 with zero assertions. The aggregate suite and Make final gate remain red.
- [ ] Native MinGW sanitizer linkage failed for missing libasan and libubsan. Linux supplied the runtime coverage.

**Evidence the team must supply**

- [ ] Member-owned tests for each component, edge cases and integration. Rerun the assessed and final gates after those tests exist.
- [ ] Independent human BFS and Top 5 calculations, names, dates and cross-check in [hand answers](../data/expected/hand_answers.md).
- [x] Team confirmed the five registered roles.
- [ ] Each member must supply their name, registration number, first-person contribution, individual lab provenance and commit/PR/checkpoint evidence.
- [ ] Each member should identify personally authored work and acknowledge assistance in their contribution statement under the professor-confirmed scope reported by the team.
- [ ] Named human citation spot-checks, delivery of the presentation/live demo and each member's individual viva.
