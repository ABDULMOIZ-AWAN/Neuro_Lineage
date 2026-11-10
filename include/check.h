// Component owner: Owais bin Fahim (test harness).
#ifndef CHECK_H
#define CHECK_H

#include <iostream>

// Tiny test helper (no external framework). Usage:
//   CHECK(list.size() == 6);
//   return checkSummary();   // at the end of main()

namespace check_detail {
inline int passed = 0;
inline int failed = 0;
}

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (cond) {                                                              \
            ++check_detail::passed;                                              \
            std::cout << "PASS: " #cond "\n";                                    \
        } else {                                                                 \
            ++check_detail::failed;                                              \
            std::cout << "FAIL: " #cond " (" << __FILE__ << ":" << __LINE__ << ")\n"; \
        }                                                                        \
    } while (0)

// Prints the totals and returns 0 only when at least one check passed and none failed.
inline int checkSummary() {
    std::cout << "passed " << check_detail::passed << ", failed " << check_detail::failed << "\n";
    if (check_detail::passed + check_detail::failed == 0) {
        std::cout << "WARNING: no checks ran, so nothing was tested\n";
    }
    return check_detail::passed > 0 && check_detail::failed == 0 ? 0 : 1;
}

#endif
