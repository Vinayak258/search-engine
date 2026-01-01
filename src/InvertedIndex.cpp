#include "InvertedIndex.h"
#include <algorithm>
#include <cctype>
#include <sstream>


void InvertedIndex::addDocument(const std::string &docId,
                                const std::string &content) {
  std::stringstream ss(content);
  std::string word;

  while (ss >> word) {
    std::string normalized = normalizeWord(word);
    if (!normalized.empty()) {
      index[normalized][docId]++;
    }
  }
}

std::unordered_map<std::string, int>
InvertedIndex::getWordDocs(const std::string &word) const {
  std::string normalized = normalizeWord(word);
  if (index.find(normalized) != index.end()) {
    return index.at(normalized);
  }
  return {};
}

std::string InvertedIndex::normalizeWord(const std::string &word) const {
  std::string result = "";
  for (char c : word) {
    if (!std::ispunct(c)) {
      result += std::tolower(c);
    }
  }
  return result;
}
