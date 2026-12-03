#include <cassert>
#include <iostream>
#include "HashTable.h"

int main() {
    HashTable ht(5);
    assert(ht.insert({"invalid", "inv", 0}) == false);
    assert(ht.insert({"3ayez", "az", 10}) == true);
    assert(ht.insert({"3ayez", "az", 5}) == false);

    DictEntry* found = ht.findExact("3ayez", "az");
    assert(found != nullptr);
    assert(found->frequency == 10);

    assert(ht.insert({"3ayz", "az", 4}) == true);
    assert(ht.findByNormalized("az")->preferredSpelling == "3ayez");

    assert(ht.remove("3ayez", "az") == true);
    assert(ht.remove("3ayez", "az") == false);
    assert(ht.findExact("3ayez", "az") == nullptr);

    DictEntry* second = ht.findExact("3ayz", "az");
    assert(second != nullptr && second->frequency == 4);
    assert(ht.findByNormalized("az")->preferredSpelling == "3ayz");

    assert(ht.insert({"msh", "msh", 8}) == true);
    assert(ht.insert({"bokra", "bkr", 6}) == true);
    assert(ht.insert({"ana", "an", 12}) == true);
    assert(ht.insert({"keda", "kd", 7}) == true);

    TableStats stats = ht.getStats();
    assert(stats.tableSize == 11);
    assert(stats.wordCount == 5);
    assert(stats.maxProbes >= 1);
    assert(stats.avgProbes >= 1.0);

    assert(ht.findExact("3ayz", "az") != nullptr);
    assert(ht.findExact("msh", "msh") != nullptr);
    assert(ht.findExact("bokra", "bkr") != nullptr);
    assert(ht.findExact("ana", "an") != nullptr);
    assert(ht.findExact("keda", "kd") != nullptr);
    assert(ht.findExact("3ayez", "az") == nullptr);

    std::vector<DictEntry> all = ht.getAllEntries();
    assert(all.size() == 5);

    std::cout << "All HashTable tests passed! (Table size: " << stats.tableSize
              << ", Avg probes: " << stats.avgProbes
              << ", Max probes: " << stats.maxProbes << ")\n";
    return 0;
}