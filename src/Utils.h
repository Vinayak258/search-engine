#ifndef UTILS_H
#define UTILS_H

#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>
#include <vector>


namespace Utils {

// Converts string to lowercase and removes non-alphanumeric characters (keeping
// spaces effectively by splitting later) Actually, typical normalization:
// remove punctuation, lower case.
inline std::string normalizeToken(const std::string &token) {
  std::string cleaned;
  for (char c : token) {
    if (std::isalnum(static_cast<unsigned char>(c))) {
      cleaned += std::tolower(static_cast<unsigned char>(c));
    }
  }
  return cleaned;
}

// Splits text into a list of normalized tokens
inline std::vector<std::string> tokenize(const std::string &text) {
  std::vector<std::string> tokens;
  std::stringstream ss(text);
  std::string word;
  while (ss >> word) {
    std::string cleaned = normalizeToken(word);
    if (!cleaned.empty()) {
      tokens.push_back(cleaned);
    }
  }
  return tokens;
}
} // namespace Utils

#endif // UTILS_H
