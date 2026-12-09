#ifndef LINKED_LIST_H
#define LINKED_LIST_H
// Component owner: Abdul Moiz.

#include "record.h"

// Component 1: singly linked list with a tail pointer.
struct ListNode {
    Record rec;
    ListNode* next;
};

class RecordList {
    ListNode* head;
    ListNode* tail;
    int count;

public:
    RecordList();
    ~RecordList();
    RecordList(const RecordList&) = delete;
    RecordList& operator=(const RecordList&) = delete;

    ListNode* insertTail(const Record& r);  // Constant link work plus copying title and keywords.
    ListNode* findById(int id) const;       // O(n), best Omega(1); null if absent
    ListNode* first() const;
    int size() const;
};

#endif
