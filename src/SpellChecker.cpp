#include "SpellChecker.h"

LoadResult SpellChecker::loadDictionary (const std::string& path)
{
    return {};
}

OpStatus SpellChecker::saveDictionary (const std::string& path) const
{
    return {};
}

SentenceResult SpellChecker::checkSentence (const std::string& line)
{
    return {};
}

FileCheckResult SpellChecker::checkFile (const std::string& path)
{
    return {};
}

std::vector <Suggestion> SpellChecker::getSuggestions (const std::string& token) const
{
    return {};
}

OpStatus SpellChecker::addWord (const std::string& spelling, int frequency)
{
    return {};
}

OpStatus SpellChecker::deleteWord (const std::string& spelling)
{
    return {};
}

OpStatus SpellChecker::updatePreferredSpelling (const std::string& oldSpelling, const std::string& newSpelling)
{
    return {};
}

TableStats SpellChecker::getTableStats () const
{
    return {};
}

std::string SpellChecker::normalize (const std::string& word)
{
    return {};
}

std::vector <std::string> SpellChecker::tokenize (const std::string& line)
{
    return {};
}

void SpellChecker::sortSuggestions (std::vector <Suggestion>& v)
{
    
}

void SpellChecker::sortEntriesByFrequency (std::vector <DictEntry>& v)
{

}