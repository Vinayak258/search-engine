#include "DocumentManager.h"

bool DocumentManager::addDocument(const std::string &id,
                                  const std::string &content) {
  if (documents.find(id) != documents.end()) {
    return false;
  }
  documents[id] = content;
  return true;
}

std::string DocumentManager::getDocument(const std::string &id) const {
  auto it = documents.find(id);
  if (it != documents.end()) {
    return it->second;
  }
  return "";
}

bool DocumentManager::exists(const std::string &id) const {
  return documents.find(id) != documents.end();
}
