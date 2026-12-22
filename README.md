# NeuroLineage

Team 2 · CS-250 Data Structures and Algorithms · BSAI-2K25-A · Fall 2026 · SEECS, NUST

NeuroLineage is a C++17 console program for exploring **38 research papers and 82 citations**. Search for a paper, trace its references, find papers that cite it, compare two reading lists or rank papers by citation count.

- [Records](data/records.csv) use `id,title,year,layer,keywords`. A paper can have several tags separated by semicolons. The loader also accepts older four-column files without keywords.
- [Edges](data/edges.csv) use `citing_id,cited_id`. Each row represents one directed, unweighted citation from the first paper to the second. The loader counts incoming citations within this collection.

## Team roles

| Role | Member            | CMS ID | Responsibility                                                          |
| ---- | ----------------- | ------ | ----------------------------------------------------------------------- |
| A    | Abdullah Sethi    | 541476 | Citation data, graph, queue, BFS and DFS                                |
| B    | Abdul Moiz        | 541687 | Linked list and CSV record loading                                      |
| C    | Mohammed Abdullah | 543896 | Input validation, hash lookup, title and keyword search, lookup timings |
| D    | Faeza Aamir       | 541330 | Merge sort, ranking and Top K queries                                   |
| E    | Unais bin Fahim   | 542343 | Console integration, edge cases and integration tests                   |

## Components

| # | Component                                                                      | Main implementation files                                                                               |
| - | ------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------- |
| 1 | Store papers in CSV order in a singly linked list with a tail pointer          | [linked_list.cpp](src/linked_list.cpp), [loader.cpp](src/loader.cpp), [loader_csv.cpp](src/loader_csv.cpp) |
| 2 | Validate records and citations and look up paper IDs with a chained hash table | [hash_table.cpp](src/hash_table.cpp), [loader.cpp](src/loader.cpp)                                        |
| 3 | Follow outgoing and incoming citations using BFS and DFS on adjacency lists    | [graph.cpp](src/graph.cpp), [int_queue.cpp](src/int_queue.cpp)                                            |
| 4 | Rank papers with merge sort and return the top K results (Track B)             | [ranking.cpp](src/ranking.cpp)                                                                           |

[record.h](include/record.h) defines the shared `Record`. [main.cpp](src/main.cpp) loads the catalogue and starts the [console](src/console.cpp). The hash table, graph and ranking all point to the original list nodes. Ranking breaks ties by earlier publication year, then smaller paper ID.

## Folder layout

```text
src/        C++ implementations and program entry point
include/    Headers, shared record type and test helpers
tests/      Component, loader, console, edge-case and integration tests
data/       Production CSVs, test fixtures, sources and expected answers
docs/       Design report, worksheets, test plan and demonstration
tools/      Verification runner, independent checks and dataset utilities
timing/     Hash lookup versus linked-list benchmark
Makefile    Linux build and test targets
```

[Design report](report.pdf) | [Presentation](slides.pdf) | [Report source](docs/report.md) · [Console demo](docs/demo.md) · [Verification](docs/verification.md) · [Worksheets](data/expected/hand_answers.md#comparison-and-member-verification) · [Data sources](data/SOURCES.md)

## Build and run

Use `g++` with C++17 support. Run commands from the directory containing this README so `-Iinclude` finds the headers and the program can open `data/`.

### Windows PowerShell with MinGW GCC

```powershell
$sources = (Get-ChildItem -LiteralPath src -Filter '*.cpp' -File).FullName
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude $sources -o neurolineage.exe
.\neurolineage.exe
```

### Linux or WSL with GNU Make

```sh
make
./neurolineage
```

The default run loads 38 papers and 82 citations with zero rejected rows. To try the smaller example, pass `data/fixtures/console8` as the program's only argument.

### Try two queries

1. Choose **5** to look up paper **410**, then **1** to explore references. BFS finds seven other papers. The shortest path to 102 is `410 → 307 → 208 → 102`.
2. Back at the main menu, choose **3** and enter **5**. The top five paper IDs are `103, 102, 208, 206, 305` with `9, 8, 8, 6, 6` citations respectively.

## Coding conventions

- Use `snake_case` filenames, `PascalCase` types such as `RecordList` and `camelCase` functions such as `loadRecords`. Indent with four spaces.
- Keep public declarations in `include/` and implementations in `src/`. Protect headers with include guards or `#pragma once`.
- Implement the four components without STL containers. Use `std::string` for text and standard streams for input and output.
- Keep ownership explicit. `RecordList` owns the nodes and must outlive every component that holds pointers to them.
- Compile with `-Wall -Wextra -Wpedantic` and resolve warnings before submitting changes.

## Run the tests

Each C++ test has its own `main` and uses `CHECK(condition)` and `checkSummary()` from [check.h](include/check.h). The nine test programs contain **499 assertions**. Some loader tests intentionally print rejection messages for invalid input.

- [Edge cases](tests/test_edge_cases.cpp) cover an empty dataset, a single record, a duplicate ID, a missing ID and a forced hash collision.
- [Integration](tests/test_integration.cpp) checks all 38 indexed records against the linked list, then verifies the BFS result from paper 410 and the Top 5 against the [expected answers](data/expected/hand_answers.md).

Use Python 3 to run the tests. On Linux or WSL, substitute `python3` for `python`.

```sh
python -B tools/verify.py --suite assessed
python -B tools/verify.py --suite cases
```

The first command runs the nine C++ test programs. The second runs an independent set of 54 scenarios with 457 assertions. The [test plan](docs/test_plan.md#reproduce) covers the additional console and dataset checks.

| Linux or WSL command            | Purpose                                                                                          |
| ------------------------------- | ------------------------------------------------------------------------------------------------ |
| `make tests`                  | Run the independent scenarios and C++ tests with AddressSanitizer and UndefinedBehaviorSanitizer |
| `make final`                  | Rebuild the tests, run the checks and scan for banned containers and unfinished code             |
| `make timing && ./timing_bin` | Repeat the lookup benchmark                                                                      |
| `make clean`                  | Remove the program, test binaries and benchmark executable                                       |

## Measured lookup time

Choose **6** and then **3** in the console to see the recorded results. Each value is the mean time per successful lookup over five trials of 1,000 IDs. The two structures received the same queries.

| Papers | Buckets | List (ns/lookup) | Hash (ns/lookup) |
|---:|---:|---:|---:|
| 100 | 50 | 73.86 | 9.14 |
| 1000 | 500 | 1452.30 | 11.74 |
| 10000 | 5000 | 23002.74 | 54.78 |
| 50000 | 25000 | 424460.70 | 71.26 |

At 50,000 papers, the linked list took 424,460.70 ns per lookup and the hash table took 71.26 ns. The benchmark used one bucket for every two papers. See the [benchmark method](docs/timing_results.md) and [complexity table](docs/complexity_table.md).

## Team workflow and milestones

Each team member completed their assigned part of the project.

### Project calendar

| Week | Milestone                                                                                        |
| ---- | ------------------------------------------------------------------------------------------------ |
| 8    | Register roles, select Domain B and Track B, agree on the record format and prepare Sample20     |
| 10   | Freeze the dataset ahead of the Week 11 checkpoint                                               |
| 11   | Demonstrate linked-list storage, loading and validation                                          |
| 13   | Demonstrate ranking on the shared catalogue                                                      |
| 15   | Compare hash lookup with list search and demonstrate a forced collision                          |
| 16   | Demonstrate graph traversal and integration, submit the report and slides, and complete the viva |

[GitHub repository](https://github.com/ABDULMOIZ-AWAN/Neuro_Lineage)
