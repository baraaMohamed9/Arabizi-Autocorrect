#include "SpellChecker.h"
#include <cctype>
#include <fstream>
#include <sstream>
#include <algorithm>

// Validates whether this is one single word or not
// in order to avoid adding two words into one entry
// or dealing with invalid input
bool SpellChecker::isValidSingleWord(const std::string& s) {
    if (s.empty())
        return false;

    if (s.front() == '\'' || s.back() == '\'')
        return false;

    bool isValid = true;
    bool hasNonDigit = false;

    for (char c : s) {  // Rejects any punctuation if it's not a letter or number
        if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '\'')) {
            isValid = false;
            break;
        }
        
        if (!std::isdigit(static_cast<unsigned char>(c)))
            hasNonDigit = true;
    }

    // Records the status of an entry of whether it's actually
    // a valid word and if it has any numeric letters
    return (isValid && hasNonDigit);
}

void finalizeToken (std::string& current, std::vector <std::string>& tokens) {
    while (!current.empty() && current.front() == '\'') //If the first char is '
        current.erase(0, 1);
    while (!current.empty() && current.back() == '\'') //If the last char is '
        current.pop_back();

    if (current.empty())
        return;

    bool hasNonDigit = false; //If the word consists of only numbers (ex: 2026)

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

// Swappers

void swapCand (Suggestion& a, Suggestion& b)
{
    Suggestion temp = a;
    a = b;
    b = temp;
}

void swapEntry (DictEntry& a, DictEntry& b)
{
    DictEntry temp = a;
    a = b;
    b = temp;
}

// Returns the 'distance' (how close is one word to another) in order to evaluate
// how close is an unknown (or incomplete) word to any entry in the dictionary
int editDistance(const std::string& a, const std::string& b)
{
    int m = static_cast<int>(a.size());
    int n = static_cast<int>(b.size());

    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

    for (int i = 0; i <= m; i++)
        dp[i][0] = i;
    for (int j = 0; j <= n; j++)
        dp[0][j] = j;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                int delOp = dp[i - 1][j];
                int insOp = dp[i][j - 1];
                int subOp = dp[i - 1][j - 1];
                dp[i][j] = 1 + std::min({delOp, insOp, subOp});
            }
        }
    }

    return dp[m][n];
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

std::vector <Suggestion> SpellChecker::getSuggestions (const std::string& token) const
{
    std::vector<DictEntry> entries = table_.getAllEntries();
    std::string normInput = normalize(token);

    std::string lowInput = "";
    for (char raw : token)
        lowInput += std::tolower(static_cast<unsigned char>(raw));

    //If the word is too short, distance of 1 fits better; otherwise, it is 2
    int maxDist = (normInput.size() <= 3) ? 1 : 2;

    std::vector<Suggestion> candidates;
    for (const DictEntry& entry : entries) {
        int normDist = editDistance(normInput, entry.normalizedForm);
        if (normDist <= maxDist) {
            //rawDist calculates the distance needed to move from the word entered to
            //entry's preferred spelling, while normDist calculates the distance needed to
            //move from the norm of the word written to the norm of the entry, and
            //the latter is prioritized (*10) because it understands arabizi and gets the
            //word closest to the user's input in pronunciation other than just letters.
            int rawDist = editDistance(lowInput, entry.preferredSpelling);
            int totalScore = normDist * 10 + rawDist;
            candidates.push_back({entry.preferredSpelling, entry.frequency, totalScore});
        }
    }

    sortSuggestions (candidates);

    std::vector <Suggestion> validCandidates;
    int size = (candidates.size() > 5) ? 5 : candidates.size();
    
    for (int i = 0; i < size; i++)
        validCandidates.push_back(candidates[i]);

    return validCandidates;
}

SentenceResult SpellChecker::checkSentence (const std::string& line)
{
    std::vector <std::string> tokens = tokenize (line);
    std::vector <WordResult> results;
    
    for (std::string t : tokens) {
        DictEntry* exactMatch = table_.findExact(t, normalize(t));
        if (exactMatch) {
            exactMatch -> frequency++;
            results.push_back({t, WordStatus::Correct, exactMatch -> preferredSpelling, {}});
            continue;
        }

        DictEntry* variantMatch = table_.findByNormalized(normalize(t));
        if (variantMatch) {
            variantMatch -> frequency++;
            results.push_back({t, WordStatus::Variant, variantMatch -> preferredSpelling, {}});
            continue;
        }

        std::vector <Suggestion> suggestions = getSuggestions(t);
        results.push_back({t, WordStatus::Unknown, "", suggestions});
    }

    return {line, results};
}

FileCheckResult SpellChecker::checkFile (const std::string& path)
{
    std::ifstream inFile (path);
    if (!inFile.is_open())
        return {false, "Could not open the file.", {}};
    
    std::string line;
    std::vector <SentenceResult> sentences;
    while (std::getline(inFile, line)) {
        if (line.find_first_not_of(" \t\r\n") == std::string::npos)
            continue;
        sentences.push_back(checkSentence(line));
    }

    return {true, "", sentences};
}

OpStatus SpellChecker::addWord (const std::string& spelling, int frequency)
{
    if (frequency < 1)
        return {false, "Frequency is less than one."};
    
    if (!isValidSingleWord(spelling))
        return {false, "The word has to be a single valid token."};

    std::string low = ""; //All our work is done with lowercased entries and words.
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
    return table_.getStats();
}

std::string SpellChecker::normalize(const std::string& word)
{
    if (word.empty())
        return "";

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

    if (std::isalnum(c) || raw == '\'') //A word may conatin an internal ' (ex: don't)
        current.push_back(std::tolower(c));
    else
        finalizeToken(current, tokens);
    }

    finalizeToken(current, tokens);
    return tokens;
}

void SpellChecker::sortSuggestions (std::vector <Suggestion>& v)
{
    int size = v.size();

    for (int i = 0; i + 1 < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (v[i].score > v[j].score)
                swapCand(v[i], v[j]);
            else if (v[i].score == v[j].score) {
                if (v[i].frequency < v[j].frequency)
                    swapCand(v[i], v[j]);
                else if (v[i].frequency == v[j].frequency) {
                    if (v[i].word > v[j].word)
                        swapCand(v[i], v[j]);
                }
            }
        }
    }
}

void SpellChecker::sortEntriesByFrequency (std::vector <DictEntry>& v)
{
    int size = v.size();

    for (int i = 0; i + 1 < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (v[i].frequency < v[j].frequency)
                swapEntry(v[i], v[j]);
            else if (v[i].frequency == v[j].frequency) {
                if (v[i].preferredSpelling > v[j].preferredSpelling)
                    swapEntry(v[i], v[j]);
                }
        }
    }
}