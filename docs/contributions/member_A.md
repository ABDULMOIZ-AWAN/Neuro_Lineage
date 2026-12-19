# Abdullah Sethi — Graphs, traversals and citation data

My component is the citation graph. Breadth-first search records hop counts and a parent for each reachable paper. Starting from paper 410, those parents give the shortest path to paper 102 through 307 and 208. The graph tests also cover reverse traversal and a three-paper cycle. I collected and manually verified the papers in Layer 3 and Layer 4 robotics.

[graph.cpp](../../src/graph.cpp) · [test_graph.cpp](../../tests/test_graph.cpp) · [hand_answers.md](../../data/expected/hand_answers.md)

CMS ID: 541476
