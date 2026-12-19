// Component owner: Unais bin Fahim (integration and verification).
#ifndef TEST_ID_ORDER_H
#define TEST_ID_ORDER_H

// Independent test helper for small arrays of paper IDs.
inline void orderIds(int* ids, int count) {
    for (int i = 1; i < count; ++i) {
        const int id = ids[i];
        int j = i;
        while (j > 0 && ids[j - 1] > id) {
            ids[j] = ids[j - 1];
            --j;
        }
        ids[j] = id;
    }
}
#endif
