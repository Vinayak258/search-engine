#ifndef DOCUMENTLOADER_H
#define DOCUMENTLOADER_H

#include <string>
#include <utility>
#include <vector>


class DocumentLoader {
public:
  // Returns a vector of {filename, content}
  static std::vector<std::pair<std::string, std::string>>
  loadDocuments(const std::string &directoryPath);
};

#endif // DOCUMENTLOADER_H
