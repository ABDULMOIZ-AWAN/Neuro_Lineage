// Component owner: Mohammed Abdullah (hash/list timing).
#include "hash_table.h"
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>

namespace {
constexpr int batchSize = 1000;
constexpr int trials = 5;

template<class Find>
double timeBatch(const int (&ids)[batchSize], Find find, std::uint64_t expected) {
    std::uint64_t sum = 0;
    const auto start = std::chrono::steady_clock::now();
    for (int id : ids) {
        const ListNode* node = find(id);
        if (node) sum += node->rec.id;
    }
    const auto stop = std::chrono::steady_clock::now();
    if (sum != expected) throw std::runtime_error("lookup checksum mismatch");
    return std::chrono::duration<double, std::nano>(stop - start).count() / batchSize;
}
}

int main() {
    std::cout << "Mean ns/lookup | 5 trials x 1000 present IDs | buckets = N/2\n\n"
              << "| Papers | Buckets | List (ns/lookup) | Hash (ns/lookup) |\n"
              << "|---:|---:|---:|---:|\n" << std::fixed << std::setprecision(2);
    std::mt19937 generator(250);
    for (int n : {100, 1000, 10000, 50000}) {
        RecordList papers;
        HashTable hash(n / 2);
        for (int id = 1; id <= n; ++id) {
            if (!hash.insert(id, papers.insertTail({id, "Paper", 2000, 1, 0, id-1}))) return 1;
        }
        std::uniform_int_distribution<int> present(1, n);
        double listTotal = 0, hashTotal = 0;
        for (int trial = 0; trial < trials; ++trial) {
            int ids[batchSize];
            std::uint64_t expected = 0;
            for (int& id : ids) {
                id = present(generator);
                expected += id;
            }
            auto scan = [&] { listTotal += timeBatch(ids, [&](int id) { return papers.findById(id); }, expected); };
            auto probe = [&] { hashTotal += timeBatch(ids, [&](int id) { return hash.find(id); }, expected); };
            if (trial % 2 == 0) { scan(); probe(); }
            else { probe(); scan(); }
        }
        std::cout << "| " << n << " | " << n / 2 << " | " << listTotal / trials
                  << " | " << hashTotal / trials << " |\n";
    }
}
