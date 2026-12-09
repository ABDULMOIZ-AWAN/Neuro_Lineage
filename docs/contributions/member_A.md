# Abdullah Sethi — Graphs, traversals and citation data

*Draft for member review, based on the agreed role.*

My responsibility is to trace how papers cite one another. In `src/graph.cpp`, BFS follows outgoing citations to find the fewest hops to a reference, and DFS marks papers as visited so a cycle terminates. BFS uses the queue in `src/int_queue.cpp`. My part connects Mohammed’s validated citation pairs to Owais’s integration check. For paper 410, that check follows the parents back from 102 to recover the path 410 → 307 → 208 → 102. The graph unit cases and the team’s independent BFS trace fall within my role.

[graph.cpp](../../src/graph.cpp) · [test_graph.cpp](../../tests/test_graph.cpp) · [hand_answers.md](../../data/expected/hand_answers.md)

Personal work, lab provenance and commit or PR references await member confirmation.

CMS ID: 541476
