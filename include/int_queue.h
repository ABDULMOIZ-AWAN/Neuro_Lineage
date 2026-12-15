#ifndef INT_QUEUE_H
#define INT_QUEUE_H
// Component owner: Abdullah Sethi.

// Hand-built circular queue of ints, used by BFS.
// Capacity is fixed at construction (n is enough because each node is enqueued once).
// Capacity 0 must be safe: push returns false, pop returns false.
class IntQueue {
    int* data;
    int cap;
    int head;
    int count;

public:
    explicit IntQueue(int capacity);
    ~IntQueue();
    IntQueue(const IntQueue&) = delete;
    IntQueue& operator=(const IntQueue&) = delete;

    bool push(int value);  // false if full
    bool pop(int& out);    // false if empty
    bool empty() const;
    int size() const;
};

#endif
