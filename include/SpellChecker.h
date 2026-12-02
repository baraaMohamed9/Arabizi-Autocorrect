#ifndef SPELLCHECKER_H
#define SPELLCHECKER_H

#include <string>
#include <vector>
#include "HashTable.h"

enum class WordStatus {
    Correct,
    Variant,
    Unknown
};

struct Suggestion {
    std::string word;
    int frequency;
    double score;
};

struct WordResult {
    std::string token;
    WordStatus status;
    std::string preferred;
    std::vector <Suggestion> suggestions;
};

struct SentenceResult {
    std::string text;
    std::vector <WordResult> words;
};

struct FileCheckResult {
    bool opened;
    std::string error;
    std::vector <SentenceResult> sentences;
};

struct OpStatus {
    bool ok;
    std::string message;
};

struct LoadResult {
    bool ok;
    int loaded;
    int skippedCount;
    std::string error;
};

struct AutocompleteResult {
    bool valid;
    std::string error;
    std::vector <std::string> words;
};

// TODO: Add top-of-class comment explaining what SpellChecker represents and its responsibilities (A2-R37)
class SpellChecker {
public:

    LoadResult loadDictionary (const std::string& path);
    OpStatus saveDictionary (const std::string& path) const;

    SentenceResult checkSentence (const std::string& line);
    FileCheckResult checkFile (const std::string& path);

    std::vector <Suggestion> getSuggestions (const std::string& token) const;
    AutocompleteResult autocomplete (const std::string& prefix) const;

    OpStatus addWord (const std::string& spelling, int frequency = 1);
    OpStatus deleteWord (const std::string& spelling);
    OpStatus updatePreferredSpelling (const std::string& oldSpelling, const std::string& newSpelling);

    TableStats getTableStats () const;

    static std::string normalize (const std::string& word);
    static std::vector <std::string> tokenize (const std::string& line);

private:
    static void sortSuggestions (std::vector <Suggestion>& v);
    static void sortEntriesByFrequency (std::vector <DictEntry>& v);

    HashTable table_;
};

#endif