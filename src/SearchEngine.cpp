#include "SearchEngine.h"
#include "DocumentLoader.h"
#include <algorithm>
#include <iostream>
#include <sstream>


void SearchEngine::indexFiles(const std::string &directoryPath) {
  auto docs = DocumentLoader::loadDocuments(directoryPath);
  for (const auto &doc : docs) {
    index.addDocument(doc.first, doc.second);
  }
  std::cout << "Indexed " << docs.size() << " documents successfully."
            << std::endl;
}

void SearchEngine::search(const std::string &query) {
  currentResults.clear();

  std::stringstream ss(query);
  std::string term;
  std::vector<std::string> terms;
  while (ss >> term) {
    terms.push_back(term);
  }

  if (terms.empty())
    return;

  // First term results
  auto firstTermDocs = index.getWordDocs(terms[0]);
  std::unordered_map<std::string, int> docScores = firstTermDocs;

  // Intersect (AND) with other terms
  for (size_t i = 1; i < terms.size(); ++i) {
    auto nextTermDocs = index.getWordDocs(terms[i]);
    for (auto it = docScores.begin(); it != docScores.end();) {
      if (nextTermDocs.find(it->first) == nextTermDocs.end()) {
        it = docScores.erase(it);
      } else {
        it->second += nextTermDocs[it->first]; // Sum frequencies
        ++it;
      }
    }
  }

  // Convert to vector for sorting
  for (const auto &pair : docScores) {
    currentResults.push_back({pair.first, pair.second});
  }

  // Sort by score descending
  std::sort(currentResults.begin(), currentResults.end(),
            [](const SearchResult &a, const SearchResult &b) {
              return a.score > b.score;
            });

  std::cout << "Found " << currentResults.size() << " results." << std::endl;
  showPage(1);
}

void SearchEngine::showPage(int pageNumber) {
  if (currentResults.empty()) {
    std::cout << "No results to show." << std::endl;
    return;
  }

  int totalPages =
      (currentResults.size() + RESULTS_PER_PAGE - 1) / RESULTS_PER_PAGE;
  if (pageNumber < 1 || pageNumber > totalPages) {
    std::cout << "Invalid page number. Total pages: " << totalPages
              << std::endl;
    return;
  }

  int start = (pageNumber - 1) * RESULTS_PER_PAGE;
  int end = std::min(start + RESULTS_PER_PAGE, (int)currentResults.size());

  std::cout << "Page " << pageNumber << "/" << totalPages << std::endl;
  for (int i = start; i < end; ++i) {
    std::cout << "Doc: " << currentResults[i].docId
              << " | Score: " << currentResults[i].score << std::endl;
  }
}
