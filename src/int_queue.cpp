// Component owner: Abdullah Sethi.
#include "int_queue.h"

IntQueue::IntQueue(int capacity)
    : data(capacity > 0 ? new int[capacity] : nullptr),
      cap(capacity > 0 ? capacity : 0), head(0), count(0) {}

IntQueue::~IntQueue() { delete[] data; }
bool IntQueue::push(int value) {
    if (count == cap) return false;
    data[(static_cast<unsigned>(head) + count) % cap] = value;
    ++count;
    return true;
}
bool IntQueue::pop(int& out) {
    if (!count) return false;
    out = data[head];
    head = (head + 1) % cap;
    --count;
    return true;
}
bool IntQueue::empty() const { return count == 0; }
int IntQueue::size() const { return count; }
