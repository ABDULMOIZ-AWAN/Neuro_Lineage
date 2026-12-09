# Fixtures

Small files for tests and hand-computed answers. All titles here are invented.
Check one with: python3 tools/check_dataset.py --fixture <records.csv> <edges.csv>

| Files | Use | Expected loader behaviour |
|---|---|---|
| toy6_records.csv + toy6_edges.csv | 6-record worked example | everything loads |
| sample20_records.csv + sample20_edges.csv | day-one dataset: chain, branches, in-degree ties (including layer 4 papers), one isolated paper (id 19) | everything loads |
| cycle_records.csv + cycle_edges.csv | cycle 1 -> 2 -> 3 -> 1 | loads; BFS and DFS must terminate |
| bad_dup.csv | records file with a duplicate id (2) | duplicate rejected and reported, the other lines load |
| bad_edge.csv (use toy6_records.csv) | edges with unknown ids (99) | the two bad lines rejected and reported |
| bad_dup_edge.csv (use toy6_records.csv) | a duplicate edge (4,2) and a self-loop (3,3) | both rejected and reported |
| console8/records.csv + console8/edges.csv | eight fictional papers and citations from the console walkthrough | five-column format; eight records and eight edges load in the displayed order |

Browse derives a primary heading from the first search tag and layer. The console's vocabulary reproduces the walkthrough headings without changing the five-column fixture. For example, vehicle in AI Applications displays as Autonomous Driving. Category rows keep catalogue order within each alphabetically sorted group. Legacy four-column records show Topic unavailable.
