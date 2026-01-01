#ifndef INVERTEDINDEX_H
#define INVERTEDINDEX_H

#include <string>
#include <unordered_map>
#include <vector>

class InvertedIndex {
public:
  void addDocument(const std::string &docId, const std::string &content);
  std::unordered_map<std::string, int>
  getWordDocs(const std::string &word) const;

private:
  // word -> { docId -> frequency }
  std::unordered_map<std::string, std::unordered_map<std::string, int>> index;

  // Helper to normalize text (lowercase, remove punctuation)
  std::string normalizeWord(const std::string &word) const;
};

#endif // INVERTEDINDEX_H
