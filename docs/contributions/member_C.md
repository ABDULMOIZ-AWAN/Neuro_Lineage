# Mohammed Abdullah — Validation, lookup and hashing

*Draft for member review, based on the agreed role.*

I’m responsible for ID lookup and for validating records and citation edges. The hash table in `src/hash_table.cpp` indexes the nodes in Abdul Moiz’s list and uses separate chains when IDs share a bucket. My part of `src/loader.cpp` covers duplicate IDs and checks that both ends of a citation exist. Each accepted edge supplies Abdullah’s graph with a directed pair and adds one to the cited paper’s count for Faeza’s ranking. My scope also includes the collision cases and the hash-versus-list lookup comparison in `timing/timing.cpp`.

[hash_table.cpp](../../src/hash_table.cpp) · [loader.cpp](../../src/loader.cpp) · [test_hash.cpp](../../tests/test_hash.cpp) · [test_loader.cpp](../../tests/test_loader.cpp) · [timing.cpp](../../timing/timing.cpp)

Personal work, lab provenance and commit or PR references await member confirmation.

CMS ID: 543896
