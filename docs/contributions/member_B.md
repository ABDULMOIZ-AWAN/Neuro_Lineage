# Abdul Moiz — Storage and record loading

My component is the linked list and the record-loading side of the CSV loader. Accepted papers stay in input order, and each paper keeps its original node address as the list grows. The storage tests check that an early node keeps its address after 1,000 insertions and that loading a duplicate ID preserves the first record. I collected and manually verified the papers in Layer 1 and Layer 4 self-driving.

[linked_list.cpp](../../src/linked_list.cpp) · [loader.cpp](../../src/loader.cpp) · [test_list.cpp](../../tests/test_list.cpp) · [test_loader.cpp](../../tests/test_loader.cpp)

CMS ID: 541687
