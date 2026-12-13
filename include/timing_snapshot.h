// Component owner: Mohammed Abdullah (hash/list timing).
#pragma once

// Captured stdout of the optimized timing executable, 6 December 2026 (Week 13).
inline constexpr char measuredTimings[] = R"timing(Mean ns/lookup | 5 trials x 1000 present IDs | buckets = N/2

| Papers | Buckets | List (ns/lookup) | Hash (ns/lookup) |
|---:|---:|---:|---:|
| 100 | 50 | 73.86 | 9.14 |
| 1000 | 500 | 1452.30 | 11.74 |
| 10000 | 5000 | 23002.74 | 54.78 |
| 50000 | 25000 | 424460.70 | 71.26 |
)timing";
