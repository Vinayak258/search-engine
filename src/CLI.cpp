#include "CLI.h"
#include <iostream>
#include <sstream>
#include <string>

CLI::CLI(SearchEngine &engine) : searchEngine(engine) {}

void CLI::start() {
  std::string line;
  std::cout << "Mini Search Engine Ready.\nType 'EXIT' to quit.\n" << std::endl;

  while (true) {
    std::cout << "> ";
    std::getline(std::cin, line);

    if (line.empty())
      continue;

    // Basic normalization for command check
    if (line == "EXIT")
      break;

    handleInput(line);
  }
}

void CLI::handleInput(const std::string &input) {
  std::stringstream ss(input);
  std::string command;
  ss >> command;

  if (command == "INDEX") {
    std::string path;
    ss >> path;
    if (path.empty()) {
      std::cout << "Usage: INDEX <path>" << std::endl;
    } else {
      searchEngine.indexFiles(path);
    }
  } else if (command == "SEARCH") {
    std::string query;
    std::string term;
    // Reconstruct rest of line as query
    if (std::getline(ss, query)) {
      // Trim leading whitespace
      size_t first = query.find_first_not_of(" ");
      if (first != std::string::npos) {
        query = query.substr(first);
        searchEngine.search(query);
      } else {
        std::cout << "Usage: SEARCH <query>" << std::endl;
      }
    } else {
      std::cout << "Usage: SEARCH <query>" << std::endl;
    }
  } else if (command == "PAGE") {
    int pageNum;
    if (ss >> pageNum) {
      searchEngine.showPage(pageNum);
    } else {
      std::cout << "Usage: PAGE <number>" << std::endl;
    }
  } else {
    std::cout << "Unknown command: " << command << std::endl;
  }
}
