# Attributions

## Responsibility and authorship

- **Abdul Moiz (B, CMS ID 541687) | Storage and record loading.** I own the linked list and the part of the CSV loader that appends accepted papers in input order. My list and loader tests check that appending a paper preserves earlier node addresses and that a duplicate ID leaves the first record intact.
- **Mohammed Abdullah (C, CMS ID 543896) | Validation and lookup.** My component indexes papers by ID, validates citations and compares hash lookup times with a list scan. My hash tests cover IDs that share a bucket. My part of the loader tests checks that a citation with a missing endpoint is rejected.
- **Abdullah Sethi (A, CMS ID 541476) | Graphs and traversals.** I own the citation graph, its queue and the breadth-first and depth-first traversals. My graph tests cover shortest citation paths and check that traversal stops when citations form a cycle.
- **Faeza Aamir (D, CMS ID 541330) | Ranking.** My component uses merge sort to rank papers by citation count, breaking ties by earlier year and then smaller ID. My ranking tests cover both tie-breaks and check the results when K is zero or exceeds the catalogue size.
- **Owais bin Fahim (E, CMS ID 542343) | Testing and integration.** I own the end-to-end check that loads 38 papers and 82 citations, verifies that ID lookups return the original list nodes, and checks the traversal from paper 410 and the Top 5 on that same catalogue. My edge-case suite also covers empty and single-paper datasets.

