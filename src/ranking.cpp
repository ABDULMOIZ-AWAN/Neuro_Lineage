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

void buildRanking(const RecordList& list, ListNode** sorted) {
    int n = 0;
    for (ListNode* node = list.first(); node; node = node->next) sorted[n++] = node;
    if (n < 2) return;
    ListNode** scratch = new ListNode*[n];
    mergeSort(sorted, scratch, 0, n - 1);
    delete[] scratch;
}

int topK(ListNode** sorted, int n, int k, ListNode** out) {
    if (!sorted || !out || n <= 0 || k <= 0) return 0;
    const int count = k < n ? k : n;
    for (int i = 0; i < count; ++i) out[i] = sorted[i];
    return count;
}
