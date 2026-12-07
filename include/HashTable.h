#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>


/* The Hash table consists of a vector of entries,
   and each entry contains a: 1.preferred spelling 2.normalized form 3.word frequency
  - Preferred spelling is the default spelling out of all variants
  - Normalized form is the word written in pure English characters and stripped from any numbers
  - Frequency simple determines how frequently the word is used in text
  
  The hash table is responsible for: storing all entries, inserting them, deleting them, finding the best match
  either by: 1.exact result 2. normalized form
  Exact result is useful for finding a very particular word
  Find by normalized form is useful for finding suggestions for auto complete and spell checking
  
  The table expands itself once the load factor is or exceeds 70% and resizes based on the next closest prime number
  to the previous size
  
  The hashing is done by looping over each letter in the word, and keep rehasing till a final hash code is reached 
  and then the entry is registered in the table
  If the initial hashing slot is occupied, the table utilizes linear probing to find the next potential slot
*/

// Each element in the hash table 
struct DictEntry {
    std::string preferredSpelling;
    std::string normalizedForm;    
    int frequency = 0;
};

// Table status
struct TableStats {
    int wordCount;
    int tableSize;
    double loadFactor;  // Decides when to resize
    long totalCollisions;
    int maxProbes;
    double avgProbes;
};

/*
This is the hash table class that stores the words of the table and do hashing-related
operations on it (inserting\removing\getting status\etc.)
You may refer to the signatures of the functions for further understanding of the responsibilities.
*/
class HashTable {
public:
    explicit HashTable(int initialSize = 503); //503 is a defualt size. It is the next prime to 500.

    bool insert (const DictEntry& entry);
    bool remove (const std::string& preferred, const std::string& normalized);

    DictEntry* findExact(const std::string& preferred, const std::string& normalized);
    DictEntry* findByNormalized(const std::string& normalized);

    std::vector <DictEntry> getAllEntries() const;
    TableStats getStats() const;

private:
    std::vector <DictEntry> slots_;
    int activeCount_ = 0;            // Actual word count in the table
    int tombstoneCount_ = 0;         // Words that have been deleted
    long collisions_ = 0;

    int hash (const std::string& key) const;
    int nextPrime (int n) const; //To get the next prime when we resize
    void resize ();
};

#endif