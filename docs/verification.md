# Project verification

## Completed contributions

- [x] **Abdullah Sethi** implemented the citation graph and its breadth-first and depth-first traversals, and tested shortest paths and cycles.
- [x] **Abdul Moiz** implemented linked-list storage and CSV record loading, and tested insertion order, stable node addresses and duplicate-record handling.
- [x] **Mohammed Abdullah** implemented hash lookup and loader validation, tested collisions and invalid citations, and measured hash lookup against a list scan.
- [x] **Faeza Aamir** implemented merge-sort ranking and Top K, and tested ranking tie-breaks and the limits on K.
- [x] **Owais bin Fahim** integrated the four components, tested all five required edge cases, and verified shared record identity, citation traversal and Top 5 on the production dataset.

## Current verification

All nine course test executables passed, covering 499 assertions. The independent suite passed all 54 cases and 457 assertions. The full Windows run exited 0 on 12 December 2026 (Week 14). The Linux sanitizer run on 7 December 2026 (Week 13) passed with no reported memory errors or leaks. [Per-file test results](test_plan.md#results-by-file)
