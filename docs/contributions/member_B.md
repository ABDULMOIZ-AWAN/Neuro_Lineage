# Abdul Moiz — Storage and record loading

*Draft for member review, based on the agreed role.*

I’m responsible for loading accepted paper records into the linked list and keeping them in input order. In `src/loader.cpp`, `loadRecords` adds records to the store implemented in `src/linked_list.cpp`. A paper’s node keeps the same address as later papers are appended. That lets Mohammed’s index return the original node and Faeza’s ranking reorder pointers while preserving catalogue order. My test responsibilities cover the list and the record-loading side of the shared loader tests, including what happens to the first record when an ID appears twice.

[linked_list.cpp](../../src/linked_list.cpp) · [loader.cpp](../../src/loader.cpp) · [test_list.cpp](../../tests/test_list.cpp) · [test_loader.cpp](../../tests/test_loader.cpp)

Personal work, lab provenance and commit or PR references await member confirmation.

CMS ID: 541687
