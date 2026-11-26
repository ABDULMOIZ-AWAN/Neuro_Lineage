// Component owner: Faeza Aamir.
#include "ranking.h"

bool before(const ListNode* a, const ListNode* b) {
    if (a->rec.inDegree != b->rec.inDegree) return a->rec.inDegree > b->rec.inDegree;
    if (a->rec.year != b->rec.year) return a->rec.year < b->rec.year;
    return a->rec.id < b->rec.id;
}

void mergeSort(ListNode** arr, ListNode** tmp, int lo, int hi) {
    if (lo < 0 || lo >= hi || !arr || !tmp) return;
    const int mid = lo + (hi - lo) / 2;
    mergeSort(arr, tmp, lo, mid);
    mergeSort(arr, tmp, mid + 1, hi);

    int left = lo;
    int right = mid + 1;
    for (int pos = lo; pos <= hi; ++pos) {
        if (left > mid || (right <= hi && before(arr[right], arr[left]))) {
            tmp[pos] = arr[right++];
        } else {
            tmp[pos] = arr[left++];
        }
    }
    for (int pos = lo; pos <= hi; ++pos) arr[pos] = tmp[pos];
}
