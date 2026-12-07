#include "SpellChecker.h"

AutocompleteResult SpellChecker::autocomplete (const std::string& prefix) const
{
  std::string low = "";
  for (char raw : prefix) {
    char c = std::tolower(static_cast<unsigned char>(raw));
    low += c;
  }

  

}