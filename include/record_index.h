// Component owner: Mohammed Abdullah.
#ifndef RECORD_INDEX_H
#define RECORD_INDEX_H

struct ListNode;

struct LookupResult {
    ListNode* node;
    int bucket;       // -1 when no bucket applies
    int chainLength;
    int examined;
};

// Optional borrowed index. Successful insertion stores the supplied node address.
class RecordIndex {
public:
    virtual ListNode* find(int id) const = 0;
    // Scan-only checkpoint adapters have no hash metrics.
    virtual LookupResult lookup(int id) const { return {find(id), -1, 0, 0}; }
    virtual bool insert(int id, ListNode* node) = 0;
protected:
    ~RecordIndex() = default;
};

#endif
