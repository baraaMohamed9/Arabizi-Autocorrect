#ifndef SPELLCHECKER_H
#define SPELLCHECKER_H

#include <string>
#include <vector>
#include "HashTable.h"

// When each word is checked, it's either one of these:
enum class WordStatus {
    Correct,
    Variant,
    Unknown
};

// Suggestions that appear
struct Suggestion {
    std::string word;
    int frequency;
    int score;
};

//The result of a word checker
struct WordResult {
    std::string token; //The word itself
    WordStatus status;
    std::string preferred;
    std::vector <Suggestion> suggestions;
};

//The result of checking a sentence
struct SentenceResult {
    std::string text;
    std::vector <WordResult> words;
};

//The result of checking a file
struct FileCheckResult {
    bool opened;
    std::string error;
    std::vector <SentenceResult> sentences;
};

// Operation status
struct OpStatus {
    bool ok;             // Indicates success or failure
    std::string message;
};

//The result of loading a file
struct LoadResult {
    bool ok; //For successful loading
    int loaded; //How many words were loaded successfully
    int skippedCount; //How many words were skipped for inapplicability (ex: if its frequncy < 1)
    std::string error;
};

struct AutocompleteResult {
    bool valid;
    std::string error;
    std::vector <std::string> words; // Suggestions for potential words
};

/*
This class is responsible for the operations related to the dictionaty
and the spelling functionalities. It saves\loads the file, allows cheking
sentences/files, getting suggestions, autocompleting, adding/deleting/updating,
and the necessary implementations for the core job of sorting/normalizing/
tokenizing (divide a sentence into valid words to check)
*/
class SpellChecker {
public:

    LoadResult loadDictionary (const std::string& path);     // Reads from file
    OpStatus saveDictionary (const std::string& path) const; // Saves dictionary file after modification

    SentenceResult checkSentence (const std::string& line);  // Checks every word in input sentence
    FileCheckResult checkFile (const std::string& path);     // Checks whether the file is ready to read from 

    std::vector <Suggestion> getSuggestions (const std::string& token) const; // Reterive the suggestions
    AutocompleteResult autocomplete (const std::string& prefix) const;

    // Operations
    OpStatus addWord (const std::string& spelling, int frequency = 1);   // Accepts word input and inserts to dictionary
    OpStatus deleteWord (const std::string& spelling);                   // Accepts word input and removes it from dictionary
    // Adds an entirly new spelling to a single entry in dictionary
    OpStatus updatePreferredSpelling (const std::string& oldSpelling, const std::string& newSpelling);

    TableStats getTableStats () const; // returns table status

    static std::string normalize (const std::string& word);              // Converts any word entry to normal form
    static std::vector <std::string> tokenize (const std::string& line);

private:
    static bool isValidSingleWord(const std::string& s);
    static void sortSuggestions(std::vector<Suggestion>& v);
    static void sortEntriesByFrequency(std::vector<DictEntry>& v);

    HashTable table_;
};

#endif