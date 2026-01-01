#include "DocumentLoader.h"
#include <dirent.h>
#include <fstream>
#include <iostream>
#include <sstream>


std::vector<std::pair<std::string, std::string>>
DocumentLoader::loadDocuments(const std::string &directoryPath) {
  std::vector<std::pair<std::string, std::string>> documents;
  DIR *dir;
  struct dirent *ent;

  std::string searchPath = directoryPath;
  // Normalize path separators if needed or just append slash
  // Windows APIs can be picky, but dirent usually handles / or \ well if using
  // MinGW
  if (!searchPath.empty() && searchPath.back() != '/' &&
      searchPath.back() != '\\') {
    searchPath += "/";
  }

  if ((dir = opendir(searchPath.c_str())) != NULL) {
    while ((ent = readdir(dir)) != NULL) {
      std::string filename = ent->d_name;
      // Check for .txt extension
      if (filename.length() >= 4 &&
          filename.substr(filename.length() - 4) == ".txt") {
        std::string fullPath = searchPath + filename;
        std::ifstream file(fullPath);
        if (file.is_open()) {
          std::stringstream buffer;
          buffer << file.rdbuf();
          documents.emplace_back(filename, buffer.str());
        } else {
          // std::cerr << "Warning: Could not open file " << fullPath <<
          // std::endl;
        }
      }
    }
    closedir(dir);
  } else {
    std::cerr << "Error: Could not open directory " << directoryPath
              << std::endl;
  }

  return documents;
}
