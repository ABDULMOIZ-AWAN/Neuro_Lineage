# Mohammed Abdullah — Validation, lookup and hashing

I own the hash index, CSV validation, title search and keyword matching. The search normalizes case and spacing and checks for exact titles, substrings and whole words. The index looks up the original list node by paper ID and uses separate chains for IDs that land in the same bucket. Validation rejects duplicate IDs and citations with an unknown endpoint. My test responsibilities cover these cases, and my timing comparison measures hash lookup against a scan of the same list.

[title_search.h](../../include/title_search.h) and [title_search.cpp](../../src/title_search.cpp) | [hash_table.cpp](../../src/hash_table.cpp) · [loader.cpp](../../src/loader.cpp) · [test_hash.cpp](../../tests/test_hash.cpp) · [test_loader.cpp](../../tests/test_loader.cpp) · [timing.cpp](../../timing/timing.cpp)

**Lab reuse.** I adapted my Lab 13 hashing code for paper ID lookup. The project uses separate chaining and rejects duplicate IDs during loading. [Component mapping](../attribution.md#lab-code-and-project-adaptations)

CMS ID: 543896
