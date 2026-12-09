#ifndef HASH_TABLE_H
#define HASH_TABLE_H
// Component owner: Mohammed Abdullah.

#include "linked_list.h"
#include "record_index.h"

// Component 2: hash table with separate chaining.
// Entries point at the SAME list nodes (nothing is copied).
struct HashEntry {
    int id;
    ListNode* node;
    HashEntry* next;
};

class HashTable : public RecordIndex {
    struct Bucket {
        HashEntry* head;
        int length;
    };
    Bucket* buckets;
    int m;
    int count;
    int hash(int id) const { return id % m; }

public:
    explicit HashTable(int tableSize);  // default use 101; size 1 or 2 forces collisions
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(int id, ListNode* node) override;  // false if id already present
    ListNode* find(int id) const override;         // null if absent
    LookupResult lookup(int id) const override;
    int size() const;
    int bucketLength(int b) const;        // shows the forced collision
};

#endif
