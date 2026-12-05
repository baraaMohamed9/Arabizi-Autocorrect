#include "SpellChecker.h"
#include <cctype>
#include <fstream>
#include <sstream>

bool isValidSingleWord(const std::string& s) {
    if (s.empty())
        return false;

    if (s.front() == '\'' || s.back() == '\'')
        return false;

    bool isValid = true;
    bool hasNonDigit = false;

    for (char c : s) {
        if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '\'')) {
            isValid = false;
            break;
        }
        
        if (!std::isdigit(static_cast<unsigned char>(c)))
            hasNonDigit = true;
    }

    return (isValid && hasNonDigit);
}

void finalizeToken (std::string& current, std::vector <std::string>& tokens) {
    while (!current.empty() && current.front() == '\'')
        current.erase(0, 1);
    while (!current.empty() && current.back() == '\'')
        current.pop_back();

    if (current.empty())
        return;

    bool hasNonDigit = false;

    for (char c : current) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            hasNonDigit = true;
            break;
        }
    }

    if (hasNonDigit)
        tokens.push_back(current);

    current.clear();
}

LoadResult SpellChecker::loadDictionary (const std::string& path)
{
    std::ifstream inFile (path);
    if (!inFile.is_open())
        return {false, 0, 0, "Could not open dictionary file."};

    int loaded = 0;
    int skipped = 0;
    std::string line;

    while (std::getline(inFile, line)) {
        if (line.find_first_not_of(" \t\r\n") == std::string::npos)
            continue;

        std::istringstream iss(line);
        std::string word;
        int freq;
        std::string extra;

        if (!(iss >> word >> freq) || (iss >> extra) || freq < 1 || !isValidSingleWord(word)) {
            skipped++;
            continue;
        }

        std::string low = "";
        for (char raw : word) {
            char c = std::tolower(static_cast<unsigned char>(raw));
            low += c;
        }

        if (table_.insert({low, normalize(word), freq}))
            loaded++;
        else
            skipped++;
    }

    return {true, loaded, skipped, ""};
}

OpStatus SpellChecker::saveDictionary (const std::string& path) const
{
    std::ofstream outFile (path);
    if (!outFile.is_open())
        return {false, "Could not open file for  writing."};

    std::vector <DictEntry> entries = table_.getAllEntries();

    for (const DictEntry& entry : entries)
        outFile << entry.preferredSpelling << " " << entry.frequency << '\n';

    return {true, "File saved successfully."};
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
    if (frequency < 1)
        return {false, "Frequency is less than one."};
    
    if (!isValidSingleWord(spelling))
        return {false, "The word has to be a single valid token."};

    std::string low = "";
    for (char raw : spelling) {
        char c = std::tolower(static_cast<unsigned char>(raw));
        low += c;
    }
    
    DictEntry entry = {low, normalize (spelling), frequency};

    if (!table_.insert(entry))
        return {false, "This word already exists."};

    return {true, "Word added successfully."};
}

OpStatus SpellChecker::deleteWord (const std::string& spelling)
{
    std::string low = "";
    for (char raw : spelling) {
        char c = std::tolower(static_cast<unsigned char>(raw));
        low += c;
    }

    if (table_.remove(low, normalize(spelling)))
        return {true, "Word removed successfully."};
    else
        return {false, "This word does not exist. Deletion failed."};
}

OpStatus SpellChecker::updatePreferredSpelling (const std::string& oldSpelling, const std::string& newSpelling)
{
    if (!isValidSingleWord(newSpelling))
        return {false, "The new spelling has to be a single valid token."};

    std::string oldLow = "";
    for (char raw : oldSpelling) {
        char c = std::tolower(static_cast<unsigned char>(raw));
        oldLow += c;
    }

    std::string newLow = "";
    for (char raw : newSpelling) {
        char c = std::tolower(static_cast<unsigned char>(raw));
        newLow += c;
    }

    DictEntry* oldEntry = table_.findExact(oldLow, normalize(oldSpelling));

    if (!oldEntry)
        return {false, "This old spelling does not exist."};

    int oldFreq = oldEntry->frequency;

    DictEntry* findNew = table_.findExact(newLow, normalize(newSpelling));

    if (findNew) {
        return {false, "This new spelling already exists."};
    }

    deleteWord (oldLow);
    DictEntry newEntry = {newLow, normalize(newSpelling), oldFreq};
    table_.insert (newEntry);
    return {true, "Spelling updated successfully."};
}

TableStats SpellChecker::getTableStats () const
{
    return {};
}

std::string SpellChecker::normalize(const std::string& word)
{
    if (word.empty())
        return "";

    int length = word.length();
    std::string s1 = "";

    for (char raw : word) {
        char c = std::tolower(static_cast<unsigned char>(raw));
        switch (c) {
            case '2': case '3': s1 += "a"; break;
            case '4': s1 += "sh"; break;
            case '5': s1 += "kh"; break;
            case '7': s1 += "h"; break;
            case '8': s1 += "gh"; break;
            case '9': s1 += "s"; break;
            default:  s1 += c; break;
        }
    }

    if (s1.size() >= 2 && s1.substr(0, 2) == "al")
        s1[0] = 'e';

    if (s1.size() >= 5 && s1.substr(0, 2) == "el")
        s1.erase(0, 2);

    std::string s2 = "";

    for (char c : s1)
        if (s2.empty() || s2.back() != c)
            s2.push_back(c);

    std::string s3 = "";
    int size = s2.size();
    for (int i = 0; i < size; i++) {
        char c = s2[i];
        bool isVowel = (c == 'e' || c == 'i' || c == 'y');
        if (isVowel && i > 0 && i < size - 1)
            continue;
        s3.push_back(c);
    }

    if (!s3.empty()) {
        char last = s3.back();
        if (last == 'e' || last == 'i' || last == 'y')
            s3.back() = 'y';
    }

    for (char& c : s3)
        if (c == 'u')
            c = 'o';

    return s3;
}

std::vector <std::string> SpellChecker::tokenize (const std::string& line)
{
    std::vector<std::string> tokens;
    std::string current;

    for (char raw : line) {

    unsigned char c = static_cast<unsigned char>(raw);

    if (std::isalnum(c) || raw == '\'')
        current.push_back(std::tolower(c));
    else
        finalizeToken(current, tokens);
    }

    finalizeToken(current, tokens);
    return tokens;
}

void SpellChecker::sortSuggestions (std::vector <Suggestion>& v)
{
    
}

void SpellChecker::sortEntriesByFrequency (std::vector <DictEntry>& v)
{

}