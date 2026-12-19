// Component owner: Unais bin Fahim (integration and verification).
#ifndef ARRAY_CLEANUP_H
#define ARRAY_CLEANUP_H

// Pair a local new[] with delete[] on every exit, including exceptions.
// The caller works directly with the raw array and must not delete it again.
template<class T>
class ArrayCleanup {
    T* const data;
public:
    explicit ArrayCleanup(T* data) : data(data) {}
    ~ArrayCleanup() { delete[] data; }
    ArrayCleanup(const ArrayCleanup&) = delete;
    ArrayCleanup& operator=(const ArrayCleanup&) = delete;
};

#endif
