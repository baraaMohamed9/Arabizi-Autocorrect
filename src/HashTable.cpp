#include "HashTable.h"

HashTable::HashTable(int initialSize)
{
    if (initialSize <= 0)
        initialSize = 503;  // default size

    slots_.resize(initialSize); // resize in case table needs adjusting
}

bool HashTable::insert (const DictEntry& entry)
{
    if (entry.frequency < 1)  // reject non-positive frequencies
        return false;
    
    double loadFactor = static_cast<double>(activeCount_ + tombstoneCount_) / slots_.size();

    if (loadFactor >= 0.7)
        resize();
    
    int size = slots_.size();
    int home = hash(entry.normalizedForm); // Hashes all variants to the same slot based on normal form
    int firstDeleted = -1;
    int emptySlot = -1;

    // Linear probing
    for (int i = 0; i < size; i++) {
        int idx = (home + i) % size;

        const DictEntry &slot = slots_[idx];

        if (slot.frequency == 0) {
            emptySlot = idx;
            break;
        }

        if (slot.frequency == -1) {
            if (firstDeleted == -1)
                firstDeleted = idx;
        }

        else {
            if (slot.preferredSpelling == entry.preferredSpelling)
                return false;
        }
    }

    int targetIdx = (firstDeleted != -1) ? firstDeleted : emptySlot;
    
    if (targetIdx == -1)
            return false;

    if (slots_[home].frequency != 0)
        collisions_++;

    if (targetIdx == firstDeleted)
        tombstoneCount_--;

    slots_[targetIdx] = entry;
    activeCount_++;
    return true;
}

bool HashTable::remove (const std::string& preferred, const std::string& normalized)
{
    DictEntry* match = findExact(preferred, normalized);

    if (match) {
        match->frequency = -1;
        tombstoneCount_++;
        activeCount_--;
        return true;
    }

    return false;
}

// Finds an exact match of an entry
DictEntry* HashTable::findExact(const std::string& preferred, const std::string& normalized)
{
    int home = hash(normalized);
    int size = slots_.size();

    for (int i = 0; i < size; i++) {
        int idx = (home + i) % size;
        DictEntry* slot = &slots_[idx];

        if (slot->frequency == 0)
            return nullptr;

        if (slot->frequency >= 1 &&
            slot->normalizedForm == normalized &&
            slot->preferredSpelling == preferred) {
            return slot;
            }
    }

    return nullptr;
}

// Finds an entry using its normalized form
DictEntry* HashTable::findByNormalized(const std::string& normalized)
{
    int home = hash(normalized);
    DictEntry* bestMatch = nullptr;
    int size = slots_.size();

    for (int i = 0; i < size; i++) {
        int idx = (home + i) % size;
        DictEntry* slot = &slots_[idx];

        if (slot->frequency == 0)
            break;

        if (slot->frequency >= 1 && slot->normalizedForm == normalized) {
            if (bestMatch == nullptr)
              bestMatch = slot; // Choose first equivalent result if best match is not assigned
            else if (slot->frequency > bestMatch->frequency)
              bestMatch = slot; // Yeild for higher frequency since it has higher chances of matching
            else if (slot->frequency == bestMatch->frequency && slot->preferredSpelling < bestMatch->preferredSpelling)
              bestMatch = slot; // A perfect match for frequency and normalized form
        }
    }

    return bestMatch;
}

// Retrieve all entries in the table
std::vector <DictEntry> HashTable::getAllEntries() const
{
    std::vector <DictEntry> entries;
    int size = slots_.size();

    for (int i = 0; i < size; i++) {
        const DictEntry& slot = slots_[i];

        if (slot.frequency > 0)
            entries.push_back(slot);
    }

    return entries;
}

TableStats HashTable::getStats() const
{
    // Record current stats
    TableStats tableStats;
    tableStats.wordCount = activeCount_;
    tableStats.tableSize = slots_.size();
    // Only the load factor of actual active word is needed, tombstone count is not included
    tableStats.loadFactor = (tableStats.tableSize > 0) ? static_cast<double>(activeCount_) / tableStats.tableSize : 0.0;
    tableStats.totalCollisions = collisions_;

    tableStats.avgProbes = 0;
    tableStats.maxProbes = 0;
    long totalProbes = 0;

    // Counts the number of probes
    for (int i = 0; i < tableStats.tableSize; i++) {
        if (slots_[i].frequency > 0) {
            int home = hash(slots_[i].normalizedForm);
            int probes = 1 + (i - home + tableStats.tableSize) % tableStats.tableSize;
            totalProbes += probes;
            
            // increase number of probes if needed
            if (probes > tableStats.maxProbes)
                tableStats.maxProbes = probes;
        }
    }

    if (activeCount_ > 0)
        tableStats.avgProbes = static_cast<double>(totalProbes) / activeCount_;

    return tableStats;
}

// Hashing
int HashTable::hash (const std::string& key) const
{
    unsigned long long hash = 0;
    int tableSize = slots_.size();

    for (unsigned char c : key) {
        hash = (hash * 37 + c) % tableSize;
    }

    return hash;
}

// Finds the next prime number to find a new proper size
// for the table on resizing
int HashTable::nextPrime (int n) const
{
    if (n <= 2)
        return 2;
    
    int candidate = n;

    while (true) {

        bool found = true;

        for (int j = 2; j * j <= candidate; j++) {
            if (candidate % j == 0) {
                candidate++;
                found = false;
                break;
            }
        }

        if (found)
            return candidate;
    }
}

// Expands table size once load factor is hit (>= 0.7)
// declares a new slots table and starts inserting old entries 
// into the new table according to the new size
void HashTable::resize ()
{
    int newSize = nextPrime(2 * slots_.size() + 1);
    std::vector <DictEntry> oldSlots = slots_;
    slots_ = std::vector <DictEntry> (newSize);
    activeCount_ = 0;
    tombstoneCount_ = 0;
    collisions_ = 0;

    for (const DictEntry& e : oldSlots) {
        if (e.frequency > 0)
            insert(e);
    }
}