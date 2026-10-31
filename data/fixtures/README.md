# Fixtures

Small files for tests and hand-computed answers. All titles here are invented.
Check one with: python3 tools/check_dataset.py --fixture <records.csv> <edges.csv>

| Files | Use | Expected loader behaviour |
|---|---|---|
| toy6_records.csv + toy6_edges.csv | 6-record worked example | everything loads |
| sample20_records.csv + sample20_edges.csv | day-one dataset: chain, branches, in-degree ties (including layer 4 papers), one isolated paper (id 19) | everything loads |
| cycle_records.csv + cycle_edges.csv | cycle 1 -> 2 -> 3 -> 1 | loads; BFS and DFS must terminate |
