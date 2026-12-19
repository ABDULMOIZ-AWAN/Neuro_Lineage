# Unais bin Fahim — Testing and integration

My responsibility is testing and integration across the four components. The production integration test loads 38 papers and 82 citations, checks that all 38 indexed IDs return their original list nodes, and verifies the path from paper 410 to 102 and the ordered Top 5 on that same catalogue. My edge-case suite covers an empty dataset, a single record, a duplicate ID, a missing lookup and a forced hash collision.

[main.cpp](../../src/main.cpp) · [test_integration.cpp](../../tests/test_integration.cpp) · [test_edge_cases.cpp](../../tests/test_edge_cases.cpp) · [verify.py](../../tools/verify.py)

**Lab reuse.** I adapted my Open-Ended Lab Task 3 checks for duplicate records and empty inputs. The project tests duplicate paper IDs and empty catalogues, then checks all four components together. [Component mapping](../attribution.md#lab-code-and-project-adaptations)

CMS ID: 542343
