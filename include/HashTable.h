#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>

struct DictEntry {
    std::string preferredSpelling;
    std::string normalizedForm;
    int frequency = 0;
};

struct TableStats {
    int wordCount;
    int tableSize;
    double loadFactor;
    long totalCollisions;
    int maxProbes;
    double avgProbes;
};

// TODO: Add top-of-class comment explaining what HashTable represents and its responsibilities (A2-R37)
class HashTable {
public:
    explicit HashTable(int initialSize = 503);

    bool insert (const DictEntry& entry);
    bool remove (const std::string& preferred, const std::string& normalized);

    DictEntry* findExact(const std::string& preferred, const std::string& normalized);
    DictEntry* findByNormalized(const std::string& normalized);

    std::vector <DictEntry> getAllEntries() const;
    TableStats getStats() const;

private:
    std::vector <DictEntry> slots_;
    int activeCount_ = 0;
    int tombstoneCount_ = 0;
    long collisions_ = 0;

    int hash (const std::string& key) const;
    int nextPrime (int n) const;
    void resize ();
};

#endif