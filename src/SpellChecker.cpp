#include "SpellChecker.h"
#include <cctype>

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