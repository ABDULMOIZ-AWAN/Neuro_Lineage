# Cost of the four components

Let N be the number of papers, M the number of hash buckets, α = N/M and E the number of accepted citations. Graph indices are dense even when paper IDs are sparse.

| Component | Operations and cost | Design choice and trade-off |
|---|---|---|
| Linked list | Tail insertion uses Θ(1) pointer work and copies the record's strings. For S title and keyword bytes combined the append costs Θ(1 + S), assuming constant allocation overhead. Size is Θ(1) from the stored count. An ID scan is Θ(1) at the head and Θ(N) at the tail or on a miss. Destruction visits N nodes once with Θ(1) auxiliary space. | Each paper has a stable address for the other components. A growable array improves traversal locality and indexed access, but moving its records on growth would invalidate their pointers. Each list node costs an allocation and a link. |
| Chained hash | ID modulo M chooses a bucket in Θ(1). Expected find/insert O(1 + α) under uniform hashing, worst Θ(N) in one chain. Space Θ(M + N). | Chaining permits growth past α = 1 and exact collision diagnostics. Open addressing can improve locality and avoid per-entry allocations, but needs unused slots and a strategy for clustering. The CLI fixes M at 101. |
