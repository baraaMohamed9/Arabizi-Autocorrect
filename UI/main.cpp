/*
Members:
1- Baraa Mohamed (Id: 900254782)
2- Magdoleen Matthias (Id: 900255095)
-------------------------------------------
A short overview:
Arabizi autocorrect is a project dealing with franko (Arabic-English) writing.
It cosists of a hash table (HashTable.h/.cpp) that stores structs of words 
(with preferred spelling, normalized form, and frequency) using linear probing.
The normalized form of a word is the clean standard way it is written after deleting
internal vowels, substituting numbers with digits, etc. (See Arabizi Categories below)
A member of the hash table is declared in the SpellChecker class, where all
functionalities regarding checking is implemented on the table.
The program runs with a Qt interface, giving a better experience for the user to try
all program features (See Features Below).
--------------------------------------------
Features:
F1: Dictionary (in data/dictionary.txt)
F2: Hash Table (in HashTable .cpp/.h)
F3: Spelling Variants (in src/SpellChecker.cpp: normalize function)
F4: Checking a senctence (in src/SpellChecker.cpp: checkSentence function)
F5: Suggestions (in src/SpellChecker.cpp: getSuggestions function)
F6: Autocomplete (in src/SpellChecker_autocomplete.cpp)
F7: Learning (in src/SpellChecker.cpp: addWord\deleteWord\updatePrefferedSpelling\saveFile\loadFile functions)
F8: Interface (in UI)
Validating input is handled. (in src/SpellChecker.cpp: isValidSingleWord function)
--------------------------------------------
Initial Frequency Methodology:
The dictionary was built by us by collecting the words we use in our arabizi writing and
in our daily conversations, and frequencies were determined as:
Tier 1 (80–100): High-frequency function words, pronouns, prepositions, and negation particles.
Tier 2 (45–75): Core daily verbs, adverbs, and conversational expressions.
Tier 3 (20–40): Contextual words used in recurring situations like university, schedules, or outings.
Tier 4 (5–15): Specific nouns and situational adjectives.
-----------------------------------
Arabizi Categories:
Digit-to-Letter Substitutions: Representing Arabic sounds with numbers. (ex: 3 -> a)
Internal Vowel Omission or Substitution: Dropping or swapping short vowels. (ex: keda -> kda)
Letter Repetition: Repeating letters for emphasis. (ex: laaaa -> la)
Definite Article: Attaching or altering al/el prefixes (ex: almadrasa -> elmadrasa)
Ending Variations: Standardizing final i/e/y vowels. (ex: awi -> awy)
-----------------------------------
AI usage log:
AI (Gemini, ChatGPT, and Claude) was used to understand the functionalities required for the program and the
choices we need to decide on. AI made no decisions regarding the design; only explaining what is required.
Then, to ensure group members work on the same page, AI was used to create a work plan\distribution based on
the decisions we determined and fed it with.
Then, AI was used to explain Qt concepts, and bugs and errors.
It was also used to give tasks\hints to write C++ code when we needed. However,
we didn't copy complete files/classes.
It was also used for CMakeLists.txt and its errors.
-----------------------------------
Suggestion Ranking Design:
Each word in our design has a "score". This score is determined based on
1) The number of steps needed to move from the suggestion to the word given (How many letters to change/add/delete)
2) The number of steps needed to change from the normalized form of the suggestions to the
normalized form of the word given (Having higher weight, as it describes pronunciation and actual Arabizi applications)
Based on that score, suggestions are sorted.
If equal, they are sorted according to their frequencies.
If equal, they are sorted according to their length (shorter first)
-----------------------------------
Running:
Run the program as a project on Qt Creator as usual.
Limitations: The dictionary has only 300 words (as required). For all features to work better,
especially giving as accurate suggestions as possible, more words need to be added.
-----------------------------------
*/



#include "mainwindow.h"
#include "SpellChecker.h"
#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <qcoreapplication.h>
#include <QMessageBox>
#include <QDebug>

int main(int argc, char *argv[]) {

  QApplication a(argc, argv);


  // Load dictionary 
  SpellChecker *SP = new SpellChecker;

  QDir appDir(QCoreApplication::applicationDirPath());
  QString dictionaryPath = appDir.filePath("data/dictionary.txt");

  auto result = SP->loadDictionary(dictionaryPath.toStdString());

  qDebug() << "Path:" << dictionaryPath;
  qDebug() << "Loaded:" << result.loaded << "Skipped:" << result.skippedCount;
  
  if(!result.ok){
    QMessageBox::critical(nullptr, "Error", "Could not load the dictionary.");
    return 1;
  }

  MainWindow w(SP);
  w.show();
  return QApplication::exec();
}