// Component owner: Abdul Moiz.
#include "linked_list.h"

#include <limits>
#include <stdexcept>

RecordList::RecordList() : head(nullptr), tail(nullptr), count(0) {}

RecordList::~RecordList() {
    while (head != nullptr) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

ListNode* RecordList::insertTail(const Record& r) {
    if (count == std::numeric_limits<int>::max()) {
        throw std::length_error("RecordList size exceeds int range");
    }
    // Finish copying the record before changing either end of the list.
    ListNode* node = new ListNode{r, nullptr};
    if (tail == nullptr) head = node;
    else tail->next = node;
    tail = node;
    ++count;
    return node;
}

ListNode* RecordList::findById(int id) const {
    for (ListNode* node = head; node != nullptr; node = node->next) {
        if (node->rec.id == id) return node;
    }
    return nullptr;
}

ListNode* RecordList::first() const { return head; }
int RecordList::size() const { return count; }
