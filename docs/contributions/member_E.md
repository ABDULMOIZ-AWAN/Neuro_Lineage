# Owais bin Fahim — Testing and integration

*Draft for member review, based on the agreed role.*

I’m responsible for checking that all four components work on one catalogue. In `tests/test_integration.cpp`, the production test loads 38 papers and 82 citations, checks that every hash lookup returns the exact node held by the list, then checks the BFS result from 410 and the ordered Top 5 on that same load. My scope also covers `tests/test_edge_cases.cpp`, which exercises empty and single-record datasets, duplicate insertion, a missing ID and a forced collision. The report brings those results together with the team’s hand checks and the separate independent-suite results.

[main.cpp](../../src/main.cpp) · [test_integration.cpp](../../tests/test_integration.cpp) · [test_edge_cases.cpp](../../tests/test_edge_cases.cpp) · [verify.py](../../tools/verify.py)

Personal work, lab provenance and commit or PR references await member confirmation.

CMS ID: 542343
