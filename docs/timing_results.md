# ID lookup timings

The Week 15 hash checkpoint runs from 15 to 21 December 2026. On 6 December 2026 (Week 13) the Windows x86-64 build used MSYS2 MinGW-w64 GCC 16.2.0 Rev3, C++17 and `-O2` on an Intel Core i5-1135G7. The clock was `std::chrono::steady_clock`. Each cell is the arithmetic mean wall-clock nanoseconds per successful lookup across five trials of 1,000 searches.

| Papers | Buckets | List (ns/lookup) | Hash (ns/lookup) |
|---:|---:|---:|---:|
| 100 | 50 | 73.86 | 9.14 |
| 1000 | 500 | 1452.30 | 11.74 |
| 10000 | 5000 | 23002.74 | 54.78 |
| 50000 | 25000 | 424460.70 | 71.26 |

Each size uses consecutive positive IDs in a fresh tail-appended list. The hash holds pointers into that list and has exactly N/2 buckets, two entries in every chain. A generator seeded with 250 draws uniformly from the present IDs with replacement. Each trial prepares its entire batch first, then passes the same IDs in the same order to both find methods. Which structure runs first alternates by trial. The clock brackets the lookup loop and a small ID checksum. Generation, allocation, insertion, checksum validation, printing and destruction are outside it. Each checksum must equal the sum of the requested IDs.

The list mean grew from 73.86 to 424,460.70 ns. The hash mean grew from 9.14 to 71.26 ns even though each lookup examined at most two entries. The relative trend agrees with linear scan versus expected constant probe count at fixed load. The elapsed times do not scale exactly with probe count. The working set grows and these timings include memory access and scheduling effects. The experiment covers uniformly distributed successful lookups on this host. The live collection uses 101 buckets for 38 papers.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude timing/timing.cpp src/linked_list.cpp src/hash_table.cpp -o timing_bin.exe
.\timing_bin.exe
```

On Linux run `make timing && ./timing_bin`. A repeat produces fresh numbers. Diagnostics 3 displays the recorded run embedded in `include/timing_snapshot.h` from any dataset directory. The walkthrough regression compares the displayed table with the submission documents.
