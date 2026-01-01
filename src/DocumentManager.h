#ifndef DOCUMENT_MANAGER_H
#define DOCUMENT_MANAGER_H

#include <string>
#include <unordered_map>

class DocumentManager {
private:
  std::unordered_map<std::string, std::string> documents;

public:
  // Adds a document with the given ID and content.
  // Returns true if added, false if ID already exists.
  bool addDocument(const std::string &id, const std::string &content);

  // Retrieves the content of a document by ID.
  // Returns empty string if not found.
  std::string getDocument(const std::string &id) const;

  // Checks if a document ID exists.
  bool exists(const std::string &id) const;
};

#endif // DOCUMENT_MANAGER_H
