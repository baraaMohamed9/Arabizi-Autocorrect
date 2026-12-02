#include "HashTable.h"

HashTable::HashTable(int initialSize)
{
    slots_.resize(initialSize);
}

bool HashTable::insert (const DictEntry& entry)
{
    return false;
}

bool HashTable::remove (const std::string& preferred, const std::string& normalized)
{
    return false;
}

DictEntry* HashTable::findExact(const std::string& preferred, const std::string& normalized)
{
    return {};
}

DictEntry* HashTable::findByNormalized(const std::string& normalized)
{
    return {};
}

std::vector <DictEntry> HashTable::getAllEntries() const
{
    return {};
}

TableStats HashTable::getStats() const
{
    return {};
}

int HashTable::hash (const std::string& key) const
{
    return {};
}

int HashTable::nextPrime (int n) const
{
    return {};
}

void HashTable::resize ()
{

}