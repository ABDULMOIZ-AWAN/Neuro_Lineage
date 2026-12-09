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

Start at `RecordList::insertTail`. On an empty list, appending ID 10 allocates one node with a null next link. Both head and tail point to it and count becomes 1. Append 42: the old tail's next points to 42, tail advances, and count becomes 2. Lookup of 10 still returns the original address. In `main`, the list is created before the index and graph. When the session ends the ranking drops its pointer array, the graph and index release their own entries, then the list destructor saves each next pointer and deletes the current node. Copying the list is disabled because two shallow copies would own the same chain.

Trace a four-column input with header on line 1, `7,"Sea, ""West""",2000,1` on line 2 and `7,Replacement,2020,4` on line 3. In `loader_csv::Reader::next`, **start** begins a field, **plain** collects unquoted text, **quoted** treats a comma or newline as field data, and **closed** follows a closing quote. A second quote in closed appends one literal quote and resumes quoted text. A comma ends the closed field. The first title is `Sea, "West"` and its tags are empty. `loadRecords` finds 7 before appending line 3. It reports the path, line 3 and duplicate ID, retains the first title and continues.

- **Why save the stream position?** A quoted title may legitimately span lines. The reader remembers the start of the next physical line. If later input proves the quote malformed, it seeks back and retries that line as a fresh record. A valid following paper gets another chance to load.
- **Which test demonstrates lifetime?** T1.4 in `tests/test_list.cpp` saves the pointer for 17, appends through 1,000, checks the tail terminator and looks up 17 again. Pointer equality tests identity. The sanitizer run also exercises cleanup after scope exit.
- **Practice modification.** In a disposable standalone list, try removing by ID. Predict these outcomes before running: empty list, miss and count 0; remove the sole 10, both ends null and count 0; remove tail 42 from [10,42], tail 10 with null next and count 1. Then append 7 to catch a stale tail. A deleted node would leave dangling hash, graph and ranking pointers in the live app. Keep the exercise on an unindexed list. All four checks passed in a disposable sanitizer build.

### D · Track B merge sort and Top K

Open `before`, `mergeSort`, then `Explorer::mostCited`. For a small merge, take the sorted Toy6 halves [1,3,2] and [4,5,6]. Papers 1 and 3 each have two citations, so both beat 4's one citation. Now 2 and 4 each have one. Paper 2 (1995) precedes 4 (2000). Copy the remaining right half and the result is [1,3,2,4,5,6]. Only the scratch and ranked pointer slots change.

- **Live demo.** On production, enter `3`, then `5`. Read the IDs and counts: 103 (9), 102 (8), 208 (8), 206 (6), 305 (6). For the tie at eight, 102 is from 2011 and 208 from 2015. For the cutoff tie, 305 and 307 each have six citations and year 2016, so the smaller ID takes fifth place.
- **Does a second K trigger another sort?** The `Explorer` constructor builds the full ranking after edge loading. Menu 3 calls `topK` on that cached array and prints the requested prefix. The list continues to supply catalogue order.
- **Which test isolates the keys?** The independent “Both tie-breaks” case gives (ID, year) pairs (8,2010), (4,2010), (9,1990) equal degrees. The expected order is [9,4,8]. The year decides first place and the IDs decide the remaining two.
- **Practice modification.** In a scratch checkout change only the final comparison in `before` from smaller ID to larger ID. Predict [9,8,4] for that independent case and 307 at rank five on production. The Toy6 result stays the same because its same-count papers differ in year. Run `make -B test_ranking test_integration`, then `./test_ranking` and `./test_integration` separately. The ID tie and the production cutoff should fail. Both versions were tested in disposable copies. The reversed comparison produced 307 in fifth place, one failed ranking assertion and two failed integration assertions. Each test exited 1.

These are rehearsal prompts for the registered roles. Abdul Moiz presents storage and Faeza Aamir presents ranking. Each should identify their own decisions, edits and evidence during the viva. Both personal contribution statements still need the members' accounts.
