#ifndef RANKING_H
#define RANKING_H
// Component owner: Faeza Aamir.

#include "linked_list.h"

// Component 4 (Track B): merge sort over an array of node pointers.
// Order: inDegree descending, then year ascending, then id ascending.
// id is unique, so this is a strict total order.
bool before(const ListNode* a, const ListNode* b);
// arr and tmp are distinct arrays spanning indices 0..hi. Elements in the
// inclusive range are non-null. An empty range or a singleton needs no scratch.
void mergeSort(ListNode** arr, ListNode** tmp, int lo, int hi);          // sorts arr[lo..hi]

#endif
