#include "SpellChecker.h"

//Check if the prefix of the word matches the prefix given
bool checkMatch(const std::string& word, const std::string& prefix)
{
    if (word.size() < prefix.size())
        return false;

    for (int i = 0; i < prefix.size(); i++) {
        if (word[i] != prefix[i])
            return false;
    }

    return true;
}

AutocompleteResult SpellChecker::autocomplete(const std::string& prefix) const
{
    //Guard (to avoid invalid entries)
    if (!isValidSingleWord(prefix))
        return {false, "Invalid prefix.", {}};

    //Lowering the prefix so comparing with lower-cased words works as desired
    std::string lowPrefix = "";
    for (char raw : prefix)
        lowPrefix += std::tolower(static_cast<unsigned char>(raw));

    std::vector<DictEntry> allEntries = table_.getAllEntries();
    std::vector<DictEntry> matches;

    for (const DictEntry& entry : allEntries) {
        if (checkMatch(entry.preferredSpelling, lowPrefix)) {
            matches.push_back(entry);
        }
    }

    sortEntriesByFrequency(matches);

    
    //Getting the best 5 matches if they are more than that
    int limit = (matches.size() > 5) ? 5 : matches.size();
    
    std::vector<std::string> topWords;
    
    for (int i = 0; i < limit; i++)
        topWords.push_back(matches[i].preferredSpelling);

    return {true, "", topWords};
}