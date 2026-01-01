#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include "InvertedIndex.h"
#include <string>
#include <utility>
#include <vector>


class SearchEngine {
public:
  void indexFiles(const std::string &directoryPath);
  void search(const std::string &query);
  void showPage(int pageNumber);

private:
  InvertedIndex index;

  struct SearchResult {
    std::string docId;
    int score;
  };

  std::vector<SearchResult> currentResults;
  const int RESULTS_PER_PAGE = 10;
};

#endif // SEARCHENGINE_H
