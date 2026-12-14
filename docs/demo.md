# Live presentation and demo

Allow about four minutes. Start in the live project directory with `.\neurolineage.exe` on Windows or `./neurolineage` on Linux. Enter each listed value on its own line. The production walkthrough in `tools/check_walkthrough.py` replays this sequence and checks the path, overlap, incoming edge, ranking and collision.

1. **Search and browse (40 seconds).** Enter `1, SegMarsViT, 1` to open paper 410 from a title search. Enter `0, 0, 0` to return Home, then `2, 4` to see the four application sectors (4, 2, 1 and 3 papers in display order). Enter `0, 0` to return Home. Home reports 38 papers and 82 citations. The list owns every paper. The index, graph and ranking refer to those same nodes. Each directed edge runs from a citing paper to a cited paper.
2. **Follow a reference (45 seconds).** Enter `5, 410, 1`. Read the ID 102 row aloud as **410 cites 307, 307 cites 208, 208 cites 102**. This is the diagram in the report. The screen has seven distinct references across three hops. Enter `0` to restore paper 410.
3. **Compare (45 seconds).** Enter `3, 1, Multi-Task Visual Perception, 1` to pick paper 404 through search. The two papers share seven reachable references. At shared ID 307, point to `410 -> 307` and `404 -> 307`. Enter `0, 0` to return to the ID prompt.
4. **Reverse the direction (30 seconds).** Enter `307, 2`. Six papers cite 307 directly, including 410. Read `307 <- 410` as “410 cites 307.” Enter `0, 0, 0` to return Home.
5. **Rank the reading list (30 seconds).** Enter `3, 5`. IDs 103, 102, 208, 206 and 305 have 9, 8, 8, 6 and 6 direct citations. The two eights are ordered by year. Enter `0`.
6. **Resolve a collision (30 seconds).** Enter `6, 2`. The temporary three-bucket index puts 11, 14 and 17 in bucket 2. The hit on 14 examines two entries. The miss on 20 examines all three. Enter `0, 0, 0` to exit.

**Replay from the project root.** Run `python -B tools/check_walkthrough.py .\neurolineage.exe` and `python -B tools/check_graph_console.py .\neurolineage.exe`. Both invoke the normal CLI and check the displayed IDs and results in order.

**Viva follow-up (30 seconds).** Trace the fixture `1 → 2 → 3 → 1`. DFS marks each vertex before recursion, so the final edge finds 1 already visited and the calls return in reverse order. Outgoing BFS from 1 shows only 2 at hop one and 3 at hop two. `python -B tools/check_graph_console.py .\neurolineage.exe` runs the cycle live from a temporary dataset directory. The independent C++ graph driver also checks DFS order on a graph with a cycle and a diamond.

**Alternate Compare route.** Start with `.\neurolineage.exe data/fixtures/console8`. Enter `2, 4, 1, 3, 2, 4, 3`. Road Scene Analysis and Clinical Scan Analysis share IDs 21 and 11. Back once restores Road Scene Analysis. Back again restores the grouped Applications list with the same three row numbers.

### B · Storage and record loading
