#include <cassert>
#include <iostream>
#include <vector>
#include "SpellChecker.h"

int main() {
    assert(SpellChecker::normalize("3ayez") == "az");
    assert(SpellChecker::normalize("3ayz") == "az");
    assert(SpellChecker::normalize("aayez") == "az");

    assert(SpellChecker::normalize("msh") == "msh");
    assert(SpellChecker::normalize("mesh") == "msh");
    assert(SpellChecker::normalize("mish") == "msh");

    assert(SpellChecker::normalize("ya3ni") == "yany");
    assert(SpellChecker::normalize("yaani") == "yany");

    assert(SpellChecker::normalize("meeting") == "mtng");

    assert(SpellChecker::normalize("elmeeting") == "mtng");
    assert(SpellChecker::normalize("almeeting") == "mtng");
    assert(SpellChecker::normalize("elba") == "elba");
    assert(SpellChecker::normalize("bokra") == "bokra");
    assert(SpellChecker::normalize("bukra") == "bokra");
    assert(SpellChecker::normalize("3adi") == "ady");
    assert(SpellChecker::normalize("3ade") == "ady");

    std::vector<std::string> tokens = SpellChecker::tokenize("Ana 3ayz, 2026! don't 'a2ablak'");
    assert(tokens.size() == 4);
    assert(tokens[0] == "ana");
    assert(tokens[1] == "3ayz");
    assert(tokens[2] == "don't");
    assert(tokens[3] == "a2ablak");

    assert(SpellChecker::tokenize("   ... 12345 !!!  ").empty());

    std::cout << "All normalization and tokenization tests passed!\n";
    return 0;
}