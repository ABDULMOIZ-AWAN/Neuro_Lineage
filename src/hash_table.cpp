// Component owner: Mohammed Abdullah.
#include "hash_table.h"

HashTable::HashTable(int tableSize)
    : buckets(tableSize > 0 ? new Bucket[tableSize]{} : nullptr),
      m(tableSize > 0 ? tableSize : 0), count(0) {}

HashTable::~HashTable() {
    for (int i = 0; i < m; ++i) {
        HashEntry* entry = buckets[i].head;
        while (entry) {
            HashEntry* next = entry->next;
            delete entry;
            entry = next;
        }
    }
    delete[] buckets;
}

bool HashTable::insert(int id, ListNode* node) {
    if (!m || id <= 0 || !node || node->rec.id != id) return false;
    Bucket& bucket = buckets[hash(id)];
    HashEntry** link = &bucket.head;
    while (*link) {
        if ((*link)->id == id) return false;
        link = &(*link)->next;
    }
    *link = new HashEntry{id, node, nullptr};
    ++bucket.length;
    ++count;
    return true;
}

ListNode* HashTable::find(int id) const {
    if (!m || id <= 0) return nullptr;
    const int b = hash(id);
    for (HashEntry* e = buckets[b].head; e; e = e->next) {
        if (e->id == id) return e->node;
    }
    return nullptr;
}

int HashTable::size() const { return count; }
